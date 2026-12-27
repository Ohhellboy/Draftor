# SPDX-License-Identifier: Apache-2.0
"""Exercise both app slots using fill bytes, the compiled B table and the new app."""
import sys
from pathlib import Path
import struct
import zlib
from slot_check import active, verify

table = Path(sys.argv[1]).read_bytes()
image = Path(sys.argv[2]).read_bytes()
assert len(table) == 3072 and len(image) < 2**22
for seq in (1, 2):
    base = bytearray(b"\xff"*2**24)
    base[0x8000:0x8c00] = table
    struct.pack_into("<I", base, 0xe000, seq)
    struct.pack_into("<I", base, 0xe01c, zlib.crc32(base[0xe000:0xe004], 0xffffffff))
    label, _, _, off, size = active(base)
    assert label == f"app{seq-1}"
    after = bytearray(base)
    after[off:off+len(image)] = image
    verify(base, after, image)
    for pos in (0x8090, 0x9000, 0xe000, 0xf000, off+18, off+size-1):
        after[pos] ^= 1
        try:
            verify(base, after, image)
        except ValueError:
            pass
        else:
            raise AssertionError(pos)
        after[pos] ^= 1
    print("PASS synthetic", label, "pre/post, table, NVS, OTA, payload and tail corruption")
