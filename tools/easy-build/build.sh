#!/bin/bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Builds soulcalibur2.nro from a player's own Default.xbe. Runs inside the devkitPro image, from a clone of this
# repository in the container: Build-Windows.bat and build-mac-linux.sh start it. The player's folder is /game: their
# Default.xbe is read from it and soulcalibur2.nro written to it, and nothing else leaves the container.
set -euo pipefail
CAPSTONE_URL=https://files.pythonhosted.org/packages/15/3e/3a4f45dd4eda6fc8051f76bf3ed50ead6040d827000371211fbaaf057625/capstone-5.0.7-py3-none-manylinux_2_17_x86_64.manylinux2014_x86_64.whl
CAPSTONE_SHA256=b809a9654844ce0d35099121a851ddd2ab2689df1ff6687037babcedcaae6391
MANIFEST=27d85a478d24951658c07b85534a8b662050c3f2948af6d59cd93b6cd88d3f07

cd "$(dirname "$0")/../.."
say() { printf '\n== %s\n' "$*"; }
stop() { printf '\nERROR: %s\n' "$*" >&2; exit 1; }

xbe=$(find /game -maxdepth 1 -iname default.xbe | head -1)
[ -n "$xbe" ] || stop "Default.xbe is not in the folder. Put your own there, beside the file you started, and try again."

say "1 of 4: checking your Default.xbe"
mkdir -p private/disc private/program/disasm private/program/generated private/program/metadata private/venv/bin private/site
python3 tools/easy-build/prepare_xbe.py "$xbe" private/disc/Default.xbe || stop "that file cannot be used."
echo "It is the right one."

say "2 of 4: getting the last tool"
curl -fsSL --retry 4 -o private/capstone.whl "$CAPSTONE_URL" || stop "a download failed. Check the internet connection and try again."
echo "$CAPSTONE_SHA256  private/capstone.whl" | sha256sum -c --quiet || stop "a download was damaged. Try again."
python3 -m zipfile -e private/capstone.whl private/site
# (tools/build_game.py runs private/venv/bin/python; the image has no venv)
printf '#!/bin/sh\nPYTHONPATH="%s${PYTHONPATH:+:$PYTHONPATH}" exec python3 "$@"\n' "$PWD/private/site" > private/venv/bin/python
chmod +x private/venv/bin/python

say "3 of 4: converting the game's program (about 10 minutes, with nothing new on the screen)"
python3 tools/build_game.py lift || stop "the conversion failed."
grep -q "$MANIFEST" private/program/receipt.json || echo "(The result is not the one this version was tested with. Going on.)"

# Each of the large files takes about 1.5 GB of memory to compile.
memory=$(awk '/MemAvailable/ {print int($2 / 1048576)}' /proc/meminfo)
jobs=$((memory / 2)); cores=$(nproc)
[ "$jobs" -le "$cores" ] || jobs=$cores
[ "$jobs" -ge 1 ] || jobs=1
say "4 of 4: building (10 to 40 minutes, $jobs at a time)"
export DEVKITPRO=/opt/devkitpro PATH=/opt/devkitpro/tools/bin:$PATH
python3 -c "import sys; sys.path.insert(0, 'tools'); import build_game; build_game.merge()"
cmake -S switch -B build/switch -DCMAKE_TOOLCHAIN_FILE=/opt/devkitpro/cmake/Switch.cmake -DCMAKE_BUILD_TYPE=Release \
    -G Ninja > private/configure.log 2>&1 || { tail -20 private/configure.log; stop "the build could not be set up."; }
ninja -C build/switch -j "$jobs" soulcalibur2_nro 2>&1 | tee private/build.log | while IFS= read -r line; do
    case $line in "["[0-9]*/*) printf '\r   %s   ' "${line%%]*}]" ;; esac
done || true
echo
[ -f build/switch/soulcalibur2.nro ] || {
    grep -E 'error|Killed' private/build.log | head -10
    stop "the build failed. If it says \"Killed\", give Docker more memory (its Settings, Resources) and try again."
}
# (written whole, then named: an old one stays until the new one is there)
cp build/switch/soulcalibur2.nro /game/soulcalibur2.nro.new
mv /game/soulcalibur2.nro.new /game/soulcalibur2.nro
version=$(sed -n 's/^ *VERSION "\([0-9.]*\)"$/\1/p' switch/CMakeLists.txt)
say "Done: soulcalibur2.nro, version $version, is in your folder. Copy it to switch/soulcalibur2/ on the SD card."
