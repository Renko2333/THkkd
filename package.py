from pathlib import Path
import argparse
import hashlib
import re
import shutil
import sys
import tarfile
import zipfile

ROOT = Path(__file__).resolve().parent
OUT = ROOT / "dist"
VERSION = dict(line.split("=", 1) for line in (ROOT / "version.properties").read_text().splitlines() if line)
PREFIX = "THkkd-v" + VERSION["version"]
UNLOCK = "全开档/scorethkkd.dat"
DOCUMENTS = (
    "附带文档/制作人员.txt",
    "附带文档/背景故事.txt",
    "附带文档/角色设定（自机）.txt",
    "附带文档/角色设定（敌机）.txt",
    "附带文档/汉化组附带文档.txt",
    "附带文档/东方海惠堂系统说明.htm",
    "附带文档/东方海惠堂系统说明_files/11675.jpg",
    "附带文档/东方海惠堂系统说明_files/250px-2.jpg",
    "附带文档/东方海惠堂系统说明_files/300px-1.jpg",
    "附带文档/东方海惠堂系统说明_files/CC-BY-NC-SA88x31.png",
    "附带文档/东方海惠堂系统说明_files/embed.css",
    "附带文档/东方海惠堂系统说明_files/embed.js",
    "附带文档/东方海惠堂系统说明_files/load.css",
    "附带文档/东方海惠堂系统说明_files/load.php",
    "附带文档/东方海惠堂系统说明_files/load_002.css",
    "附带文档/东方海惠堂系统说明_files/load_002.php",
    "附带文档/东方海惠堂系统说明_files/load_003.php",
    "附带文档/东方海惠堂系统说明_files/load_004.php",
    "附带文档/东方海惠堂系统说明_files/poweredby_mediawiki_88x31.png",
    "附带文档/东方海惠堂系统说明_files/smw_button.png",
    "附带文档/东方海惠堂系统说明_files/thbwiki_88x31.png",
)
UNLOCK_SHA256 = "003dd599cfac169c921573745b73cf541055fc39d8720cda2efc28fc12caf88f"
FORBIDDEN = re.compile(r"(\.(dxa|rpy|thkkdmpr|thkkdr|jks|keystore|p12|pfx|pem|key|bundle|data|dat|pdb|log|map)|signing.properties|local.properties)$", re.I)
HOME_PATH = re.compile(rb"[\\/](?:Users|home)[\\/][^\x00-\x1f\\/:\"'<>|]{1,128}[\\/]", re.I)


def check_paths(name, data):
    if HOME_PATH.search(data):
        raise ValueError(f"Personal directory in {name}")


def unlock_file():
    source = ROOT / UNLOCK
    if source.is_symlink() or hashlib.sha256(source.read_bytes()).hexdigest() != UNLOCK_SHA256:
        raise ValueError("Unexpected unlock save")
    return source


def inspect(path, *, training=None, with_unlock=False, with_documents=False):
    expected = {}
    if training:
        expected[training] = (ROOT / "resources/training.bin").read_bytes()
    if with_documents:
        for name in DOCUMENTS:
            expected[name] = (ROOT / name).read_bytes()
    if with_unlock:
        expected[UNLOCK] = unlock_file().read_bytes()
    seen = set()

    def check(name, data):
        if name in seen:
            raise ValueError(f"Duplicate package entry: {name}")
        seen.add(name)
        if name in expected:
            if data != expected[name]:
                raise ValueError(f"Packaged file differs from repository: {name}")
        elif FORBIDDEN.search(name) or ".." in Path(name).parts:
            raise ValueError(f"Unexpected package entry {name}")
        check_paths(name, data)

    if path.name.endswith(".tar.gz"):
        with tarfile.open(path, "r:gz") as archive:
            for entry in archive:
                if not entry.isfile() or not entry.name.startswith("THkkd/"):
                    raise ValueError(f"Unexpected Linux archive entry: {entry.name}")
                name = entry.name.removeprefix("THkkd/")
                if name == "THkkd" and not entry.mode & 0o111:
                    raise ValueError("Linux program is not executable")
                with archive.extractfile(entry) as stream:
                    check(name, stream.read())
    else:
        with zipfile.ZipFile(path) as archive:
            for entry in archive.infolist():
                check(entry.filename, archive.read(entry))

    missing = expected.keys() - seen
    if missing:
        raise ValueError(f"Missing package entries: {sorted(missing)}")


def web():
    folder = ROOT / "build/runtime"
    files = sorted(p for p in folder.rglob("*") if p.is_file())
    allowed = {".js", ".mjs", ".wasm", ".txt", ".woff2", ".css", ".html"}
    for p in files:
        if p.suffix not in allowed and p != folder / "training.bin":
            raise ValueError(f"Unexpected Web asset {p.name}")
    for name in ["index.html", "controls.mjs", "input.mjs", "game.css", "display.mjs", "shell.mjs",
                 "user-data.mjs", "thkkd.mjs", "thkkd.wasm",
                 "importer.mjs", "importer.wasm", "import-worker.mjs", "movies.mjs", "video.mjs", "video.wasm", "video-worker.mjs",
                 "training.bin", "fonts/unifont.woff2", "OFL-Unifont.txt", "GARbro-LICENSE.txt", "FFmpeg-LGPL-2.1.txt",
                 "X87-LICENSE.txt", "miniz-LICENSE.txt", "LICENSE.txt"]:
        if not (folder / name).is_file():
            raise FileNotFoundError(name)
    if b"thkkd_word" in (folder / "thkkd.mjs").read_bytes():
        raise ValueError("Unexpected verification interface in release build")
    archive = OUT / (PREFIX + "-Web.zip")
    with zipfile.ZipFile(archive, "w", compression=zipfile.ZIP_DEFLATED, compresslevel=6) as z:
        z.write(ROOT / "platforms/web/launch.cmd", "启动游戏.cmd")
        z.write(unlock_file(), UNLOCK)
        for name in DOCUMENTS:
            z.write(ROOT / name, name)
        for p in files:
            z.write(p, "web/" + p.relative_to(folder).as_posix())
    inspect(archive, training="web/training.bin", with_unlock=True, with_documents=True)


def android(unsigned):
    for archive in (ROOT / "third_party/ffmpeg").rglob("*.a"):
        check_paths(archive.name, archive.read_bytes())
    base = ROOT / "platforms/android/app/build/outputs/apk/release"
    source = base / ("app-release-unsigned.apk" if unsigned else "app-release.apk")
    inspect(source, training="assets/resources/training.bin")
    with zipfile.ZipFile(source) as z:
        required = {
            "lib/arm64-v8a/libmain.so", "lib/arm64-v8a/libSDL3.so",
            "assets/FFmpeg-LGPL-2.1.txt", "assets/SDL3-LICENSE.txt",
            "assets/OFL-Unifont.txt", "assets/GARbro-LICENSE.txt",
            "assets/x87/X87-LICENSE.txt", "assets/single_headers/LICENSE", "assets/LICENSE",
            "assets/fonts/unifont.otf"
        }
        missing = required.difference(z.namelist())
        if missing:
            raise ValueError(f"Missing APK entries: {sorted(missing)}")
    target = OUT / (PREFIX + "-Android-arm64" + ("-unsigned" if unsigned else "") + ".apk")
    shutil.copyfile(source, target)
    unlock = OUT / (PREFIX + "-FullUnlock.zip")
    with zipfile.ZipFile(unlock, "w", compression=zipfile.ZIP_DEFLATED) as z:
        z.write(unlock_file(), UNLOCK)
    inspect(unlock, with_unlock=True)


def desktop(windows):
    preset = "windows" if windows else "desktop"
    if windows and sys.platform == "win32" and not (ROOT / "build/windows/bin/THkkd.exe").is_file():
        preset = "desktop"
    folder = ROOT / "build" / preset / "bin"
    executable = "THkkd.exe" if windows else "THkkd"
    content = {
        executable: folder / executable,
        UNLOCK: unlock_file(),
        "resources/icon.png": folder / "resources/icon.png",
        "resources/training.bin": folder / "resources/training.bin",
        "resources/unifont.otf": folder / "resources/unifont.otf",
        "LICENSE.txt": ROOT / "LICENSE",
    }
    content.update((name, ROOT / name) for name in DOCUMENTS)
    licenses = ["SDL3-LICENSE.txt", "GARbro-LICENSE.txt", "OFL-Unifont.txt", "FFmpeg-LGPL-2.1.txt",
                "x87/X87-LICENSE.txt", "single_headers/LICENSE", "GCC-Runtime-Library.txt"]
    if windows:
        licenses.append("MinGW-w64-NOTICES.txt")
    for name in licenses:
        entry = "miniz-LICENSE.txt" if name == "single_headers/LICENSE" else Path(name).name
        content["licenses/" + entry] = ROOT / "third_party" / name

    binary = content[executable].read_bytes()
    if windows:
        header = int.from_bytes(binary[60:64], "little")
        valid = binary.startswith(b"MZ") and binary[header:header + 6] == b"PE\x00\x00\x64\x86"
    else:
        valid = binary.startswith(b"\x7fELF\x02\x01") and binary[18:20] == b"\x3e\x00"
    if not valid:
        raise ValueError(f"Expected x86-64 executable: {executable}")
    if windows:
        archive = OUT / (PREFIX + "-Windows-x64.zip")
        with zipfile.ZipFile(archive, "w", compression=zipfile.ZIP_DEFLATED) as z:
            for name, path in content.items():
                z.write(path, name)
    else:
        archive = OUT / (PREFIX + "-Linux-x86_64.tar.gz")
        with tarfile.open(archive, "w:gz", compresslevel=6) as tar:
            for name, path in content.items():
                entry = tarfile.TarInfo("THkkd/" + name)
                stat = path.stat()
                entry.size = stat.st_size
                entry.mtime = int(stat.st_mtime)
                entry.mode = 0o755 if name == executable else 0o644
                with path.open("rb") as data:
                    tar.addfile(entry, data)
    inspect(archive, training="resources/training.bin", with_unlock=True, with_documents=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("target", choices=["web", "android", "windows", "linux", "all"])
    parser.add_argument("--unsigned", action="store_true")
    args = parser.parse_args()
    OUT.mkdir(exist_ok=True)
    if args.target in ("web", "all"):
        web()
    if args.target in ("android", "all"):
        android(args.unsigned)
    if args.target in ("windows", "all"):
        desktop(True)
    if args.target in ("linux", "all"):
        desktop(False)
