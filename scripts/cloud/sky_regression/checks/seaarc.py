"""The Miracle Sea arc (EoS's S03: documentation/Features/SkyManaphyArc.md)."""

from harness import check, expect


@check("seaarc", "Sunflora's tale leads into the Surrounded Sea and the Egg")
def sea_arc(t):
    yield from t.wait_event("sea_done")
    ok, entered, where = t.run.data["sea_done"]
    expect(ok and len(entered) == 1, f"stopped at {where}; dungeons {entered}")
    return f"Surrounded Sea crossed, {where}"


@check("seamiracle", "Manaphy's illness to the farewell: two seas, the rest stop, Gyarados")
def sea_miracle(t):
    yield from t.wait_event("sea_end")
    ok, entered, where = t.run.data["sea_end"]
    expect([p for p, _ in entered] == ["miracle", "deep", "seabed"], f"entered {entered}; stopped at {where}")
    expect(ok, f"stopped at {where}; {entered}")
    fight = t.run.data.get("sea_fight")
    expect(fight is not None and fight[0] >= 1, f"no foe on the seabed: {fight}")
    return f"Gyarados beaten, {where}"


def _morning(scn):
    def morning(t):
        yield from t.wait_event("sea_morning")
        ok, start, now, where = t.run.data["sea_morning"]
        expect(ok and now > start, f"from {start}: {now} at {where}")
        return f"{start} -> {now}"

    morning.__name__ = f"sea_morning_{scn[1]}"
    check(f"seamorn{scn[0]}_{scn[1]}", f"The morning at {scn} plays through to the crew room")(morning)


for _n in range(42, 48):
    _morning((29, _n))



def _day_end(n):
    def day(t):
        yield from t.wait_event("sea_day")
        ok, now, where = t.run.data["sea_day"]
        expect(ok, f"at {now} on {where}")
        return f"(29, {n}) -> {now}"

    day.__name__ = f"sea_day_end_{n}"
    check(f"seaday{n}", f"A day's end at (29, {n}) takes the story one step on")(day)


for _n in (31, 52):
    _day_end(_n)
