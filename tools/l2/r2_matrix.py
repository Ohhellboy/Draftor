#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Identical Host driver, original archive copies only. No device paths."""
from pathlib import Path
import argparse, shutil, subprocess, csv, sys, struct, re
import words
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from generate_learning_index import source_map

def score(raw,count):
    # Python integer arithmetic from A_REV1, independent of the C++ code.
    x=abs(raw)+1024
    e=x.bit_length()-1
    level=(e-10)*4096 + ((x-2**e)*4096)//(2**e)
    main=(level if raw>=0 else -level)+4096*max(0,min(48,count-1))
    return main*2**33+raw+2**32

def rows(s,kind):
    return [(k,int(v),int(ref),int(n)) for k,v,ref,n in
            (line.split()[1:] for line in s.splitlines() if line.startswith(kind+" "))]

def summary(s):
    for line in s.splitlines():
        if line.startswith("COST "):
            yield line.split()[1],dict(x.split("=",1) for x in line.split()[2:])

def matrix(temp,delivery,out,versions):
    assert __debug__ and str(temp).startswith("/private/tmp/bgime-l2-")
    sample=delivery/"samples/128"; history=delivery/"baseline/host/run"
    source,_=source_map(temp/"ref-card/HANIME/IME/B_SHORT_TEXT_20261018","full_pinyin")
    rel=words.Release(temp/"ref-card")
    def tsv(path):
        with path.open() as f:return list(csv.DictReader(f,delimiter="\t"))
    entries=tsv(sample/"words.tsv"); ids=tsv(history/"selected.tsv")
    assert len(entries)==len(ids)==128
    counts={x["stable_key"]:int(x["count"]) for x in ids}
    assert len(counts)==128 and all(v==1 for v in counts.values())
    assert all("SLK1:"+words.identity(x["word"]).hex()==x["stable_key"] for x in ids)
    assert sum(x["source"]=="system" for x in ids)==64
    assert (history/"keys.txt").read_text().splitlines()==[x["word"] for x in ids]
    out.mkdir()
    stats=[]; checks=[]
    def oracle(code,stage,more=None,custom=None):
        system={}
        for (name,ref),paths in source.items():
            if name.decode()!=code:continue
            r=rel.record(ref-1)
            raw=struct.unpack_from("<i",r,32)[0]+max(i[0] for i in paths)
            system["SLK1:"+r[:32].hex()]=raw,ref
        floor=min((v[0] for v in system.values()),default=0)-1
        # ColdWords assigns a stable per-view ref at the first row of a spelling.
        seen=set()
        for entry in sorted(custom if custom is not None else (entries if stage!="B0" else []),
                            key=lambda x:(x["word"],x["reading"],x["source"])):
            key,ref,formal=rel.locate(entry["word"])
            seen.add(key)
            if entry["reading"].replace(" ","")!=code:continue
            system.setdefault("SLK1:"+key.hex(),(floor,ref if formal else words.N+len(seen)))
        c=(counts.copy() if stage=="B2" else {})
        if more:c.update(more)
        return sorted([(k,score(raw,c.get(k,0)),ref,c.get(k,0)) for k,(raw,ref) in system.items()],
                      key=lambda x:(-x[1],x[0]))
    def equal(got,want,label):
        if got!=want:
            mismatch=next(((i,g,w) for i,(g,w) in enumerate(zip(got,want)) if g!=w),None)
            raise AssertionError((label,len(got),len(want),mismatch))
        checks.append(f"{label} PASS exact_rows={len(got)}")
    for version in versions:
        name="ref" if version=="R1" else "new"
        card=temp/(name+"-card"); exe=temp/(name+"-build")/"r2_probe"
        assert exe.is_file() and card.resolve()==card
        logs=out/version;logs.mkdir()
        scratch=temp/("used-"+out.name+"-"+version);scratch.mkdir()
        owned=[card/n for n in (words.ROOT,"BGIME_L2_R1_STATE","TEST_DOCS")]
        assert not any(p.exists() or p.is_symlink() for p in owned), "use a fresh scratch card"
        def run(stage,cmd,arg="",resume=False,custom=None):
            label="-".join([stage,cmd]+([arg] if arg and cmd!="verify" else []))
            print(version,label,flush=True)
            if not resume:
                if custom is not None:
                    owned[0].mkdir()
                    inp=[(x["word"],x["reading"],x["source"],1) for x in custom]
                    (owned[0]/words.FILES[0]).write_bytes(words.encode(rel,inp,1,0))
                elif stage=="B2":
                    # Keep the device-confirmed B1 payload, as in the original session.
                    b1=scratch/"B1-cost-jian"/words.ROOT
                    confirmed=(b1/"A.BGU").read_bytes()
                    initial=(sample/words.ROOT/"A.BGU").read_bytes()
                    assert confirmed[:-512]==initial[:-512] and confirmed[-512:]==words.seal(1,words.uint(initial,56))
                    shutil.copytree(b1,owned[0])
                elif stage!="B0":shutil.copytree(sample/words.ROOT,owned[0])
                if stage=="B2":shutil.copytree(history/owned[1].name,owned[1])
            p=subprocess.run([exe,cmd]+([arg] if arg else []),stdout=subprocess.PIPE,stderr=subprocess.STDOUT,
                             text=True,timeout=120)
            s=p.stdout
            (logs/(label+".log")).write_text(s)
            if cmd!="promote" or p.returncode:
                save=scratch/label;save.mkdir()
                for n in owned:
                    if n.exists():
                        assert not n.is_symlink()
                        n.rename(save/n.name)
            assert p.returncode==0 and ("PASS "+cmd+"\n") in s,(label,s[-1300:])
            for phase,c in summary(s):stats.append(dict(version=version,case=label,phase=phase,**c))
            return s
        for stage in ["B0","B1","B2"]:
            if stage=="B2":
                verified=run("B2","verify",str(history/"keys.txt"))
                assert {line.split()[1] for line in verified.splitlines() if line.startswith("KEY ")}==set(counts)
                checks.append(version+" B2 verified all 128 SLK1 identities, 64 formal refs, 鹿邮=0")
            run(stage,"typing")
            checks.append(version+" "+stage+" product jia -> jian + repeat")
            for code in ["jian","xian","luyou"]:
                label=version+" "+stage+" "+code
                want=oracle(code,stage);s=run(stage,"cost",code)
                equal(rows(s,"FIRST"),want[:7],label+" first")
                if len(want)>7:
                    equal(rows(s,"NEXT"),want[7:14],label+" next")
                    equal(rows(s,"BACK"),want[:7],label+" back")
                else:assert "NO_NEXT has_more=0" in s
                if version=="R2":
                    assert all(int(c["fallback"])==0 and int(c["scans"])==0 for _,c in summary(s))
                s=run(stage,"all",code)
                equal(rows(s,"ITEM"),want,label+" exhaustive forward + reverse")
        run("pure","endpoints",custom=[dict(word="鹿邮编辑部",reading="lu you bian ji bu",source="mine")])
        checks.append(version+" official-empty raw=-1 RangeExhausted before + after")
        resumed=run("B2","resume")
        equal(rows(resumed,"NEXT"),oracle("jian","B2")[7:14],version+" resume anchored query")
        promoted=oracle("jian","B2",{"SLK1:"+words.identity("兼").hex():2})
        assert promoted[5][2:]==(169462,2)
        for choice in ["deer","high"]:
            for when in ["stable","during"]:
                s=run("B2",when,choice)
                want=promoted if choice=="high" else oracle("jian","B2")
                equal(rows(s,"PAGE"),want[:6],version+" "+when+" "+choice+" Composition")
        run("B2","promote")
        s=run("promoted","all","jian",True)
        equal(rows(s,"ITEM"),promoted,version+" 兼 Count2 reopen + forward + reverse")
        if version=="R2":
            for cmd in ("bounds","edit","abort","readfail","lost","retire","replace","admission","cachefail","unavailable"):
                s=run("B2",cmd);checks.append(f"{version} {cmd} PASS")
                if cmd in ("admission","cachefail"):
                    want=oracle("jian","B2")
                    for kind,v in [("FIRST",want[:7]),("NEXT",want[7:14]),("BACK",want[:7])]:
                        equal(rows(s,kind),v,"R2 "+cmd+" fallback "+kind)
            custom=[dict(word=w,reading="lu you",source="test") for w in ["路由","陆游","路人","鹿邮"]]
            mix=run("extra","all","luyou",custom=custom)
            equal(rows(mix,"ITEM"),oracle("luyou","B1",custom=custom),"serial formal members, absent alias + pure")
    with (out/"cost.csv").open("w") as f:
        w=csv.DictWriter(f,fieldnames=stats[0]);w.writeheader();w.writerows(stats)
    (out/"oracle.log").write_text("\n".join(checks)+"\n")
    print("PASS",len(checks),"comparisons and counterexamples")
if __name__=="__main__":
    pa=argparse.ArgumentParser()
    pa.add_argument("scratch",type=Path);pa.add_argument("delivery",type=Path);pa.add_argument("out",type=Path)
    pa.add_argument("--version",choices=["R1","R2"])
    a=pa.parse_args()
    matrix(a.scratch.resolve(),a.delivery.resolve(),a.out.resolve(),[a.version] if a.version else ["R1","R2"])
