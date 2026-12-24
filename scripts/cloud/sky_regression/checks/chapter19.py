"""Chapter 19 (EoS's M24 scripts: documentation/Features/SkyChapter19.md):
`ch19` plays the guild farewell and the crossing to the Hidden Land's shore."""

from harness import check, expect


@check("ch19", "The guild's farewell and the crossing: ashore on the Hidden Land (m24a0301)")
def ch19_shore(t):
    yield from t.wait_event("ch19_shore")
    sc, where = t.run.data["ch19_shore"]
    expect(where == "MAP_SKY_HIDDEN_LAND", f"map {where}")
    return f"ashore on the Hidden Land at {sc}"


@check("ch19tower", "The Hidden Highland cleared: the ascent (m24a0801..0804) into EoS 40")
def ch19_ascent(t):
    yield from t.wait_event("ch19_summit")
    sc, loc = t.run.data["ch19_summit"]
    expect(loc[0] == 23, f"dungeon {loc}")   # EoS 40 on Red's Western Cave
    return f"up the tower into EoS 40 at {sc}"


@check("ch19faint", "Beaten back out of the Hidden Highland: m24a0701 to the tower entrance's free roam")
def ch19_beaten(t):
    yield from t.wait_event("ch19_beaten")
    sc, where = t.run.data["ch19_beaten"]
    expect(where == "MAP_SKY_TEMPORAL_TOWER", f"map {where}")
    return f"back at the tower entrance at {sc}"
