"""Extract the x86 build files from a verified Visual Studio 2008 Express SP1 ISO.

The three products are self-extracting Windows cabinets. Their MSI databases
are opened read-only to resolve file IDs. No setup or custom action is run.
"""
import ctypes as ct
import mmap
import struct
from contextlib import contextmanager
from ctypes import wintypes as wt

from project import check, relative, sha, write


def read_table(path, query, count):
    db = ct.WinDLL('msi.dll', winmode=0x800)
    handle = wt.UINT
    out = ct.POINTER(handle)

    def api(name, *args):
        proc = getattr(db, 'Msi'+name)
        proc.argtypes = args
        proc.restype = wt.UINT
        return proc

    open_db = api('OpenDatabaseW', wt.LPCWSTR, wt.LPCWSTR, out)
    view = api('DatabaseOpenViewW', handle, wt.LPCWSTR, out)
    execute = api('ViewExecute', handle, handle)
    fetch = api('ViewFetch', handle, out)
    field = api('RecordGetStringW', handle, wt.UINT, wt.LPWSTR, ct.POINTER(wt.DWORD))
    close = api('CloseHandle', handle)

    @contextmanager
    def use(fn, *args):
        h = handle()
        status = fn(*args, ct.byref(h))
        check(status == 0, f'Cannot open MSI data ({status})')
        try:
            yield h
        finally:
            close(h)

    with use(open_db, str(path), None) as h, use(view, h, query) as cur:
        status = execute(cur, 0)
        check(status == 0, f'MSI query failed ({status})')
        rec = handle()
        text = ct.create_unicode_buffer(1024)
        while True:
            status = fetch(cur, ct.byref(rec))
            if status == 259:  # ERROR_NO_MORE_ITEMS
                break
            check(status == 0, f'MSI fetch failed ({status})')
            try:
                values = []
                for i in range(1, count+1):
                    size = wt.DWORD(len(text))
                    status = field(rec, i, text, ct.byref(size))
                    check(status == 0, f'MSI text field error ({status})')
                    values.append(text.value)
                yield values
            finally:
                close(rec)


class CabinetEntry(ct.Structure):
    _fields_ = [('name', wt.LPCWSTR), ('size', wt.DWORD), ('error', wt.DWORD),
                ('date', wt.WORD), ('time', wt.WORD), ('flags', wt.WORD),
                ('target', wt.WCHAR * 260)]


class FilePaths(ct.Structure):
    _fields_ = [('target', wt.LPCWSTR), ('source', wt.LPCWSTR),
                ('error', wt.UINT), ('flags', wt.DWORD)]


def unpack_cabinet(path, wanted):
    """Extract only the named members into predetermined private paths."""
    cabinet = ct.WinDLL('setupapi.dll', use_last_error=True, winmode=0x800).SetupIterateCabinetW
    callback = ct.WINFUNCTYPE(wt.UINT, ct.c_void_p, wt.UINT, ct.c_void_p, ct.c_void_p)
    cabinet.argtypes = [wt.LPCWSTR, wt.DWORD, callback, ct.c_void_p]
    cabinet.restype = wt.BOOL
    remaining = {name.casefold(): target for name, target in wanted.items()}
    failures = []
    for target in remaining.values():
        check(not target.exists(), f'Duplicate output {target.name}')
        check(len(str(target).encode('utf-16le')) < 520, 'Please use a shorter project path')
        target.parent.mkdir(parents=True, exist_ok=True)

    @callback
    def visit(context, event, arg, unused):
        try:
            if event == 0x11:  # SPFILENOTIFY_FILEINCABINET
                entry = CabinetEntry.from_address(arg)
                target = remaining.pop(entry.name.casefold(), None)
                if target is None:
                    return 2  # FILEOP_SKIP
                entry.target = str(target)
                return 1  # FILEOP_DOIT
            if event == 0x13:  # SPFILENOTIFY_FILEEXTRACTED
                status = FilePaths.from_address(arg).error
                if status:
                    failures.append(ct.WinError(status))
                    return status
            if event == 0x12:  # never follow another cabinet path
                return 1223
            return 0
        except BaseException as exc:
            failures.append(exc)
            return 0 if event == 0x11 else 1223

    ok = cabinet(str(path), 0, visit, None)
    if failures:
        raise failures[0]
    if not ok:
        raise ct.WinError(ct.get_last_error())
    return remaining


# Match complete embedded cabinets by the CFHEADER size and the SHA-256 of
# the container. Do not mount the ISO or rely on a hardcoded disc offset.
PACKAGES = {
    'vc': (61574122, '5327e5959a47e71fb654fde667f700893bcea223055f5e0233fcbd4c89e2bc33',
           'vs_setup.msi', ['vs_setup.cab']),
    'sdk': (12972750, 'd15acd6d256f94665d791b07018d7b402c16c619a590129d9644e4834aa2986c',
            'VistaClientHeadersLibs-x86.msi', [
                'VistaClientHeadersLibs-VistaClient_Headers-common.0.cab',
                'VistaClientHeadersLibs-VistaClient_Headers-common.1.cab',
                'VistaClientHeadersLibs-VistaClient_Headers-common.2.cab',
                'VistaClientHeadersLibs-VistaClient_Libs_x86-common.0.cab',
            ]),
    'tools': (981233, 'af9b6bfc64f67eeb7cbefdaa7093ddaaa6d4cd506ea7e9ae384f4f6f930e861a',
              'VistaClientExpressTools-x86.msi',
              ['VistaClientExpressTools-VistaClientExpressTools-common.0.cab']),
}


def cabinets(iso, work):
    required = {size: (tag, checksum) for tag, (size, checksum, _, _) in PACKAGES.items()}
    with iso.open('rb') as stream, mmap.mmap(stream.fileno(), 0, access=mmap.ACCESS_READ) as image:
        pos = 0
        while required:
            start = image.find(b'MSCF\0\0\0\0', pos)
            check(start >= 0, 'Missing Visual Studio cabinet')
            pos = start + 8
            size = struct.unpack_from('<I', image, pos)[0]
            if size not in required:
                continue
            tag, expected = required[size]
            payload = image[start:start+size]
            if sha(payload) == expected:
                write(work/(tag+'.cab'), payload)
                del required[size]


# Directory identifiers are the MSI Component.Directory_ values without the
# merge module suffix. Keep the CRT and PDB services local to the compiler.
VC_HEADERS = {
    'ado_include': 'include', 'include_sys': 'include/sys',
    'include_cliext': 'include/cliext', 'DR_47635': 'include/msclr',
    'DR_47636': 'include/msclr/com', 'DR_48460': 'include/CodeAnalysis',
    'VC7lib': 'lib',
}
VC_TOOLS = {
    'bin': {'cl.exe', 'link.exe', 'c1.dll', 'c1xx.dll', 'c2.dll', 'lib.exe',
            'cvtres.exe', 'dumpbin.exe'},
    'bin_1033': {'clui.dll', 'linkui.dll'},
    'CommonIDE': {'msobj80.dll', 'mspdb80.dll', 'mspdbcore.dll', 'mspdbsrv.exe'},
    'DR_54954': {'msvcr90.dll', 'msvcp90.dll', 'microsoft.vc90.crt.manifest'},
}
SDK_DIRS = {'Include': 'include', 'gl': 'include/gl', 'Lib': 'lib'}


def destination(tag, folder, name):
    if tag == 'vc':
        if folder in VC_HEADERS:
            return 'vc/' + VC_HEADERS[folder] + '/' + name
        if name.lower() in VC_TOOLS.get(folder, ()):
            return ('vc/bin/1033/' if folder == 'bin_1033' else 'vc/bin/') + name.lower()
    if tag == 'sdk' and folder in SDK_DIRS:
        return 'sdk/' + SDK_DIRS[folder] + '/' + name
    if tag == 'tools' and name in ('RC.Exe', 'RcDll.Dll', 'mt.exe'):
        return 'sdk/bin/' + name
    return None


def install(iso, work, root):
    cabinets(iso, work)
    query = ('SELECT `File`.`File`, `File`.`FileName`, `Component`.`Directory_` '
             'FROM `File`, `Component` WHERE `File`.`Component_` = `Component`.`Component`')
    for tag, (_, _, database, archives) in PACKAGES.items():
        print('Extracting', database, flush=True)
        files = {name: work/tag/name for name in [database, *archives]}
        check(not unpack_cabinet(work/(tag+'.cab'), files), 'Incomplete installer')
        targets = {}
        for key, filename, folder in read_table(files[database], query, 3):
            name = filename.split('|')[-1]
            subdir = folder.split('.')[0]
            dest = destination(tag, subdir, name)
            if dest:
                targets[key] = root/relative(dest)
        check(len(targets) == {'vc': 291, 'sdk': 1963, 'tools': 3}[tag],
              'Unexpected MSI file count for ' + tag)
        for name in archives:
            targets = unpack_cabinet(files[name], targets)
        check(not targets, 'Cabinet did not contain all files for ' + tag)
