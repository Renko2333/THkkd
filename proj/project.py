"""Windows project layout, input checks and read-only PE32 helpers."""
import hashlib
import json
import os
import re
import struct
import time
from pathlib import Path, PurePosixPath

PROJECT = Path(__file__).absolute().parent
ROOT = PROJECT.parent
BUILD = ROOT / 'build'
TOOLS = BUILD / 'vc9-inputs'
TARGET_SIZE = 3208192
TARGET_SHA = '14547c3d93c24b90563c241dc257b3b17021fd6e3d8f48e4ab009a7b9154fd61'
CONFIG_SHA = '0fbf59cb0e32dfdac3c056642128ed940eedf6a71424ba182a3d03d1c95689f5'
SOURCE_SHA = '34e57e84851dc8760f4da431b61d1c4a23d9b9f1ed2ec9ccfdab54ede5749463'
TOOL_SHA = 'ead5086d5ed56281aa6861ad4bc674bb6969d0730c9c17aa8482b686eab64093'
RC_SHA = '5b42dbfab91f6cd031ace84c0b7a188e569b2bda61feabbf28cfa48a5e2bd02f'
ICON_SHA = 'bc81d88ceb2a2daa1452236dcf3ceb50d4570b3c8902fb86b5fefddebd8da57e'


def check(condition, message):
    if not condition:
        raise ValueError(message)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def digest(index):
    return sha(json.dumps(index, sort_keys=True, separators=(',', ':')).encode('ascii'))


def read(path):
    # Windows shell indexing may briefly hold an exclusive file handle.
    for retry in range(16):
        try:
            return path.read_bytes()
        except PermissionError as exc:
            if retry == 15 or getattr(exc, 'winerror', None) not in (32, 33):
                raise
            time.sleep(0.2)


def safe(path):
    for component in (*reversed(path.parents), path):
        if component.exists() or component.is_symlink():
            check(not component.is_symlink() and
                  not getattr(component.lstat(), 'st_file_attributes', 0) & 0x400,
                  'Unsafe path ' + str(component))
    return path


def relative(name):
    q = PurePosixPath(name)
    check(not q.is_absolute() and '\\' not in name and ':' not in name and
          all(x not in ('', '.', '..') and x.rstrip(' .') == x for x in name.split('/')),
          'Invalid relative path ' + name)
    return q


def output(tag):
    check(re.fullmatch(r'[a-zA-Z0-9][a-zA-Z0-9_-]{0,28}', tag)
          and not re.fullmatch(r'CON|PRN|AUX|NUL|COM\d|LPT\d|vc9-inputs|downloads', tag, re.I),
          'Expected a new output name')
    return safe(BUILD / tag)


def write(path, data):
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open('xb') as f:
        f.write(data)
    check(read(path) == data, 'Write verification failed for ' + str(path))


def save(path, record):
    write(path, (json.dumps(record, ensure_ascii=False, indent=2) + '\n').encode('utf-8'))


def project():
    data = read(safe(PROJECT / 'th_kaikeidou.json'))
    check(sha(data) == CONFIG_SHA, 'Project options changed')
    check(sha(read(safe(PROJECT / 'application.rc'))) == RC_SHA, 'Resource source changed')
    check(sha(read(safe(PROJECT / 'application.ico'))) == ICON_SHA, 'Application icon mismatch')
    cfg = json.loads(data)
    owners = cfg['translation_units']
    check(len(owners) == len({item['object'].casefold() for item in owners}) ==
          len({item['source'].casefold() for item in owners}) == 55, 'Invalid object order')
    return cfg


def inventory(root):
    safe(root)
    entries = {}
    for folder, subdirs, files in os.walk(root, followlinks=False):
        parent = Path(folder)
        for name in subdirs + files:
            p = parent / name
            check(not getattr(p.lstat(), 'st_file_attributes', 0) & 0x400 and
                  not p.is_symlink(), 'Reparse point in input tree')
        for name in files:
            p = parent / name
            entries[p.relative_to(root).as_posix()] = sha(read(p))
    return dict(sorted(entries.items()))


def sources(root, cfg, *, exact=True):
    records = inventory(root)
    if exact:
        check(len(records) == 177 and digest(records) == SOURCE_SHA,
              'Source snapshot differs from the verified CP932 tree. '
              'Check line endings or use --native-only for a modified tree.')
    check({s for s in records if s.endswith('.cpp')} ==
          {t['source'] for t in cfg['translation_units']}, 'Unit inventory changed')
    return records


def toolchain(root=TOOLS):
    records = inventory(root / 'native')
    check(len(records) == 2279 and digest(records) == TOOL_SHA, 'Unverified VC9 installation')
    return records


class Image:
    """Read a PE32 file as data. Resolve all payloads via section raw extents."""

    def __init__(self, data):
        self.data = data
        self.nt = self.u32(60)
        check(data[:2] == b'MZ' and data[self.nt:self.nt+4] == b'PE\0\0', 'Bad PE signature')
        self.coff = self.nt + 4
        self.opt = self.coff + 20
        check(self.u16(self.coff) == 0x14c and self.u16(self.opt) == 0x10b, 'Expected x86 PE32')
        first = self.opt + self.u16(self.coff + 16)
        self.sections = {}
        for index in range(self.u16(self.coff + 2)):
            name, virtual, rva, size, offset = struct.unpack_from('<8s4I', data, first+index*40)
            name = name.rstrip(b'\0').decode('ascii')
            check(name not in self.sections and offset+size <= len(data), 'Invalid PE section')
            self.sections[name] = (rva, size, offset)

    def u16(self, pos):
        return struct.unpack_from('<H', self.data, pos)[0]

    def u32(self, pos):
        return struct.unpack_from('<I', self.data, pos)[0]

    def raw(self, rva, size):
        match = [p+rva-base for base, n, p in self.sections.values()
                 if base <= rva and rva+size <= base+n]
        check(len(match) == 1, 'Invalid RVA range')
        return match[0]

    def section(self, name):
        _, size, offset = self.sections[name]
        return self.data[offset:offset+size]

    def directory(self, index):
        check(index < self.u32(self.opt+92), 'Missing PE data directory')
        return struct.unpack_from('<II', self.data, self.opt+96+index*8)

    def resource(self, kind, name, lang):
        rva, extent = self.directory(2)
        base = self.raw(rva, extent)
        start = base
        for level, wanted in enumerate((kind, name, lang)):
            check(base <= start <= base+extent-16, 'Invalid resource directory')
            count = self.u16(start+12) + self.u16(start+14)
            check(start+16+count*8 <= base+extent, 'Invalid resource count')
            hits = []
            for i in range(count):
                key, dest = struct.unpack_from('<II', self.data, start+16+8*i)
                if key >> 31:
                    pos = base+(key & 0x7fffffff)
                    check(pos+2 <= base+extent, 'Invalid resource name')
                    end = pos + 2 + 2*self.u16(pos)
                    check(end <= base+extent, 'Invalid resource name length')
                    key = self.data[pos+2:end].decode('utf-16le')
                if key == wanted:
                    check((dest >> 31) == int(level < 2), 'Invalid resource depth')
                    hits.append(base+(dest & 0x7fffffff))
            check(len(hits) == 1, 'Expected exactly one resource')
            start = hits[0]
        check(start+16 <= base+extent, 'Invalid resource leaf')
        addr, length = struct.unpack_from('<II', self.data, start)
        check(rva <= addr and addr+length <= rva+extent, 'Invalid resource size')
        pos = self.raw(addr, length)
        return self.data[pos:pos+length]
