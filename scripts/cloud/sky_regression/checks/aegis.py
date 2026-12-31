"""The Aegis Cave arc (EoS's S04: documentation/Features/SkyAegisCave.md)."""

from harness import check, expect


@check("aegis", "The three Unown Stone doors, the Regis, Regigigas and home")
def aegis_arc(t):
    yield from t.wait_event("aegis_done")
    got, where = t.run.data["aegis_done"]
    tail = f"{got}; stopped at {where}"
    expect(got.get("1_in") == (29, 57) and got.get("1_back") == (29, 58), f"Ice Aegis Cave: {tail}")
    expect("empty" in got and got["empty"] < 60, f"the door opened on an empty bag: {tail}")
    for stop in (1, 2, 3):
        expect(got.get(f"{stop}_open") == 0, f"door {stop} with its stones: {tail}")
        expect(got.get(f"{stop}_fight", (0, 0))[0] >= 1, f"no foe in chamber {stop}: {tail}")
    expect(got.get("2_in") == (29, 60) and got.get("3_back") is not None, f"the second and third stops: {tail}")
    expect(got.get("regigigas", (0, 0))[0] >= 1, f"no Regigigas: {tail}")
    expect(got.get("home") == (29, 67), f"home: {tail}")
    return f"three doors opened, Regigigas beaten, {where}"
