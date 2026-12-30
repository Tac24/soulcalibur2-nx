# SPDX-License-Identifier: GPL-3.0-or-later
"""The Character Profiles viewer's pack (/2/503 on every disc), with the guests' own parts.

It has 96 parts: 0, the profiles' and stages' text; 1-31, each character's three cameras in the viewer (its menu's, the
profile's and the voices': six floats each); 32-63 and 64-95, each character's voices with the Japanese and with the
English ones: a u32 count, that many pairs of u16 (kind of line, which of them), a u16 count and that many u16 (the
order they are listed in). Each disc has its own guest's and leaves the others' empty, and an empty part's offset is the
next one's: on the Xbox Link (27) and Heihachi (28) had Spawn's cameras (29's) and his list of lines.

The game has 0x12000 bytes of memory for it, so the parts are written without their padding to 128 bytes: the pack with
both guests is smaller than the disc's. (guest/profiles.cpp in the PC version, the same bytes.)"""
import struct

from olnk import build_pack, pack_parts

ENTRY = 503                     # /2
PARTS, VOICES, VOICES_ENGLISH = 96, 32, 64
CAMERAS = 3 * 6                 # 32-bit values
ROOM = 0x12000


def _parts(pack, big_endian):
    parts = pack_parts(pack, big_endian)
    if parts is None or len(parts) != PARTS:
        raise ValueError("the profile viewer's file is not what was expected")
    return parts


def _trimmed(part, index, big_endian):
    """What a part holds, without its padding, in the Xbox's byte order."""
    if not part or index == 0:
        return bytes(part)
    order = ">" if big_endian else "<"
    if index < VOICES:
        return struct.pack("<%dI" % CAMERAS, *struct.unpack_from(order + "%dI" % CAMERAS, part, 0))
    lines, = struct.unpack_from(order + "I", part, 0)
    listed, = struct.unpack_from(order + "H", part, 4 + 4 * lines)
    count = 2 * lines + 1 + listed
    return struct.pack("<I%dH" % count, lines, *struct.unpack_from(order + "%dH" % count, part, 4))


def profiles_with(xbox, own, big_endian, character):
    """The Xbox's pack with `character`'s cameras and voice lists from that guest's own disc."""
    out = [_trimmed(part, i, False) for i, part in enumerate(_parts(xbox, False))]
    theirs = _parts(own, big_endian)
    for i in (character, VOICES + character, VOICES_ENGLISH + character):
        if not theirs[i]:
            raise ValueError("the profile viewer's file has no part for character %d" % character)
        out[i] = _trimmed(theirs[i], i, big_endian)
    pack = build_pack(out, alignment=0x10)
    if len(pack) > ROOM:
        raise ValueError("the profile viewer's file is too large (%d bytes)" % len(pack))
    return pack
