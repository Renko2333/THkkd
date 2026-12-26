"""Reissue a native build with the known release time and CodeView record on a separate copy.

Does not open a reference file. No edits to code, data, icon or manifest payloads.
The independent compare.py performs complete file acceptance.
"""
import argparse
import ctypes as ct
import datetime
import json
import struct
import sys
import uuid
from ctypes import wintypes as wt
from pathlib import Path

sys.path.insert(0, str(Path(__file__).absolute().parent))
from project import (CONFIG_SHA, SOURCE_SHA, TOOL_SHA, TARGET_SHA, TARGET_SIZE, Image, check, output,
                     project, read, save, sha, sources, toolchain, write)

UTC = datetime.datetime(2013, 8, 5, 14, 4, 55, tzinfo=datetime.timezone.utc)
PDB = uuid.UUID('526ad9b6-54aa-4551-98cb-b1098c4bc7f0')


def pdb_identity(data):
    check(data[:32] == b'Microsoft C/C++ MSF 7.00\r\n\x1aDS\0\0\0', 'Not an MSF7 PDB')
    size, _, blocks, n, _, start = struct.unpack_from('<6I', data, 32)
    check(size in (512, 1024, 2048, 4096) and blocks*size == len(data) and start < blocks,
          'Invalid PDB block structure')

    def collect(seq, count):
        check(all(k < blocks for k in seq), 'Invalid MSF block index')
        return b''.join(data[i*size:i*size+size] for i in seq)[:count]

    pages = (n+size-1)//size
    check(pages*4 <= size, 'Unsupported MSF directory size')
    directory = collect(struct.unpack_from('<%dI' % pages, data, start*size), n)
    cnt = struct.unpack_from('<I', directory)[0]
    check(4 <= cnt <= n//4-1, 'Missing PDB streams')
    lengths = struct.unpack_from('<%dI' % cnt, directory, 4)
    cursor = 4+4*cnt
    streams = {}
    for i, length in enumerate(lengths):
        if length == 0xffffffff:
            continue
        count = (length+size-1)//size
        if i in (1, 3):
            streams[i] = collect(struct.unpack_from('<%dI' % count, directory, cursor), length)
        cursor += count*4
    check(cursor == n, 'Invalid stream indexes')
    age = struct.unpack_from('<I', streams[1], 8)[0]
    check(age == struct.unpack_from('<I', streams[3], 8)[0], 'DBI age differs')
    return str(uuid.UUID(bytes_le=streams[1][12:28])), age


def checksum(data):
    # Two independent computations. The PE value is an output, not a project input.
    api = ct.WinDLL('imagehlp.dll', use_last_error=True, winmode=0x800)
    fn = api.CheckSumMappedFile
    fn.argtypes = [ct.c_void_p, wt.DWORD, ct.POINTER(wt.DWORD), ct.POINTER(wt.DWORD)]
    fn.restype = ct.c_void_p
    mem = ct.create_string_buffer(data)
    old = wt.DWORD()
    result = wt.DWORD()
    addr = fn(mem, len(data), ct.byref(old), ct.byref(result))
    if not addr:
        raise ct.WinError(ct.get_last_error())
    image = Image(data)
    pos = image.opt+64
    check(addr-ct.addressof(mem) == image.nt and old.value == image.u32(pos)
          and mem.raw[:len(data)] == data, 'Invalid CheckSumMappedFile call')
    values = data[:pos] + bytes(4) + data[pos+4:] + bytes(len(data) % 2)
    total = sum(memoryview(values).cast('H'))
    while total >> 16:
        total = (total & 65535) + (total >> 16)
    check(total+len(data) == result.value, 'PE checksum implementations disagree')
    return result.value


def describe(data, path):
    p = Image(data)
    check(p.directory(4) == (0, 0), 'Unexpected certificate')
    check(set(p.sections) == {'.text', '.rdata', '.data', '.rsrc'}, 'Unexpected section inventory')
    addr, n = p.directory(6)
    check(n == 28, 'Expected one IMAGE_DEBUG_DIRECTORY')
    d = p.raw(addr, n)
    check(p.u32(d+12) == 2, 'Expected CodeView')
    stamp = p.u32(d+4)
    check(stamp == p.u32(p.coff+4), 'COFF and debug dates differ')
    size, rva, filepos = struct.unpack_from('<III', data, d+16)
    check(p.raw(rva, size) == filepos, 'Invalid CodeView address')
    record = data[filepos:filepos+size]
    check(record[:4] == b'RSDS' and record[24:] == path.encode('utf8') + b'\0',
          'Unexpected CodeView path or format')
    age = p.u32(filepos+20)
    check(age == 1, 'Not a fresh PDB')
    guid = str(uuid.UUID(bytes_le=record[4:20]))
    fields = dict(coff_time=(p.coff+4, 4), debug_time=(d+4, 4),
                  pdb_guid=(filepos+4, 16), checksum=(p.opt+64, 4))
    _, length, at = p.sections['.rdata']
    check(at <= d and d+28 <= at+length and at <= filepos and filepos+size <= at+length,
          'Unexpected debug record location')
    check(p.opt+68 <= p.u32(p.opt+60), 'Invalid header size')
    check(p.u32(p.opt+64) == checksum(data), 'Incorrect image checksum')
    return dict(sha256=sha(data), size=len(data), timestamp=stamp, guid=guid, age=age, path=path,
                checksum=p.u32(p.opt+64), fields=fields,
                sections={k: sha(p.section(k)) for k in p.sections})


def validate(base, cfg):
    record = json.loads(read(base/'native.json'))
    work = base/'native'
    check(record['project'] == CONFIG_SHA and record['source'] == SOURCE_SHA
          and record['native_tools'] == TOOL_SHA and record['game_executed'] is False,
          'Unexpected build profile')
    check(sha(read(base/'inputs.json')) == record['inputs'] and
          sha(read(base/'compile.json')) == record['compile'], 'Build records changed')
    original = json.loads(read(base/'inputs.json'))
    check(original['tools'] == toolchain() and original['sources'] == sources(base/'source', cfg),
          'Source or tool inputs differ')
    compiled = json.loads(read(base/'compile.json'))
    check([x['name'] for x in compiled] == record['objects'] ==
          [x['object'] for x in cfg['translation_units']], 'Object inventory changed')
    for item, entry in zip(compiled, cfg['translation_units'], strict=True):
        check(sha(read(work/item['name'])) == item['sha256'] and item['source'] == entry['source'],
              'Object changed')
        for failed in item.get('failed_attempts', []):
            log = work/failed['log']
            report = read(log)
            check(failed['args'] == item['command']['args'] and failed['exit'] == 2
                  and b'D8027' in report and b'c2.dll' in report.lower()
                  and sha(report) == failed['log_sha256']
                  and json.loads(read(log.with_suffix('.log.json'))) == failed,
                  'Compiler retry receipt changed')
    for row in [q['command'] for q in compiled]+record['commands']:
        check(row['exit'] == 0 and row['error'] is None and
              sha(read(work/row['log'])) == row['log_sha256'] and
              json.loads(read(work/(row['log']+'.json'))) == row, 'Command receipt changed')
    check(all(sha(read(work/k)) == h for k, h in record['artifacts'].items()), 'Native outputs changed')
    check(sha(read(base/'before-manifest.exe')) == record['pre_manifest'] and
          sha(read(base/'before-checksum.exe')) == record['pre_checksum'], 'Link intermediates changed')
    return record


def replay(tag):
    cfg = project()
    base = output(tag)
    dest = base/'Release'
    check(not dest.exists(), 'Historical output already exists')
    native = validate(base, cfg)
    work = base/'native'
    raw = read(work/'game.exe')
    [alt] = [s.partition(':')[2] for s in cfg['link'] if s.lower().startswith('/pdbaltpath:')]
    src = describe(raw, alt)
    check(src['sha256'] == native['artifacts']['game.exe'], 'PE identity changed')
    check(pdb_identity(read(work/'game.pdb')) == (src['guid'], src['age']), 'Mismatched native PDB')
    data = bytearray(raw)
    stamp = int(UTC.timestamp())
    for key in ('coff_time', 'debug_time'):
        struct.pack_into('<I', data, src['fields'][key][0], stamp)
    struct.pack_into('<16s', data, src['fields']['pdb_guid'][0], PDB.bytes_le)
    intermediate = bytes(data)
    new = checksum(intermediate)
    struct.pack_into('<I', data, src['fields']['checksum'][0], new)
    final = bytes(data)
    dst = describe(final, alt)
    check(dst['timestamp'] == stamp and dst['guid'] == str(PDB) and src['fields'] == dst['fields'],
          'Incorrect historical identity')
    fields = {i: key for key, (pos, length) in src['fields'].items() for i in range(pos, pos+length)}
    check(len(fields) == 28 and len(raw) == len(final), 'Unexpected layout change')
    offsets = [i for i, (a, b) in enumerate(zip(raw, final)) if a != b]
    check(all(i in fields for i in offsets), 'Non-metadata bytes changed')
    edits = [dict(offset=i, field=fields[i], before=raw[i], after=final[i]) for i in offsets]
    check(all(src['sections'][k] == dst['sections'][k] for k in ('.text', '.data', '.rsrc')),
          'Game content changed')
    check(read(work/'game.exe') == raw and sha(read(work/'game.pdb')) == native['artifacts']['game.pdb'],
          'Original local pair changed')
    check(len(final) == TARGET_SIZE and dst['sha256'] == TARGET_SHA,
          f"Release mismatch ({len(final)} bytes, SHA-256 {dst['sha256']}). "
          "The original native build has been preserved.")
    path = dest/'th_kaikeidou.exe'
    write(path, final)
    save(base/'identity.json', dict(raw=src, historical=dst, native_receipt=sha(read(base/'native.json')),
         native_pdb_verified=True, historical_pdb_supplied=False, utc=UTC.isoformat(),
         checksum_api='CheckSumMappedFile', before_checksum=sha(intermediate),
         changes=edits, game_executed=False))
    print('Verified', path)
    print('Size', dst['size'], 'bytes')
    print('SHA-256', dst['sha256'])


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('name')
    replay(cli.parse_args().name)
