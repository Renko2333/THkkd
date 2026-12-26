"""Prepare the original x86 tools locally from two pinned vendor downloads."""
import argparse
import hashlib
import http.client
import os
import subprocess
import sys
import tempfile
import time
import urllib.request
from pathlib import Path

sys.path.insert(0, str(Path(__file__).absolute().parent))
from project import (BUILD, TOOLS, TOOL_SHA, check, project, read, safe, save, toolchain, write)

VS = ('https://download.microsoft.com/download/e/8/e/e8eeb394-7f42-4963-a2d8-29559b738298/'
      'VS2008ExpressWithSP1ENUX1504728.iso', 784902144,
      '6d3b5eedfa461969c5d645871b53002d162a2e238486900d2fdf71774d53fb91')
DX = ('https://dxlib.xsrv.jp/DxLib/DxLib_VC3_09.exe', 14127519,
      '44b15d1d19cd4b673a87f2079d8150d2ce11bf5a47ae0ced12f13ae4d72d193a')


def verify(path, length, expected):
    check(path.is_file() and path.stat().st_size == length, f'Unexpected length for {path}')
    with path.open('rb') as f:
        actual = hashlib.file_digest(f, 'sha256').hexdigest()
    check(actual == expected, f'SHA-256 mismatch for {path} ({actual})')


def download(package):
    url, size, expected = package
    cache = safe(BUILD/'downloads')
    cache.mkdir(parents=True, exist_ok=True)
    name = url.rsplit('/', 1)[1]
    target = safe(cache/name)
    if target.exists():
        verify(target, size, expected)
        print('Verified cached', name, flush=True)
        return target

    # Keep an interrupted transfer for the next invocation. Discard a range
    # prefix if the server only supports full responses. Always hash the
    # complete file before opening it as an archive.
    part = safe(cache/(name+'.part'))
    for attempt in range(3):
        offset = part.stat().st_size if part.is_file() else 0
        if offset >= size:
            break
        headers = {'Range': f'bytes={offset}-'} if offset else {}
        request = urllib.request.Request(url, headers=headers)
        print('Downloading', name, f'({offset:,}/{size:,} bytes)', flush=True)
        try:
            with urllib.request.urlopen(request, timeout=150) as response:
                check(response.geturl().lower().startswith('https://'), 'Insecure download redirect')
                if response.status == 200:
                    offset = 0
                else:
                    check(response.status == 206 and offset and
                          response.getheader('Content-Range') == f'bytes {offset}-{size-1}/{size}',
                          'Unexpected HTTP range')
                with part.open('ab' if offset else 'wb') as output:
                    received = offset
                    while block := response.read(1024*1024):
                        received += len(block)
                        check(received <= size, 'Unexpected download size')
                        output.write(block)
                        if received // 2**26 != (received-len(block)) // 2**26:
                            print(f'  {received:,}/{size:,} bytes', flush=True)
                    if received == size:
                        break
        except (OSError, http.client.HTTPException) as exc:
            if attempt == 2:
                raise RuntimeError(f'Download failed for {url}. Check the network or place '
                                   f'the verified package in {cache}') from exc
            print('Retrying after', exc, flush=True)
        time.sleep(2**attempt)
    try:
        verify(part, size, expected)
    except ValueError:
        if part.exists() and part.stat().st_size >= size:
            raise ValueError(f'Invalid download. Remove {part} and try again.') from None
        raise
    part.rename(target)
    print('Verified', name, expected, flush=True)
    return target


def extract_dxlib(archive, staging, dest):
    # The SFX contains two copies. Match only the project directory ending
    # in "_VC用", never the sample project. No installer is executed.
    headers = ['DxCompileConfig.h', 'DxDataType.h', 'DxDataTypeWin.h', 'DxDirectX.h',
               'DxLib.h', 'DxPixelShader.h', 'DxVertexShader.h']
    libs = ['DxDrawFunc.lib', 'DxLib.lib', 'DxLibW.lib', 'DxUseCLib.lib', 'DxUseCLibW.lib',
            'libbulletcollision_vc6.lib', 'libbulletdynamics_vc6.lib', 'libbulletmath_vc6.lib',
            'libjpeg.lib', 'libpng.lib', 'libtheora_static.lib', 'ogg_static.lib',
            'vorbis_static.lib', 'vorbisfile_static.lib', 'zlib.lib']
    patterns = ['DxLib_VC/*_VC*/'+name for name in headers+libs]
    tar = Path(os.environ['SystemRoot'])/'System32'/'tar.exe'
    staging.mkdir()
    print('Extracting DX Library 3.09', flush=True)
    result = subprocess.run([str(tar), '-xf', str(archive), '--strip-components', '2', *patterns],
                            stdin=subprocess.DEVNULL, capture_output=True, cwd=staging,
                            creationflags=subprocess.CREATE_NO_WINDOW, timeout=120)
    check(result.returncode == 0 and {p.name for p in staging.iterdir()} == set(headers+libs),
          'Windows tar.exe could not extract the 7z payload. '
          + result.stderr.decode('utf8', errors='replace')[:300])
    for name in headers+libs:
        write(dest/('include' if name in headers else 'lib')/name, read(staging/name))


def prepare():
    check(os.name == 'nt' and sys.maxsize > 2**32, 'Use 64-bit Python on Windows')
    project()
    if safe(TOOLS).exists():
        toolchain()
        print('Verified existing toolchain', TOOL_SHA, flush=True)
        return

    import vc9
    image = download(VS)
    dxlib = download(DX)
    with tempfile.TemporaryDirectory(dir=safe(BUILD), prefix='prepare-') as folder:
        work = safe(Path(folder))
        candidate = work/'inputs'
        vc9.install(image, work, candidate/'native')
        extract_dxlib(dxlib, work/'dx', candidate/'native'/'dxlib')
        ids = toolchain(candidate)
        save(candidate/'inputs.json', dict(packages=[VS, DX], files=ids, inventory=TOOL_SHA))
        candidate.rename(TOOLS)
    print('Installed and verified', len(ids), 'toolchain files', TOOL_SHA, flush=True)


if __name__ == '__main__':
    argparse.ArgumentParser(description=__doc__).parse_args()
    prepare()
