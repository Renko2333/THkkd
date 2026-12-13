from pathlib import Path
import argparse
import re
import shutil
import zipfile

ROOT = Path(__file__).resolve().parent
OUT = ROOT / "dist"
VERSION = dict(line.split("=", 1) for line in (ROOT / "version.properties").read_text().splitlines() if line)
PREFIX = "THkkd-v" + VERSION["version"]
FORBIDDEN = re.compile(r"(\.(dxa|rpy|thkkdmpr|thkkdr|jks|keystore|p12|pfx|pem|key|bundle|data|dat|pdb|log|map)|signing.properties|local.properties)$", re.I)
HOME_PATH = re.compile(rb"[\\/](?:Users|home)[\\/][^\x00-\x1f\\/:\"'<>|]{1,128}[\\/]", re.I)


def check_paths(name, data):
    if HOME_PATH.search(data):
        raise ValueError(f"Personal directory in {name}")


def inspect(path):
    with zipfile.ZipFile(path) as z:
        for name in z.namelist():
            if FORBIDDEN.search(name) or ".." in Path(name).parts:
                raise ValueError(f"Unexpected package entry {name}")
            check_paths(name, z.read(name))


def web():
    folder = ROOT / "build/runtime"
    files = sorted(p for p in folder.rglob("*") if p.is_file())
    allowed = {".js", ".mjs", ".wasm", ".txt", ".woff2", ".css", ".html"}
    for p in files:
        if p.suffix not in allowed:
            raise ValueError(f"Unexpected Web asset {p.name}")
    for name in ["index.html", "settings.mjs", "shell.mjs", "user-data.mjs", "thkkd.mjs", "thkkd.wasm",
                 "importer.mjs", "importer.wasm", "import-worker.mjs", "movies.mjs", "video.mjs", "video.wasm", "video-worker.mjs",
                 "fonts/unifont.woff2", "OFL-Unifont.txt", "GARbro-LICENSE.txt", "FFmpeg-LGPL-2.1.txt",
                 "X87-LICENSE.txt", "miniz-LICENSE.txt", "LICENSE.txt"]:
        if not (folder / name).is_file():
            raise FileNotFoundError(name)
    archive = OUT / (PREFIX + "-Web.zip")
    with zipfile.ZipFile(archive, "w", compression=zipfile.ZIP_DEFLATED, compresslevel=6) as z:
        z.write(ROOT / "platforms/web/launch.cmd", "启动游戏.cmd")
        for p in files:
            z.write(p, "web/" + p.relative_to(folder).as_posix())
    inspect(archive)


def android(unsigned):
    for archive in (ROOT / "third_party/ffmpeg").rglob("*.a"):
        check_paths(archive.name, archive.read_bytes())
    base = ROOT / "platforms/android/app/build/outputs/apk/release"
    source = base / ("app-release-unsigned.apk" if unsigned else "app-release.apk")
    inspect(source)
    with zipfile.ZipFile(source) as z:
        required = {
            "lib/arm64-v8a/libmain.so", "lib/arm64-v8a/libSDL3.so",
            "assets/FFmpeg-LGPL-2.1.txt", "assets/SDL3-LICENSE.txt",
            "assets/OFL-Unifont.txt", "assets/GARbro-LICENSE.txt",
            "assets/x87/X87-LICENSE.txt", "assets/single_headers/LICENSE", "assets/LICENSE",
            "assets/fonts/unifont.otf", "assets/settings.json"
        }
        missing = required.difference(z.namelist())
        if missing:
            raise ValueError(f"Missing APK entries: {sorted(missing)}")
    target = OUT / (PREFIX + "-Android-arm64" + ("-unsigned" if unsigned else "") + ".apk")
    shutil.copyfile(source, target)


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("target", choices=["web", "android", "all"])
    parser.add_argument("--unsigned", action="store_true")
    args = parser.parse_args()
    OUT.mkdir(exist_ok=True)
    if args.target in ("web", "all"):
        web()
    if args.target in ("android", "all"):
        android(args.unsigned)
