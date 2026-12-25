"""Chapter 21 (EoS's M26 scripts: documentation/Features/SkyChapter21.md):
`ch21` plays the ending from the pinnacle back to the demo end's save."""

from harness import check, expect


@check("ch21", "The ending: the flight home, the celebration and the credits to the demo end's save")
def ch21_end(t):
    yield from t.wait_event("ch21_demo_note")
    note = (t.run.data.get("ch21_demo_note") or "").replace("\n", " ")
    expect("continue to play the game" in note and "until an update is released" in note, f"the note {note!r}")
    yield from t.wait_event("ch21_after_demo")
    sc, where = t.run.data["ch21_after_demo"]
    expect(sc == (29, 0), f"scenario {sc}")
    return f"the demo's note at {sc}, then the free roam on {where}"
