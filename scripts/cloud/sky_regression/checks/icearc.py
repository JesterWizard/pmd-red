"""The ice arc (EoS's S02: documentation/Features/SkyIceArc.md)."""

from harness import check, expect


@check("icearc", "The ice arc plays from Mr. Mime's tale to Scizor's return at (29, 39)")
def ice_arc(t):
    yield from t.wait_event("ice_rest")
    name, scn = t.run.data["ice_rest"]
    expect(name == "MAP_SKY_CREVICE_REST", f"rest stop map {name}")
    yield from t.wait_event("ice_done")
    ok, entered, heard, fight, where = t.run.data["ice_done"]
    expect(entered == [47, 48, 60, 22], f"dungeons entered: {entered}")
    expect(ok, f"stopped at {where}; heard {heard}, fight {fight}")
    expect(set(heard) == {"Scizor", "Froslass", "Set out for Blizzard Island"}, f"heard {heard}")
    expect(fight is not None and fight[0] >= 1, f"no foe in the pit: {fight}")
    return f"four dungeons, Froslass beaten, {where}"
