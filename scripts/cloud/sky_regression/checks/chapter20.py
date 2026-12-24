"""Chapter 20 (EoS's M25 scripts: documentation/Features/SkyChapter20.md):
`ch20` plays the summit confrontation, the card and the climb to the
Rainbow Stoneship; `ch20tower`/`ch20faint` come back out of EoS 41."""

from harness import check, expect


@check("ch20", "The summit, the card and the climb: free roam on the Rainbow Stoneship (m25a0501)")
def ch20_stoneship(t):
    yield from t.wait_event("ch20_stoneship")
    sc, where = t.run.data["ch20_stoneship"]
    expect(where == "MAP_SKY_RAINBOW_STONESHIP", f"map {where}")
    return f"on the Rainbow Stoneship at {sc}"


@check("ch20tower", "Tower cleared: the arrival on the approach (m25a0801), free roam")
def ch20_arrival(t):
    yield from t.wait_event("ch20_arrival")
    sc, where = t.run.data["ch20_arrival"]
    expect(where == "MAP_SKY_TEMPORAL_APPROACH", f"map {where}")
    expect(sc == (26, 4), f"scenario {sc}")
    return f"at the tower approach at {sc}"


@check("ch20faint", "Beaten back out of the Temporal Tower: m25a0701 to the Stoneship's free roam")
def ch20_beaten(t):
    yield from t.wait_event("ch20_beaten")
    sc, where = t.run.data["ch20_beaten"]
    expect(where == "MAP_SKY_RAINBOW_STONESHIP", f"map {where}")
    return f"back on the Rainbow Stoneship at {sc}"
