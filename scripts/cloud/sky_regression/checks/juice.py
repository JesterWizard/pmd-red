"""Spinda's Juice Bar: the full drink-mixing dialogue and dance."""

import numpy as np

from harness import check, expect


@check("juice", "Spinda's Juice Bar plays the full order dialogue and mixing dance before serving")
def juice_ui(t):
    f = yield from t.wait(lambda f: t.events.get("juice_dance_start") == f.n, "the dance")
    t.snap(f, "mixing")
    shots = []
    shook = False
    while t.events.get("juice_serve_state") != f.n:
        f = yield from t.next("the drink mixing")
        if f.n % 8 == 0:
            shots.append(f.fb.copy())
        if not shook and "Shake it this way" in (f.text or ""):
            t.snap(f, "shake")
            shook = True
    t.snap(f, "afterdance")
    changed = 0
    # Spinda behind the counter (the textbox is below this band).
    for a, b in zip(shots, shots[1:]):
        ar = a[30:95, 100:170].astype(np.int16)
        br = b[30:95, 100:170].astype(np.int16)
        if np.abs(ar - br).max() > 24:
            changed += 1
    texts = ((t.run.data.get("juice_dance_texts") or "") + " | "
             + (t.run.data.get("juice_texts") or "")).replace("~27", "'")
    for line in (" Added the Oran Berry...", " That's right!", " Shake it this way...",
                 " Shake it that way...", " And stir it all around...", " And it's done!"):
        expect(line in texts, f"missing Juice Bar line {line!r}: {texts[-160:]!r}")
    expect(changed >= 3, f"Spinda did not move during the dance ({changed} changed samples)")
    state = t.run.data.get("juice_serve_state")
    expect(state == 12, f"the Juice Bar did not reach serving after the dance (state {state})")
    f = yield from t.wait(lambda f: t.events.get("juice_reaction") == f.n, "Spinda's reaction")
    t.snap(f, "reaction")
    reaction = (t.run.data.get("juice_reaction") or "").replace("~27", "'")
    expect("Spinda" in reaction, f"the reaction line has no Spinda name: {reaction!r}")
    return f"{changed} dance samples changed; state {state}; reaction {reaction[-50:]!r}"
