#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Run only against a fresh, extracted release under /private/tmp/bgime-l2-*."""
import argparse
import itertools
from pathlib import Path
import re
import shutil
import struct
import subprocess
import sys
import zlib
from unittest import mock

import fixtures as fx
import words as w

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from generate_learning_index import source_map

if not __debug__:
    raise RuntimeError("Run with assertions enabled")
parser = argparse.ArgumentParser()
parser.add_argument("card", type=Path)
parser.add_argument("host", type=Path)
parser.add_argument("out", type=Path)
args = parser.parse_args()
card, host, out = [a.resolve() for a in (args.card, args.host, args.out)]
assert str(card).startswith("/private/tmp/bgime-l2-") and host.is_file()
assert card.name == "card" and out.parent == card.parent
assert all(not (card/d).exists() for d in [w.ROOT, "BGIME_L2_R1_STATE", "TEST_DOCS"])
out.mkdir()
fixture = out / "synthetic"
fixture.mkdir()
evidence = out / "evidence"
evidence.mkdir()
rel = w.Release(card)
words = card / w.ROOT
counter = itertools.count()
base = card / "HANIME/IME/B_SHORT_TEXT_20261018"
source, _ = source_map(base, "full_pinyin")


def fresh():
    target = fixture / str(next(counter))
    target.mkdir()
    for path in [words, card/"BGIME_L2_R1_STATE", card/"TEST_DOCS"]:
        if path.exists():
            assert not path.is_symlink()
            path.rename(target/path.name)


def snapshot(entries, gen=1, parent=0, accepted=False):
    b = w.encode(rel, entries, gen, parent)
    return b[:-512]+w.seal(gen, w.uint(b, 56)) if accepted else b


def install(entries):
    words.mkdir()
    (words/w.FILES[0]).write_bytes(snapshot(entries))


def pc(*params, fail=False):
    proc = subprocess.run([sys.executable, "-B", str(w.HERE/"words.py"), "--card", str(card), *params],
                          stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, timeout=30)
    print("words", *params, "\n"+proc.stdout.rstrip())
    assert proc.returncode == (2 if fail else 0), params
    return proc.stdout


def state():
    return w.resolve(rel, w.readslots(words))


def run(cmd, tag="", expect=None):
    p = subprocess.run([host, cmd], stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, timeout=120)
    if p.returncode:
        print(p.stdout[-1200:])
        raise AssertionError(cmd)
    text = p.stdout
    (evidence/(f"{next(counter):03}-{tag}{cmd}.log")).write_text(text)
    print(tag+cmd, "\n"+"\n".join(s for s in text.splitlines() if not s.startswith("ITEM ")))
    if expect is not None:
        assert f"gen={expect} " in text, (cmd, text, expect)
    return text


def rejected(fn):
    try:
        fn()
    except ValueError as exc:
        print("expected rejection", exc)
    else:
        raise AssertionError("accepted bad input")


def score(raw, count):
    # Independent fixed-point implementation, using integer division, not product rank calls.
    x = 1024+abs(raw)
    power = 1
    e = 0
    while power*2 <= x:
        power *= 2
        e += 1
    value = (e-10)*4096+(x-power)*4096//power
    main = (value if raw >= 0 else -value) + max(0, min(48, count-1))*4096
    return main*2**33+raw+2**32


def compare(entries, code, counts=None, tag=""):
    actual = run("order-"+code, tag)
    groups = {}
    for (spelling, ref), paths in source.items():
        if spelling.decode() != code:
            continue
        row = rel.record(ref-1)
        k = row[:32]
        raw = struct.unpack_from("<i", row, 32)[0] + max(p[0] for p in paths)
        groups[k] = (raw, ref)
    formal = len(groups)
    floor = min((v[0] for v in groups.values()), default=0)-1
    for word, reading, *_ in entries:
        if reading.replace(" ", "") != code:
            continue
        key, ref, system = rel.locate(word)
        groups.setdefault(key, (floor, ref if system else 0))
    expected = []
    for key, (raw, ref) in groups.items():
        n = (counts or {}).get(key, 0)
        expected.append((key, score(raw, n), ref, n))
    expected.sort(key=lambda it: (-it[1], it[0]))
    result = [s.split()[1:] for s in actual.splitlines() if s.startswith("ITEM ")]
    assert len(expected) == len(result)
    for (k, s, ref, n), (key, value, got, num) in zip(expected, result):
        assert key == "SLK1:"+k.hex() and int(value) == s and int(num) == n, (key, value, s)
        assert (int(got) == ref if ref else int(got) > w.N)
    print(f"ORACLE PASS {code} formal={formal} unique={len(expected)} floor={floor} order + reverse")


def repack(b):
    struct.pack_into("<I", b, 56, 0)
    struct.pack_into("<I", b, 56, zlib.crc32(b[:-512]))
    return bytes(b)


def edited(data, offset, value, fix=False):
    b = bytearray(data)
    b[offset] = value
    return repack(b) if fix else bytes(b)


def update_cases():
    install([fx.DEER])
    run("fault-none", expect=1)
    ack = (words/w.FILES[0]).read_bytes()
    pc("add", "鹿邮编辑部", "lu you bian ji bu")
    first = state()[1].gen
    pc("add", "西鞍", "xi an")
    pc("edit", "鹿邮编辑部", "lu you bian ji pu")
    pc("remove", "西鞍")
    a, d, bad = state()
    assert not bad and d.parent == a.gen == 1 and d.gen > first
    assert d.entries == [fx.DEER, ("鹿邮编辑部", "lu you bian ji pu", "mine", 2)]
    assert (words/w.FILES[0]).read_bytes() == ack
    raw = w.readslots(words)
    pc("add", "鹿邮", "lu you")
    missing = next(chr(cp) for cp in range(0x4e00, 0xa000) if cp not in rel.glyphs)
    for word, py in [("鹿邮编辑部测试组长", "lu you bian ji bu ce shi zu zhang"),
                     ("鹿", "lu"), ("鹿A", "lu a"), ("鹿邮", "lu"),
                     ("鹿邮", "xx you"), ("鹿邮", "lu  you"), ("鹿"+missing, "lu you")]:
        pc("add", word, py, fail=True)
    assert w.readslots(words) == raw
    print("PASS continued draft, original parent, no-op, invalid writes unchanged")
    pc("discard")
    assert state()[1].entries == a.entries
    pc("add", "陆邮", "lu you")
    rejected(lambda: w.write_slot(words, rel, raw, 1, snapshot([fx.WEST], d.gen+2, 1)))
    assert (words/w.FILES[0]).read_bytes() == ack
    import argparse
    op = argparse.Namespace(command="add", word="鹿游", reading="lu you", source="mine")
    original_write = w.os.write
    with mock.patch.object(w.os, "write", side_effect=lambda fd, data: original_write(fd, data[:66])):
        rejected(lambda: w.run(op, rel, words, -1))
    assert (words/w.FILES[0]).read_bytes() == ack and state()[2]
    run("fault-none",expect=1)
    pc("discard")
    with mock.patch.object(w.os, "fsync", side_effect=OSError("injected sync")):
        rejected(lambda: w.run(op, rel, words, -1))
    assert (words/w.FILES[0]).read_bytes() == ack
    print("PASS computer conflict, short write, uncertain fsync preserve accepted")
    fresh()


def corrupt_cases():
    good = snapshot([fx.DEER], 18, 0, True)
    pending = snapshot([fx.WEST], 19, 18)
    bad_length = bytearray(pending)
    struct.pack_into("<I", bad_length, 12, 512)
    bad_pairs = {
        "short": pending[:70], "damaged-seal": edited(pending, -2, 1),
        "gen": edited(pending, 16, 22), "parent": edited(pending, 24, 12),
        "pair": edited(pending, 48, 42, True), "rules": edited(pending, 52, 2, True),
        "ns": edited(pending, 32, 5, True), "bundle": edited(pending, 40, 0, True),
        "key": edited(pending, 64, pending[64]^1, True),
        "hint": edited(pending, 96, pending[96]^1, True),
        "utf8": edited(pending, 108, 255, True),
        "syllable": edited(pending, 132, 33, True),
        "parent-valid-crc": snapshot([fx.WEST], 19, 17),
        "length": edited(pending, 104, 27, True),
        "false512": repack(bad_length),
        "torn-confirm": pending[:-512]+w.seal(18, w.uint(good, 56)),
    }
    words.mkdir()
    a,b = [words/f for f in w.FILES]
    a.write_bytes(good)
    for reason, data in bad_pairs.items():
        b.write_bytes(data)
        run("fault-none", reason+"-", 18)
        assert a.read_bytes() == good and b.read_bytes() == data
        assert w.resolve(rel, [good, data])[2], reason
    b.write_bytes(snapshot([fx.WEST], 18, 0))
    run("fault-none", "same-gen-pending-", 18)
    pc("status", fail=True)
    b.write_bytes(snapshot([fx.WEST], 18, 0, True))
    pc("status", fail=True)
    run("fault-none", "conflicting-", 0)
    for fault in ("open", "short", "sync", "close", "readback"):
        b.write_bytes(pending)
        run("fault-"+fault, expect=18)
        assert a.read_bytes() == good
        accepted, draft, bad = state()
        assert not bad and accepted.gen in (18, 19)
        run("fault-none", "reopen-"+fault+"-", 19)
    fresh()
    install([fx.DEER])
    run("fault-open", "first-", 0)
    run("fault-oom", "first-", 0)
    assert state()[1].gen == 1
    run("fault-none", "first-retry-", 1)
    fresh()
    print("PASS semantic corruption, seal binding, uncertain confirmation and reopen")


def lifecycle():
    pc("add", "鹿邮", "lu you")
    run("learn")
    assert state()[0].entries == [fx.DEER]
    compare([fx.DEER], "luyou", {w.identity("鹿邮"): 3}, "learned-")
    run("unknown")
    run("stale")
    index = card/"BGIME_L2_R1_STATE/a.hns.relations"
    saved = index.read_bytes()
    index.write_bytes(bytes(len(saved)))
    run("broken-index")
    index.write_bytes(saved)
    pc("remove", "鹿邮")
    run("missing")
    pc("add", "鹿邮", "lu you")
    run("restored")
    run("cold0")
    run("scopes")
    swap = subprocess.Popen([host, "swap"], stdin=subprocess.PIPE, stdout=subprocess.PIPE,
                            stderr=subprocess.STDOUT, text=True)
    while True:
        line = swap.stdout.readline()
        assert line
        print(line.rstrip())
        if line.startswith("RETIRED"):
            break
    pc("remove", "鹿邮")
    pc("add", "陆邮", "lu you")
    print(swap.communicate("cold\n", timeout=60)[0])
    assert not swap.returncode
    fresh()
    install(fx.EDGE)
    run("long")
    run("alias")
    for code in ("luyou", "luren", "xian", "luyoubianjibu", "luyoubianjibuceshizu"):
        compare(fx.EDGE, code, tag="edge-")
    pc("remove", "鹿邮", "--source", "other")
    pc("remove", "路由")
    run("cold0")
    compare(state()[0].entries, "luyou", tag="one-source-")
    pc("remove", "路由", "--source", "alt")
    run("cold0")
    compare(state()[0].entries, "luren", tag="removed-")
    run("actions")
    pc("clear")
    run("missing")
    assert not state()[0].entries
    fresh()


def scale():
    for n in (0, 1, 32, 128):
        entries = fx.size(rel, n)
        tag = f"n{n}-"
        if n:
            install(entries)
            example = out/"samples"/str(n)
            example.mkdir(parents=True)
            shutil.copytree(words, example/w.ROOT)
            (example/"words.tsv").write_text("word\treading\tsource\trevision\n"+
                "".join("\t".join(map(str,e))+"\n" for e in entries))
        run("boot", tag)
        for code in ("luyou", "jian", "xian"):
            run("cost-"+code, tag)
        compare(entries, "jian", tag=tag)
        if n == 128:
            old = w.readslots(words)
            pc("add", "鹿游", "lu you", fail=True)
            assert old == w.readslots(words)
            rejected(lambda: w.encode(rel, [("鹿邮", "lu you", str(i), 1) for i in range(512)], 2, 1))
            run("fallback")
            run("high")
            run("overlap")
            compare(entries, "luyou", {w.identity("鹿邮"):1}, "after-overlap-")
            pc("edit", "鹿邮", "lu yao")
            run("boot", "two-full-")
        fresh()


update_cases()
corrupt_cases()
lifecycle()
install([("庄"*8, " ".join(["zhuang"]*8), "bound", 1)])
run("maxcode")
fresh()
scale()
print("PASS BGU1 update, full product, identity, independent rank, growth and faults")
