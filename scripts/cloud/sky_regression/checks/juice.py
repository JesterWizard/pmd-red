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
    expect(state in (12, 13), f"the Juice Bar did not reach serving after the dance (state {state})")
    # EoS: the drink is named, described, and the menu comes back
    f = yield from t.wait(lambda f: t.events.get("juice_reaction") == f.n, "the drink")
    t.snap(f, "reaction")
    reaction = t.run.data.get("juice_reaction") or ""
    expect("drank the" in reaction and "Oran Berry" in reaction, f"the drink line: {reaction!r}")
    f = yield from t.wait(lambda f: t.events.get("juice_end_texts") == f.n, "the menu again")
    texts = (t.run.data.get("juice_end_texts") or "").replace("~27", "'")
    expect("anything else" in texts, f"no menu after the drink: {texts[-200:]!r}")
    for bad in ("Ta-da", "drank the juice", "How is it"):
        expect(bad not in texts, f"a line EoS does not have: {bad!r}")
    for line in ("Welcome to the fresh and", "to make a", "drink for"):
        expect(line in texts, f"missing line {line!r}")
    return f"{changed} dance samples changed; state {state}; {reaction[-60:]!r}"
