"""Chapter 18's Brine Cave expedition (EoS's M23 scripts:
documentation/Features/SkyChapter18.md): `ch18cave` plays it through its three
dungeon parts to the demo's end; `ch18faint` being beaten back out."""

from harness import check, expect

# Red's dungeon ids the three parts are on (src/sky_story.c)
BRINE_CAVE, LOWER_BRINE, PIT = 41, 44, 40


@check("ch18cave", "Into Brine Cave; cleared: the stop's free roam (\"No\", then \"Yes\") into Lower Brine Cave")
def ch18_stop(t):
    yield from t.wait_event("ch18_cave")
    sc, loc = t.run.data["ch18_cave"]
    expect(loc[0] == BRINE_CAVE, f"dungeon {loc}")
    yield from t.wait_event("ch18_stop")
    sc2, where = t.run.data["ch18_stop"]
    expect(sc2 == (24, 2), f"scenario {sc2}")
    yield from t.wait_event("ch18_lower")
    sc3, loc3 = t.run.data["ch18_lower"]
    expect(loc3[0] == LOWER_BRINE, f"dungeon {loc3}")
    return f"Brine Cave at {sc}, {where} at {sc2}, Lower Brine Cave at {sc3}"


@check("ch18cave", "Lower Brine Cave cleared: the carving, the pit's fight; won: Lapras and the demo end's save")
def ch18_end(t):
    yield from t.wait_event("ch18_pit")
    sc, loc = t.run.data["ch18_pit"]
    expect(loc[0] == PIT, f"dungeon {loc}")
    yield from t.wait_event("ch18_pit_art")
    expect(t.run.data["ch18_pit_art"], "the fight's background is not the Brine Cave Pit's (dungeon_bg7)")
    yield from t.wait_event("ch18_saved")
    sc2, where = t.run.data["ch18_saved"]
    expect(sc2 == (23, 4), f"scenario {sc2} at the save")
    return f"the fight at {sc}; saved at {sc2} on {where}"


@check("ch18cave", "Continue from the demo end's save shows the note, then the free roam")
def ch18_demo(t):
    yield from t.wait_event("ch18_after_demo")
    note = (t.run.data.get("ch18_demo_note") or "").replace("\n", " ")
    expect("continue to play the game" in note and "until an update is released" in note, f"the note {note!r}")
    sc, where = t.run.data["ch18_after_demo"]
    expect(sc == (23, 4), f"scenario {sc} in the free roam")
    return f"the demo's note, then the free roam on {where} at {sc}"


@check("ch18faint", "Beaten back: the way in's free roam, the rock's save and Continue, \"Not yet\", then back in")
def ch18_faint(t):
    yield from t.wait_event("ch18_rock_continued")
    expect(t.run.data["ch18_rock_saved"] == (24, 1), f"scenario {t.run.data['ch18_rock_saved']} at the rock")
    yield from t.wait_event("ch15_no")
    yield from t.wait_event("ch18_back")
    sc, loc = t.run.data["ch18_back"]
    expect(loc[0] == BRINE_CAVE, f"dungeon {loc}")
    return f"saved and continued at the rock; back into Brine Cave at {sc}"


@check("ch18lowerfaint", "Beaten back out of Lower Brine Cave: the stop's free roam, then back in")
def ch18_lower_faint(t):
    yield from t.wait_event("ch18_lower_beaten")
    sc, where = t.run.data["ch18_lower_beaten"]
    expect(sc == (24, 2), f"scenario {sc} at the stop")
    yield from t.wait_event("ch18_lower_back")
    sc2, loc = t.run.data["ch18_lower_back"]
    expect(loc[0] == LOWER_BRINE, f"dungeon {loc}")
    return f"{where} at {sc}; back into Lower Brine Cave at {sc2}"


@check("ch18pitloss", "Beaten in Brine Cave Pit: straight back into the fight")
def ch18_pit_loss(t):
    yield from t.wait_event("ch18_pit_back")
    sc, loc = t.run.data["ch18_pit_back"]
    expect(sc == (24, 3), f"scenario {sc}")
    expect(loc[0] == PIT, f"dungeon {loc}")
    return f"back in the pit at {sc}"
