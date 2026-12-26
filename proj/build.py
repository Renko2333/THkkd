"""Build th_kaikeidou.exe using the original VC9 compiler and linker on Windows."""
import argparse
import ctypes as ct
import os
import platform
import subprocess
import sys
import time
import xml.etree.ElementTree as ET
from concurrent.futures import ThreadPoolExecutor
from ctypes import wintypes as wt
from pathlib import Path

sys.path.insert(0, str(Path(__file__).absolute().parent))
from project import (PROJECT, ROOT, TOOLS, CONFIG_SHA, TOOL_SHA, ICON_SHA,
                     RC_SHA, Image, check, digest, output, project, read, safe, save,
                     sha, sources, toolchain, write)


def environment(cfg, tmp):
    take = ('SystemRoot', 'WINDIR', 'COMSPEC', 'SystemDrive',
            'PROCESSOR_ARCHITECTURE', 'NUMBER_OF_PROCESSORS')
    env = {k: os.environ[k] for k in take if k in os.environ}
    win = Path(env['SystemRoot'])
    root = TOOLS / 'native'
    bin_dir = (root / cfg['compiler']).parent
    tools = (root / cfg['resource_tools'][0]).parent
    env.update(PATH=';'.join(map(str, [bin_dir, win/'System32', win, tools])),
               INCLUDE=';'.join(str(root/d) for d in cfg['includes']),
               LIB=';'.join(str(root/d) for d in cfg['libraries']), TMP=str(tmp), TEMP=str(tmp))
    check(not ({'CL', '_CL_', 'LINK', '_LINK_', 'LIBPATH'} & set(env)), 'Unexpected compiler overrides')
    return env


def run_tool(work, env, log, argv):
    args = [str(x) for x in argv]
    rec = dict(args=args, command=subprocess.list2cmdline(args), cwd=str(work),
               log=log, exit=None, error=None)
    started = time.monotonic()
    try:
        with (work/log).open('xb') as stream:
            rec['exit'] = subprocess.run(args, cwd=work, stdin=subprocess.DEVNULL,
                env=env, stdout=stream, stderr=subprocess.STDOUT,
                creationflags=subprocess.CREATE_NO_WINDOW, timeout=300).returncode
    except (OSError, subprocess.TimeoutExpired) as exc:
        rec['error'] = str(exc)
    rec['seconds'] = round(time.monotonic()-started, 4)
    if (work/log).exists():
        rec['log_sha256'] = sha(read(work/log))
    save(work/(log+'.json'), rec)
    return rec


def invoke(work, env, log, argv):
    rec = run_tool(work, env, log, argv)
    check(rec['exit'] == 0, 'Tool failed. See ' + str(work/log))
    return rec


def ready(path):
    system = ct.WinDLL('kernel32', use_last_error=True)
    create = system.CreateFileW
    create.argtypes = [wt.LPCWSTR, wt.DWORD, wt.DWORD, ct.c_void_p,
                       wt.DWORD, wt.DWORD, wt.HANDLE]
    create.restype = wt.HANDLE
    system.CloseHandle.argtypes = [wt.HANDLE]
    start = time.monotonic()
    successes = 0
    while time.monotonic()-start < 20:
        handle = create(str(path), 0xc0000000, 0, None, 3, 0, None)
        if handle == ct.c_void_p(-1).value:
            err = ct.get_last_error()
            if err not in (32, 33):
                raise ct.WinError(err)
            successes = 0
        else:
            check(system.CloseHandle(handle), 'Failed to close temporary file handle')
            successes += 1
            if successes == 4:
                return round(time.monotonic()-start, 4)
        time.sleep(0.25)
    raise TimeoutError('The output is still in use')


def add_manifest(exe, xml):
    check(exe.name == 'game.exe' and exe.parent.name == 'native', 'Unexpected output')
    root = ET.fromstring(xml)
    attrs = [v.attrib for v in root.iter() if v.tag.endswith('requestedExecutionLevel')]
    check(attrs == [{'level': 'asInvoker', 'uiAccess': 'false'}], 'Unexpected execution level')
    kernel = ct.WinDLL('kernel32', use_last_error=True)
    begin = kernel.BeginUpdateResourceW
    begin.argtypes = [wt.LPCWSTR, wt.BOOL]
    begin.restype = wt.HANDLE
    change = kernel.UpdateResourceW
    change.argtypes = [wt.HANDLE, ct.c_void_p, ct.c_void_p, wt.WORD, ct.c_void_p, wt.DWORD]
    change.restype = wt.BOOL
    end = kernel.EndUpdateResourceW
    end.argtypes = [wt.HANDLE, wt.BOOL]
    end.restype = wt.BOOL
    h = begin(str(exe), False)
    if not h:
        raise ct.WinError(ct.get_last_error())
    data = ct.create_string_buffer(xml)
    if not change(h, 24, 1, 1033, data, len(xml)):
        err = ct.get_last_error()
        end(h, True)
        raise ct.WinError(err)
    if not end(h, False):
        raise ct.WinError(ct.get_last_error())


def build(tag, jobs, *, exact=True):
    check(os.name == 'nt', 'Use Windows')
    cfg = project()
    base = output(tag)
    check(not base.exists(), 'Choose a new output folder')
    ids = sources(ROOT/'src', cfg, exact=exact)
    if not safe(TOOLS).exists():
        from prepare import prepare
        prepare()
    tools = toolchain()
    base.mkdir(parents=True)
    work = base/'native'
    work.mkdir()
    tmp = work/'temp'
    tmp.mkdir()
    env = environment(cfg, tmp)
    for name in ids:
        write(base/'source'/name, read(ROOT/'src'/name))
    check(sources(base/'source', cfg, exact=exact) == ids, 'Snapshot changed')
    write(work/'application.ico', read(PROJECT/'application.ico'))
    write(work/'application.rc', read(PROJECT/'application.rc'))
    save(base/'inputs.json', dict(sources=ids, tools=tools, icon=ICON_SHA, resource=RC_SHA,
         project=CONFIG_SHA, compiler_environment=env, platform=platform.platform(),
         acp=ct.windll.kernel32.GetACP(), oemcp=ct.windll.kernel32.GetOEMCP(),
         jobs=jobs, game_executed=False))
    root = TOOLS/'native'
    cl = root/cfg['compiler']
    link = root/cfg['linker']
    rc, rc_dll, mt = [root/n for n in cfg['resource_tools']]

    def compile_unit(item):
        obj = item['object']
        source = base/'source'/item['source']
        args = [cl, *cfg['compile'], '/Fo'+obj, source]
        failures = []
        # With newly extracted VC9 binaries the OS may briefly refuse to
        # load C2. Only retry this diagnostic, with identical verified inputs
        # and no partial object. Preserve each attempt in its own log.
        for attempt in range(5):
            log = obj + (f'.retry{attempt}' if attempt else '') + '.log'
            row = run_tool(work, env, log, args)
            if row['exit'] == 0:
                return dict(command=row, name=obj, sha256=sha(read(work/obj)),
                            source=item['source'], failed_attempts=failures)
            report = read(work/log).lower()
            if (attempt == 4 or row['exit'] != 2 or (work/obj).exists() or
                    b'd8027' not in report or b'c2.dll' not in report):
                raise RuntimeError('Compilation failed. See ' + str(work/log))
            failures.append(row)
            print(f'{obj}: D8027 loading c2.dll, retry {attempt+1}/4', flush=True)
            time.sleep(2**attempt)
            for binary in (cl, cl.with_name('c2.dll')):
                check(sha(read(binary)) == tools[binary.relative_to(root).as_posix()],
                      'Compiler component changed')
            check(sha(read(source)) == ids[item['source']], 'Compile input changed')

    with ThreadPoolExecutor(jobs) as pool:
        compiled = list(pool.map(compile_unit, cfg['translation_units']))
    objects = [r['name'] for r in compiled]
    check(objects == [i['object'] for i in cfg['translation_units']], 'Object sequence changed')
    save(base/'compile.json', compiled)
    print(len(objects), 'compiled translation units', flush=True)
    commands = []
    commands.append(invoke(work, env, 'rc.log', [rc, '/foapplication.res', 'application.rc']))
    res = sha(read(work/'application.res'))
    args = [link, *cfg['link'], *objects, 'application.res', *cfg['sdk']]
    commands.append(invoke(work, env, 'link.log', args))
    exe = work/'game.exe'
    pre = read(exe)
    write(base/'before-manifest.exe', pre)
    waits = [ready(exe)]
    commands.append(invoke(work, env, 'mt.log', [mt, '-nologo', '-manifest', 'game.exe.manifest',
                                                '-out:merged.xml']))
    merged = read(work/'merged.xml')
    head, xml = merged.split(b'\r\n', 1)
    check(head == b'\xef\xbb\xbf<?xml version="1.0" encoding="UTF-8" standalone="yes"?>',
          'Unexpected SDK manifest declaration')
    check(read(exe) == pre, 'Link output changed')
    add_manifest(exe, xml)
    mid = read(exe)
    write(base/'before-checksum.exe', mid)
    check(Image(mid).resource(24, 1, 1033) == xml, 'Embedded manifest differs')
    check(Image(mid).resource(3, 1, 1033) == read(work/'application.ico')[22:], 'Icon mismatch')
    for name in ('.text', '.rdata', '.data'):
        check(Image(mid).section(name) == Image(pre).section(name), 'Payload changed during manifest update')
    waits.append(ready(exe))
    commands.append(invoke(work, env, 'release.log', [link, '/edit', '/release', 'game.exe']))
    final = read(exe)
    at = Image(mid).opt+64
    check(mid[:at] == final[:at] and mid[at+4:] == final[at+4:], 'Unexpected checksum edits')
    check(sources(base/'source', cfg, exact=exact) == sources(ROOT/'src', cfg, exact=exact) == ids,
          'Sources changed')
    check(all(sha(read(work/r['name'])) == r['sha256'] for r in compiled), 'An object changed')
    check(toolchain() == tools and project() == cfg, 'Toolchain changed')
    check(sha(read(work/'application.res')) == res and sha(read(work/'application.ico')) == ICON_SHA
          and sha(read(work/'application.rc')) == RC_SHA, 'Resource inputs changed')
    artifacts = {n: sha(read(work/n)) for n in ('game.exe', 'game.map', 'game.pdb', 'game.exe.manifest',
                 'merged.xml', 'application.res')}
    rec = dict(project=CONFIG_SHA, source=digest(ids), native_tools=TOOL_SHA, objects=objects,
               commands=commands, inputs=sha(read(base/'inputs.json')), compile=sha(read(base/'compile.json')),
               pre_manifest=sha(pre), embedded_manifest=sha(xml), api='UpdateResourceW(24, 1, 1033)',
               pre_checksum=sha(mid), waits=waits, artifacts=artifacts, size=len(final),
               game_executed=False)
    save(base/'native.json', rec)
    print('Native', len(final), 'bytes', sha(final))
    return base


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('name', help='New directory name beneath build')
    cli.add_argument('--jobs', type=int, choices=range(1, 9), default=4)
    cli.add_argument('--native-only', action='store_true',
                     help='Allow source edits and stop after creating the local EXE and PDB')
    opts = cli.parse_args()
    build(opts.name, opts.jobs, exact=not opts.native_only)
    if not opts.native_only:
        from identity import replay
        replay(opts.name)
