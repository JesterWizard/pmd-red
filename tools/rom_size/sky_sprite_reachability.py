#!/usr/bin/env python3
"""Sky build: which monster sprites the story can show (documentation/sky_sprite_reachability.md).
Run from the repo root after `make`. The first pass (all sources, conservative); the doc lists the
tight sources the plan uses."""
import re, struct, subprocess, glob, collections
rom=open('pmd_red.gba','rb').read()
def r32(a): return struct.unpack_from('<I',rom,a-0x08000000)[0]
syms={}; sizes={}; byaddr={}
for l in subprocess.run(["arm-none-eabi-nm","-S","pmd_red.elf"],capture_output=True,text=True).stdout.splitlines():
    p=l.split()
    if len(p)==4: syms[p[3]]=int(p[0],16); sizes[p[3]]=int(p[1],16); byaddr.setdefault(int(p[0],16),p[3])
    elif len(p)==3: syms[p[2]]=int(p[0],16); byaddr.setdefault(int(p[0],16),p[2])
# species constants
mon={}
for h in ("include/constants/monster.h","include/constants/sky_gen4.h"):
    for m in re.finditer(r"\b(MONSTER_[A-Z0-9_]+)\s*(?:=\s*|\s+)(0x[0-9A-Fa-f]+|\d+)", open(h).read()):
        mon.setdefault(m.group(1), int(m.group(2),0))
num2name={}
for k,v in mon.items(): num2name.setdefault(v,k)
# gMonsterFiles: {char *name; void *data}
base=syms["gMonsterFiles"]; files=[]
for i in range(sizes["gMonsterFiles"] // 8):
    np_,dp=struct.unpack_from('<II',rom,base-0x08000000+8*i)
    if not (0x08000000<=np_<0x0A000000): break
    nm=rom[np_-0x08000000:np_-0x08000000+12].split(b"\0")[0].decode("latin-1")
    files.append((nm, byaddr.get(dp,hex(dp))))
ax=[(i,n,s) for i,(n,s) in enumerate(files) if n.startswith("ax") and n[2:].isdigit()]
# size per sprite symbol: sum of ELF symbols named s<Name>[^a-z] plus gAx<Name>
names=sorted(sizes)
def spr_size(sym):
    nm=sym[3:]
    pat=re.compile(r"^(s%s(?![a-z])|gAx%s$)"%(re.escape(nm),re.escape(nm)))
    return sum(sizes[s] for s in names if pat.match(s))
# keep-set sources
src_glob = glob.glob("src/sky_*.c")+glob.glob("src/data/ground/sky/*.h")+glob.glob("events/sky/scenes/*.scene")+glob.glob("src/data/sky_*.h")+["src/ground_lives.c","src/data/personality_test2.h"]
keep=collections.defaultdict(set)
for f in src_glob:
    for m in set(re.findall(r"\bMONSTER_[A-Z0-9_]+\b", open(f,errors="replace").read())):
        if m in mon: keep[mon[m]].add(f.split("/")[-1])
dfiles=glob.glob("src/dungeon*.c")+glob.glob("src/dungeon*.h")+glob.glob("include/dungeon*.h")
for f in dfiles:
    for m in set(re.findall(r"\bMONSTER_[A-Z0-9_]+\b", open(f,errors="replace").read())):
        if m in mon: keep[mon[m]].add("dungeon engine")
# Red lives kinds used in sky scenes (kind=N)
lt=syms["gGroundLivesTypeData_811E63C"]
kinds=set()
for f in glob.glob("events/sky/scenes/*.scene"):
    kinds|=set(int(k) for k in re.findall(r"\bkind=(\d+)\b", open(f).read()))
for k in kinds:
    sp=struct.unpack_from('<h',rom,lt-0x08000000+12*k+2)[0]
    if sp>0: keep[sp].add("red lives kind %d"%k)
# report
tot=0; dropped=[]; kept=[]
for i,n,s in ax:
    species=i+1
    if s.endswith("sky") or not s.startswith("gAx"): continue   # EoS sprite or shared
    sz=spr_size(s); tot+=sz
    (kept if species in keep else dropped).append((sz,species,s))
print("Red sprites linked:", len(kept)+len(dropped), f"{tot:,} B")
print("kept (used by the sky story):", len(kept), f"{sum(x[0] for x in kept):,} B")
print("droppable:", len(dropped), f"{sum(x[0] for x in dropped):,} B")
print("kept species:", ", ".join(sorted(num2name.get(sp,str(sp)).replace('MONSTER_','') for _,sp,_ in kept)))
open('/tmp/claude-0/reach_keep.txt','w').write("\n".join(f"{num2name.get(sp,sp)}\t{','.join(sorted(keep[sp]))}" for _,sp,_ in sorted(kept,key=lambda x:x[1])))
