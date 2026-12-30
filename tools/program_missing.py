#!/usr/bin/env python3
"""tools/program_missing.py <generated dir> <output.c>

The lifted functions that are called but have no body, each as one that stops the game by name
(recomp_program_missing). third_party/doa2u-re/recomp-runtime/CMakeLists.txt makes this file for the PC build; the
Switch's needs it too."""
import re
import sys
from pathlib import Path

defined, used = set(), {}
for path in sorted(Path(sys.argv[1]).glob("recomp_*.c")):
    text = path.read_text()
    defined.update(re.findall(r"void\s+(sub_[0-9A-Fa-f]+)\s*\(\s*void\s*\)\s*\{", text))
    used.update(dict.fromkeys(re.findall(r"sub_[0-9A-Fa-f]+", text)))
missing = [name for name in used if name not in defined]
source = "#include <stdint.h>\nvoid recomp_program_missing(uint32_t);\n"
source += "".join("void %s(void) { recomp_program_missing(0x%su); }\n" % (name, name[4:]) for name in missing)
output = Path(sys.argv[2])
if not output.exists() or output.read_text() != source:
    output.write_text(source)
print("[program_missing] %d fail-loud stubs for absent bodies" % len(missing))
