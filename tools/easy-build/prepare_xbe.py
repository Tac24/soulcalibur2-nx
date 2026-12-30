#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""prepare_xbe.py <Default.xbe> <output>

Checks a player's own Default.xbe and writes the copy the build takes: the USA release as it is with the media patch
(runtime/sc2_xbe.h), or the retail disc's with that one byte changed."""
import hashlib
import struct
import sys

PATCHED = "7ce12851850ab46766f77c612b251afe7c8bd81f879e11b4836bdf766be542c6"
RETAIL = "d7c2e1fc993350821e3f7e13cfd1c9d4ba6a7bf91011005bdd1f843899efb730"
EUROPEAN = ("4ad4e124a1773a6f78acf46397073affe9415cde576fe6e242e3260a0e41a1ec",
            "074463537bf0a2753c72aa6ef1b438851b281954a7ec0cc7919f2464477b5292")
ADDRESS, FROM, TO = 0x1068C7, 0x7D, 0xEB


def file_offset(data, address):
    base, = struct.unpack_from("<I", data, 0x104)
    count, headers = struct.unpack_from("<II", data, 0x11C)
    for i in range(count):
        _, start, _, raw, size = struct.unpack_from("<IIIII", data, headers - base + i * 0x38)
        if start <= address < start + size:
            return address - start + raw
    raise ValueError("the media check is not in this file")


def main():
    with open(sys.argv[1], "rb") as f:
        data = bytearray(f.read())
    found = hashlib.sha256(data).hexdigest()
    if found == RETAIL:
        at = file_offset(data, ADDRESS)
        if data[at] == FROM:
            data[at] = TO
        found = hashlib.sha256(data).hexdigest()
    if found in EUROPEAN:
        sys.exit("This Default.xbe is from the European disc. The build needs the USA (NTSC-U) Xbox disc's.")
    if found != PATCHED:
        sys.exit("This Default.xbe is not one the build knows. It needs an unchanged one from the USA (NTSC-U) Xbox\n"
                 "disc of Soulcalibur II. (SHA-256 of yours: %s)" % hashlib.sha256(open(sys.argv[1], "rb").read()).hexdigest())
    with open(sys.argv[2], "wb") as f:
        f.write(data)


if __name__ == "__main__":
    main()
