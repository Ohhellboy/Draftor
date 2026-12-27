#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Offline only. Validate already saved, non-live Waveshare flash images.
Partition/OTA criteria adapted from Waveshare_A3_PathClean_Device_20261118.
No device enumeration, subprocess, serial, write access, or automatic flashing.
"""
import argparse
import hashlib
import struct
import zlib
from pathlib import Path

EXPECTED = [("nvs", 1, 2, 0x9000, 0x5000), ("otadata", 1, 0, 0xe000, 0x2000),
            ("app0", 0, 16, 0x10000, 0x400000), ("app1", 0, 17, 0x410000, 0x400000),
            ("ime_ro", 64, 0, 0x810000, 0x200000), ("ffat", 1, 129, 0xa10000, 0x5e0000),
            ("coredump", 1, 3, 0xff0000, 0x10000)]
R2 = "e6e36f4775dc9daf2147f63face1958ac8d93f9eed7496d686d543a1a6c3a8bb"


def require(condition, reason):
    if not condition:
        raise ValueError(reason)


def load(path, full=True):
    require(path.is_file() and not path.is_symlink(), "需要独立保存的普通文件")
    n = path.stat().st_size
    require(n == 0x1000000 if full else 0 < n <= 0x400000, "镜像大小错误")
    return path.read_bytes()


def active(data):
    require(len(data) == 0x1000000, "应为 16 MiB 完整镜像")
    table = data[0x8000:0x8c00]
    for i, expected in enumerate(EXPECTED):
        magic, typ, sub, off, size, name, flags = struct.unpack_from("<HBBII16sI", table, 32*i)
        require(magic == 0x50aa and not flags and
                (name.split(b"\0")[0].decode("ascii"), typ, sub, off, size) == expected,
                "非预期的 B 分区表或加密标志")
    pos = 32*len(EXPECTED)
    # ESP-IDF partition table integrity trailer. This is not an identity hash.
    require(table[pos:pos+16] == b"\xeb\xeb"+b"\xff"*14 and
            table[pos+16:pos+32] == hashlib.md5(table[:pos]).digest(), "分区表校验不符")
    valid = []
    for off in (0xe000, 0xf000):
        record = data[off:off+32]
        if record in (b"\xff"*32, bytes(4)+b"\xff"*28):
            continue
        seq, state, crc = struct.unpack("<I20xII", record)
        require(0 < seq < 0xffffffff and state in (2, 0xffffffff)
                and crc == zlib.crc32(record[:4], 0xffffffff), "OTA 状态不明确或校验错误")
        valid.append(seq)
    require(len(valid) == 1, "只接受一条有效、另一条未用的 OTA 记录")
    return EXPECTED[2+(valid[0]-1) % 2]


def verify(before, after, candidate):
    _, _, _, off, size = active(before)
    require(active(after) == active(before), "活动槽变化")
    require(0 < len(candidate) <= size, "目标长度越界")
    end = off + ((len(candidate)+4095)//4096)*4096
    require(before[:off] == after[:off] and before[end:] == after[end:], "写入区域外发生变化")
    require(after[off:off+len(candidate)] == candidate, "App 逐字节读回不符")
    require(after[off+len(candidate):end] == b"\xff"*(end-off-len(candidate)), "末扇区填充异常")


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("action", choices=("pre", "post", "restored"))
    p.add_argument("before", type=Path)
    p.add_argument("other", type=Path)
    p.add_argument("reference", type=Path, nargs="?")
    a = p.parse_args()
    require(not a.before.samefile(a.other), "必须是两份独立读回")
    before, other = load(a.before), load(a.other)
    name, _, _, off, size = active(before)
    if a.action == "restored":
        require(other == before, "恢复后完整镜像不一致")
    else:
        require(a.reference is not None, "缺少对应的 App 参考文件")
        app = load(a.reference, False)
        require(app[0] == 0xe9, "App 头错误")
        if a.action == "pre":
            require(before == other, "两次备份不一致")
            require(before[off:off+len(app)] == app, "留机 App 与受信参考文件不匹配")
        else:
            require(hashlib.sha256(app).hexdigest() == R2, "App 与 R2 TEST_ONLY 配对不符")
            verify(before, other, app)
    print(f"PASS {a.action} active={name} offset={off:#x} size={size:#x}")


if __name__ == "__main__":
    try:
        main()
    except (ValueError, OSError) as exc:
        raise SystemExit("停止核对，" + str(exc))
