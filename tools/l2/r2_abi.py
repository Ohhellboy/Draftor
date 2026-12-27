#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Measure class layouts with the actual ESP32-S3 compiler, outside the build."""
from pathlib import Path
import json, re, shutil, subprocess, sys

def run(t):
    assert __debug__ and str(t).startswith("/private/tmp/bgime-l2-")
    b=t/"candidate-fw/TestBuilds/s3/WAVESHARE_RLCD42_ROT180"
    db=json.loads((b/"build/compile_commands.json").read_text())
    out=t/"candidate-layout"
    out.mkdir()
    sizes={}
    for version in ("R1","R2"):
        source=t/("ref" if version=="R1" else "candidate-fw")/"integration/product"
        dest=out/version;dest.mkdir()
        pin=b/"libraries/HanimePinned/src"
        dst=dest/"pinned"
        shutil.copytree(pin,dst)
        # R1 and R2 differ only in these headers and the corresponding
        # translation units. Replace all Core sources in the probe copy.
        for f in (source/"dependencies/core").rglob("*"):
            if not f.is_file():continue
            rel=f.relative_to(source/"dependencies/core")
            if rel.parts[0]=="include":target=dst/rel.relative_to("include")
            elif rel.parts[0]=="src":target=dst/"core"/rel.relative_to("src")
            else:continue
            if target.is_file():shutil.copyfile(f,target)
        sketch=b/"build/sketch"
        for name in ("bitmap_index.cpp","personal_index.hpp"):shutil.copyfile(source/"src"/name,dest/name)
        sizes[version]={}
        for key in ("bitmap_index.cpp","state_v3.cpp","exact_ranker.cpp"):
            entry=next(r for r in db if r["file"].endswith("/"+key))
            args=[s.replace(str(pin),str(dst)) for s in entry["arguments"][:-3] if s!="-MMD"]
            unit=dest/key if key=="bitmap_index.cpp" else dst/"core"/key
            dump=dest/(key+".classes")
            args.extend(["-I"+str(sketch),"-fdump-lang-class="+str(dump),str(unit),"-o",str(dest/(key+".o"))])
            subprocess.run(args,cwd=entry["directory"],check=True)
            for typ,n,align in re.findall(r"^Class (.+)\n\s+size=(\d+) align=(\d+)",dump.read_text(),re.M):
                if typ in ("r1::PersonalIndex::Impl","r1::PersonalIndex","hanime::RankItem","hanime::StateBatch",
                           "hanime::StateBatch::Impl","hanime::StateBatch::Impl::Member","hanime::StateBatch::Impl::Node",
                           "hanime::ExactRanker::Impl","r1::IndexCost","hanime::UserFact"):
                    sizes[version][typ]=[int(n),int(align)]
        assert len(sizes[version])==10,sizes
    print(json.dumps(sizes,indent=2))
if __name__=="__main__":run(Path(sys.argv[1]).resolve())
