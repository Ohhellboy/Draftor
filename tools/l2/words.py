#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Offline BGU1 editor for the Waveshare L2 R1 test pairing. Python 3.9+, POSIX."""
import argparse
import fcntl
import hashlib
import json
import os
import re
import stat
import struct
import sys
import time
import unicodedata
import zlib
from dataclasses import dataclass
from pathlib import Path

ROOT = "BGIME_L2_R1_WORDS"
FILES = ("A.BGU", "B.BGU")
NS, BUNDLE, N = 0x48414E494D450001, 17304919664082782091, 242979
LIMIT = 4096  # TEST_ONLY, device checks combined occupancy
HEADER = struct.Struct("<4sHHIIQQQQIIII")
ROW = struct.Struct("<32sIIBBBB24s55s32s5x")
MAX_BYTES = ((64 + 160*LIMIT + 511)//512 + 1)*512
HERE = Path(__file__).resolve().parent
TABLE = HERE / "l2_spelling.hpp"
if not TABLE.is_file():
    TABLE = HERE.parents[1] / "integration/product/src/l2_spelling.hpp"
RULES = TABLE.read_text(encoding="utf-8")
XH = dict(re.findall(r'\{"([a-z]+)","([a-z]*)"\}', RULES))
EXTRA = set(map(int, re.search(r"// rare: ([0-9,]+)", RULES)[1].split(",")))
PAIR = {"shared.hns": 32384515, "shared.hnv": 64770048,
        "full_pinyin.hnm": 2080808, "full_pinyin.hnv": 68608,
        "full_pinyin_base.hbo": 8219096, "full_pinyin_base.hnv": 266240,
        "xiaohe.hnm": 2756648, "xiaohe.hnv": 91136,
        "xiaohe_base.hbo": 11986536, "xiaohe_base.hnv": 388096,
        "wubi86.hnm": 1482792, "wubi86.hnv": 50176,
        "wubi86_base.hbo": 7369432, "wubi86_base.hnv": 239616}


def check(ok, why):
    if not ok:
        raise ValueError(why)


def identity(word):
    # Round2 v0.1 registry/history/build_m4_shared_lexical_store.py key_for_surface.
    desc = dict(canonical_form_namespace="zh-Hans", canonical_surface=word,
                identity_model="HANIME_ORTHOGRAPHIC_COMMIT_ENTRY_V1", normalization="NFC")
    return hashlib.sha256(json.dumps(desc, ensure_ascii=False, sort_keys=True,
                                     separators=(",", ":")).encode("utf-8")).digest()


def uint(data, offset):
    return struct.unpack_from("<I", data, offset)[0]


class Release:
    def __init__(self, card):
        ime = card / "HANIME/IME"
        base = ime / "B_SHORT_TEXT_20261018"
        for name, length in PAIR.items():
            check((base / name).stat().st_size == length, f"正式资源不匹配 {name}")
        for name, length in (("relations.bgr", 3587304), ("relations.hnv", 117760)):
            check((card / "WAVESHARE_R7_L1_AREV1_RES_20261112" / name).stat().st_size == length,
                  f"学习索引不匹配 {name}")
        font = (ime / "R1_API080/matched28.hbf1").read_bytes()
        check(zlib.crc32(font) == 0xEEE33093 and len(XH) == 408, "字形或音节表不匹配")
        self.glyphs = {uint(font, 28 + 8*i) for i in range(20534)} | EXTRA
        self.db = (base / "shared.hns").read_bytes()
        check(self.db[:24] == struct.pack("<4sIQQ", b"HSH4", 4, NS, BUNDLE)
              and uint(self.db, 72) == N and zlib.crc32(self.db) == 0x187892AC,
              "正式共享词库不匹配")

    def record(self, i):
        page, pos = divmod(i, 63)
        off = 512 + 4096*page + pos*64 + (16 if pos < 7 else 64)
        return self.db[off:off+64]

    def locate(self, word):
        k, lo, hi = identity(word), 0, N
        while lo < hi:
            mid = (lo + hi) // 2
            if self.record(mid)[:32] < k:
                lo = mid + 1
            else:
                hi = mid
        r = self.record(lo) if lo < N else b""
        formal = r[:32] == k
        if formal:
            pos = struct.unpack_from("<Q", self.db, 184)[0] + uint(r, 50)
            text = r[54:54+r[49]] if r[49] else self.db[pos:pos+uint(r, 54)]
            check(text == word.encode(), f"系统提交词形冲突 {word}")
        return k, lo+1, formal

    def row(self, entry):
        word, py, source, rev = entry
        check(2 <= len(word) <= 8, f"“{word}”须为 2–8 个汉字")
        check(unicodedata.normalize("NFC", word) == word, f"“{word}”不是 NFC 词形")
        for ch in word:
            check(0x4e00 <= ord(ch) <= 0x9fff, f"“{word}”含范围外字符 {ch}")
            check(ord(ch) in self.glyphs, f"“{word}”缺少字形 {ch}")
        parts = py.split(" ")
        check(len(parts) == len(word), f"“{word}”与读音“{py}”需一字一音，音节间用一个空格")
        for part in parts:
            check(part in XH, f"“{word}”的音节“{part}”不在拼音表内，请用小写无声调拼音")
        check(re.fullmatch(r"[A-Za-z0-9._-]{1,32}", source), f"来源名无效 {source!r}")
        check(1 <= rev <= 0xffffffff, f"“{word}”来源版本越界")
        k, hint, _ = self.locate(word)
        return ROW.pack(k, hint, rev, 3*len(word), len(py), len(source), 0,
                        word.encode(), py.encode(), source.encode())


def preview(rel, entry):
    rel.row(entry)
    word, py, source, _ = entry
    parts = py.split()
    xh = ("小鹤 " + "".join(XH[p] for p in parts)) if all(XH[p] for p in parts) else "仅全拼"
    kind = "复用系统身份" if rel.locate(word)[2] else "用户词"
    return f"{word}  {py}  全拼 {''.join(parts)}  {xh}  {kind}  来源 {source}"


def seal(gen, crc):
    data = struct.pack("<4sQI", b"OKR1", gen, crc)
    return data + struct.pack("<I", zlib.crc32(data)) + bytes(492)


def encode(rel, entries, gen, parent):
    check(0 <= parent < gen < 2**64, "代号或父代无效")
    check(len(entries) <= LIMIT, f"共 {len(entries)} 条，超过本次试验包的 {LIMIT} 条登记")
    check(len({(e[0], e[2]) for e in entries}) == len(entries), "词形和来源重复")
    rows = b"".join(rel.row(e) for e in sorted(entries))
    size = (64 + len(rows) + 511) // 512 * 512
    body = bytearray(HEADER.pack(b"BGU1", 1, 64, size, len(entries), gen, parent,
                                 NS, BUNDLE, 0x41335231, 1, 0, 0) + rows)
    body.extend(bytes(size-len(body)))
    struct.pack_into("<I", body, 56, zlib.crc32(body))
    return bytes(body) + bytes(512)


@dataclass
class Slot:
    index: int
    gen: int
    parent: int
    entries: list
    accepted: bool


def decode(rel, data, index=0):
    check(1024 <= len(data) <= MAX_BYTES, "文件长度越界")
    _, _, _, size, n, gen, parent, *rest = HEADER.unpack_from(data)
    check(size+512 == len(data) and n <= LIMIT and 64+160*n <= size, "长度或容量字段无效")
    entries = []
    for i in range(n):
        _, _, rev, a, b, c, _, word, py, src = ROW.unpack_from(data, 64 + 160*i)
        entries.append((word[:a].decode(), py[:b].decode(), src[:c].decode(), rev))
    canonical = encode(rel, entries, gen, parent)
    check(canonical[:-512] == data[:-512], "配对、版本、身份、布局或 CRC 不符")
    ack = data[-512:]
    check(ack in (bytes(512), seal(gen, uint(data, 56))), "确认区非零且损坏")
    return Slot(index, gen, parent, entries, any(ack))


def readslots(directory):
    result = []
    for name in FILES:
        path = directory / name
        try:
            st = path.lstat()
        except FileNotFoundError:
            result.append(None)
            continue
        check(stat.S_ISREG(st.st_mode) and st.st_nlink == 1, f"拒绝非独立文件 {path}")
        with path.open("rb") as f:
            result.append(f.read(MAX_BYTES+1))
    return result


def resolve(rel, raw):
    valid, bad = [], []
    for i, data in enumerate(raw):
        if data is None:
            continue
        try:
            valid.append(decode(rel, data, i))
        except ValueError as exc:
            bad.append(f"{FILES[i]} 无效，{exc}")
    if len(valid) == 2 and valid[0].gen == valid[1].gen:
        check(raw[0] == raw[1], "冲突，同一代出现两份不同内容或确认状态，已停止")
        valid.pop()
    accepted = max((s for s in valid if s.accepted), key=lambda s: s.gen,
                   default=Slot(-1, 0, 0, [], True))
    drafts = [s for s in valid if not s.accepted]
    check(len(drafts) <= 1, "两份未确认草稿，无法判断，请先保留两槽并核对")
    draft = drafts[0] if drafts else None
    if draft and (draft.parent != accepted.gen or draft.gen <= accepted.gen):
        bad.append("草稿父代与确认代冲突")
    return accepted, draft, bad


def describe(state, details=False):
    accepted, draft, bad = state
    for line in bad:
        print("警告", line)
    for title, slot in (("设备上次已接受", accepted), ("本次待载入", draft)):
        if slot and slot.gen:
            meta = f"  {FILES[slot.index]}  代 {slot.gen}  父 {slot.parent}" if details else ""
            print(f"{title} {len(slot.entries)} 条{meta}")
        else:
            print(title, "无")


def write_slot(directory, rel, original, index, data):
    decode(rel, data)
    check(readslots(directory) == original, "写前复核发现确认代或草稿改变，未写入")
    path = directory / FILES[index]
    flags = os.O_WRONLY | os.O_NOFOLLOW | (os.O_CREAT | os.O_EXCL if original[index] is None else 0)
    fd = os.open(path, flags, 0o600)
    try:
        check(os.write(fd, data) == len(data), "写入不完整")
        os.ftruncate(fd, len(data))
        os.fsync(fd)
    finally:
        os.close(fd)
    # Some removable volumes do not implement directory fsync. A failed sync
    # is deliberately surfaced, even when a readback looks valid.
    snapshot = readslots(directory)
    check(snapshot[index] == data and snapshot[1-index] == original[1-index],
          "读回不一致或另一槽已改变")
    decode(rel, snapshot[index], index)


def run(args, rel, directory, lock):
    original = readslots(directory)
    state = resolve(rel, original)
    accepted, draft, bad = state
    cmd = args.command
    if cmd in ("status", "list"):
        describe(state, cmd == "status")
        if cmd == "list":
            for label, slot in (("已接受", accepted), ("草稿", draft)):
                if slot:
                    for entry in slot.entries:
                        print(label, preview(rel, entry))
        return
    entry = (args.word, args.reading, args.source, 1)
    if cmd == "preview":
        print(preview(rel, entry))
        return
    describe(state)
    check(not bad or cmd == "discard", "存在损坏或父代冲突，未覆盖。保留副本后可显式 discard")
    check(not (bad and not accepted.gen and not draft), "无可验证的旧代，保留原件并换空白测试目录")
    entries = list((draft or accepted).entries)
    if cmd == "discard":
        if not draft and not bad:
            print("没有待撤销的修改")
            return
        entries = list(accepted.entries)
    elif cmd == "load-tsv":
        import csv
        with args.table.open(encoding="utf-8", newline="") as stream:
            entries = [(r["word"], r["reading"], r["source"], int(r.get("revision") or 1))
                       for r in csv.DictReader(stream,delimiter="\t")]
        check(entries, "空表请使用 clear")
    elif cmd == "clear":
        entries = []
    else:
        old = next((r for r in entries if (r[0], r[2]) == (args.word, args.source)), None)
        if cmd == "remove":
            check(old, f"“{args.word}”无来源 {args.source}，未移出")
            entries.remove(old)
        else:
            print(preview(rel, entry))
            check(cmd != "edit" or old, f"未找到“{args.word}”的来源 {args.source}")
            if old:
                if old[1] == args.reading:
                    print("相同词和读音已存在，未重复写入")
                    return
                check(cmd == "edit", f"“{args.word}”已有读音，请用 edit 修改")
                entries.remove(old)
                entry = (*entry[:3], old[3]+1)
            entries.append(entry)
    gen = max(time.time_ns(), accepted.gen+1, (draft.gen+1 if draft else 1))
    data = encode(rel, entries, gen, accepted.gen)
    index = 1-accepted.index if accepted.gen else (draft.index if draft else 0)
    try:
        directory.mkdir(exist_ok=True)
        check(not directory.is_symlink(), "拒绝链接目录")
        write_slot(directory, rel, original, index, data)
        os.fsync(lock)
    except (ValueError, OSError, KeyError) as exc:
        print("写回未获确认，不能保证已保存。请重新挂载核对。当前可读状态如下", file=sys.stderr)
        describe(resolve(rel, readslots(directory)), True)
        raise ValueError(str(exc)) from exc
    if cmd in ("remove", "clear"):
        print(f"{args.word or '全部个人来源'} 将移出并保留学习。系统和其他来源不受影响。")
    if cmd == "discard":
        print("已用确认内容重新生成草稿")
    print(f"已写入待载入包，共 {len(entries)} 条。设备尚未接受，请安全弹出并冷启动。")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--card", type=Path, required=True, help="已解压的测试卡根目录")
    sub = parser.add_subparsers(dest="command", required=True)
    parser.set_defaults(word=None, reading=None, source="mine")
    for cmd in ("status", "list", "preview", "add", "edit", "remove", "discard", "clear", "load-tsv"):
        p = sub.add_parser(cmd)
        if cmd == "load-tsv": p.add_argument("table", type=Path)
        if cmd in ("preview", "add", "edit", "remove"):
            p.add_argument("word")
            if cmd != "remove":
                p.add_argument("reading", help="一字一音的拼音，整体加引号")
            p.add_argument("--source", default="mine")
    args = parser.parse_args()
    try:
        card = args.card.resolve(strict=True)
        directory = card / ROOT
        check(not directory.is_symlink(), "拒绝链接目录")
        lock = os.open(card, os.O_RDONLY | os.O_DIRECTORY)
        try:
            fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
            run(args, Release(card), directory, lock)
        finally:
            os.close(lock)
    except (ValueError, OSError, KeyError) as exc:
        print("操作未完成，未确认新的写入。", exc, file=sys.stderr)
        return 2
    return 0


if __name__ == "__main__":
    sys.exit(main())
