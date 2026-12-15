import struct
import sys
from pathlib import Path

image = Path(sys.argv[1]).read_bytes()
w, h = struct.unpack_from(">II", image, 16)
entry = struct.pack("<HHHBBBBHHII", 0, 1, 1, w % 256, h % 256, 0, 0, 1, 32, len(image), 22)
Path("icon.ico").write_bytes(entry + image)
