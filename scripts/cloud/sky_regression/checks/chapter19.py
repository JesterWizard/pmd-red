"""Chapter 19 (EoS's M24 scripts: documentation/Features/SkyChapter19.md):
`ch19` plays the guild farewell and the crossing to the Hidden Land's shore."""

from harness import check, expect


@check("ch19", "The guild's farewell and the crossing: ashore on the Hidden Land (m24a0301)")
def ch19_shore(t):
    yield from t.wait_event("ch19_shore")
    sc, where = t.run.data["ch19_shore"]
    expect(where == "MAP_SKY_HIDDEN_LAND", f"map {where}")
    return f"ashore on the Hidden Land at {sc}"
