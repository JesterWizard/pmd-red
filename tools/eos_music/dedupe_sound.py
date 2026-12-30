#!/usr/bin/env python3
"""Keep one copy of each identical key table and sample across sound/songs/sky_*.s.

    tools/eos_music/dedupe_sound.py OUTDIR      (the sky build runs this)

Writes each sound/songs/sky_*.s to OUTDIR with the duplicates taken out; the
sources stay as the converters wrote them, so reconverting one song cannot
leave another pointing at the wrong table.

Each converted song carries its own 128-byte key-split tables, and each sample
bank (music, jingles, effects) its own WaveData, so many are byte-identical.
The later copies are removed and their references point at the first, which is
made .global.
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
KEYS = re.compile(r"(?P<label>sky_\w+_keys):\n(?P<body>(?:\t\.byte\t[\d, ]+\n){8})")
WAVE = re.compile(r'(?P<label>sky\w*_wav_\w+):\n(?P<body>\t\.hword\t0x0000, \w+[^\n]*\n(?:\t\.word\t\d[^\n]*\n){3}'
                  r'\t\.incbin\t"(?P<bin>[^"]+)"\n)')


def main(argv):
    if len(argv) != 1:
        sys.exit(__doc__)
    out = Path(argv[0])
    out.mkdir(parents=True, exist_ok=True)
    paths = sorted((ROOT / "sound" / "songs").glob("sky_*.s"))
    texts = {p: p.read_text() for p in paths}
    first, rename = {}, {}
    for p in paths:
        for pattern in (KEYS, WAVE):
            def one(m):
                body = re.sub(r"[ \t]*@[^\n]*", "", m["body"])
                if pattern is WAVE:
                    head = body.split("\t.incbin")[0]
                    key = (head, (ROOT / m["bin"]).read_bytes())
                else:
                    key = body
                keep = first.setdefault(key, m["label"])
                if keep == m["label"]:
                    return m[0]
                rename[m["label"]] = keep
                return ""
            texts[p] = pattern.sub(one, texts[p])
    if rename:
        words = re.compile(r"\b(" + "|".join(sorted(rename, key=len, reverse=True)) + r")\b")
        for p in paths:
            texts[p] = words.sub(lambda m: rename[m[1]], texts[p])
    # a kept label another file now names is made global
    for keep in sorted(set(rename.values())):
        home = next(p for p in paths if re.search(rf"^{keep}:", texts[p], re.M))
        used = any(re.search(rf"\b{keep}\b", texts[p]) for p in paths if p != home)
        if used and not re.search(rf"\.global\t{keep}$", texts[home], re.M):
            texts[home] = re.sub(rf"^{keep}:", f"\t.global\t{keep}\n{keep}:", texts[home], count=1, flags=re.M)
    for p in paths:
        (out / p.name).write_text(texts[p])
    print(f"sky sound: {len(rename)} duplicate tables and samples left out")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
