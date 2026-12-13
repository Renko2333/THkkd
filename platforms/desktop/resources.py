import json
import struct
import sys
from pathlib import Path

groups = json.loads(Path(sys.argv[1]).read_text(encoding="utf-8"))
items = [item for group in groups for item in group["items"]]
with Path("Options.inc").open("w", encoding="utf-8") as out:
    def strings(key, rows):
        return ", ".join(json.dumps(row[key], ensure_ascii=False) for row in rows)

    out.write("enum class Option { " + ", ".join(item["id"] for item in items) + " };\n")
    out.write("constexpr const char* groups[] = {" + strings("title", groups) + "};\n")
    out.write("constexpr OptionSpec options[] = {\n")
    for item in items:
        value = int(item.get("default", 0))
        low = item.get("min", 0)
        high = item.get("max", len(item["choices"]) - 1 if "choices" in item else 1)
        label = json.dumps(item["label"], ensure_ascii=False)
        stored = "true" if "default" in item else "false"
        out.write(f'    {{"{item["id"]}", {label}, {value}, {low}, {high}, {stored}}},\n')
    out.write("};\n")
    for item in items:
        if "choices" in item:
            names = ", ".join(json.dumps(text, ensure_ascii=False) for text in item["choices"])
            out.write(f'constexpr const char* {item["id"]}_labels[] = {{{names}}};\n')

image = Path(sys.argv[2]).read_bytes()
w, h = struct.unpack_from(">II", image, 16)
entry = struct.pack("<HHHBBBBHHII", 0, 1, 1, w % 256, h % 256, 0, 0, 1, 32, len(image), 22)
Path("icon.ico").write_bytes(entry + image)
