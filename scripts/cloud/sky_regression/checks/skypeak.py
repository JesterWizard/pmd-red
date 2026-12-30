"""Sky Peak (EoS's S31 scripts: documentation/Features/SkyPeak.md)."""

from harness import check, expect


@check("skypeak", "Sky Peak plays from the café up every clearing to the cleansed summit")
def peak_scenes(t):
    yield from t.wait_event("peak_done")
    done, maps, where = t.run.data["peak_done"]
    need = {"MAP_SKY_SHAYMIN_VILLAGE", "MAP_SKY_PEAK_STATION_1", "MAP_SKY_PEAK_STATION_8",
            "MAP_SKY_PEAK_SUMMIT_SLUDGE", "MAP_SKY_SHAYMIN_PEAK_SKY", "MAP_SKY_WORLD_MAP_PEAK"}
    expect(done, f"stuck or reset on {where}; saw {maps}")
    expect(need <= set(maps), f"not shown: {sorted(need - set(maps))}")
    expect(where == ((29, 31), "MAP_SKY_PEAK_STATION_5"), f"ended at {where}, not the 5th Station at (29, 31)")
    return f"{len(maps)} maps, ended on {where[1]} at {where[0]}"


@check("peakroam", "Sky Peak's prompts: No stays in the free roam, Yes goes on; a talk and the rock")
def peak_roam_prompts(t):
    yield from t.wait_event("peak_roam_done")
    at_start, after_no, talked, where = t.run.data["peak_roam_done"]
    expect(at_start == ((29, 11), "MAP_SKY_SHAYMIN_VILLAGE"), f"booted at {at_start}")
    expect(after_no == ((29, 11), "MAP_SKY_SHAYMIN_VILLAGE"), f"answering No left the village: {after_no}")
    expect(talked, "Happiny's talk ('dropped my item') never showed")
    expect(where[1] == "MAP_SKY_PEAK_STATION_1", f"ended on {where}")
    return f"No kept {after_no}, Yes reached {where}, Happiny talked"


@check("peakgondola", "Drifblim's gondola rides from the 2nd Station Clearing to the village")
def peak_gondola_ride(t):
    yield from t.wait_event("peak_gondola_done")
    sc, where = t.run.data["peak_gondola_done"]
    expect(where == "MAP_SKY_SHAYMIN_VILLAGE", f"the ride ended on {where} at {sc}")
    return f"rode to {where} at {sc}"


@check("skypeak", "Sky Peak's two fights: Carnivine won with Team Frontier, the summit lost then won")
def peak_fights(t):
    yield from t.wait_event("peak_fights")
    fights = t.run.data["peak_fights"]
    expect([f[0] for f in fights] == [56, 43, 43], f"fights were {fights}")
    expect(all(f[1] >= 3 for f in fights), f"no guest on the team: {fights}")
    carnivine, lost, won = fights
    expect(carnivine[2] == 5, f"Carnivine fight: {carnivine[2]} foes, not EoS's five")
    expect(won[2] >= 2, f"summit fight: {won[2]} foes")
    # (a fight lost goes elsewhere: peak_scenes' end shows both were won)
    return f"teams of {[f[1] for f in fights]}; foes {carnivine[2]} and {won[2]}"


@check("skypeak", "Sky Peak's climbs (EoS 111..120): each way on is a dungeon up to its last stairs")
def peak_climbs(t):
    yield from t.wait_event("peak_climbs")
    climbs = t.run.data["peak_climbs"]
    floors = (3, 3, 3, 3, 4, 4, 4, 4, 5, 5)
    want = [(k, floors[k]) for k in range(10)] + [(9, 5)]   # the summit climbed again after the loss
    expect([tuple(c) for c in climbs] == want, f"climbs (climb, floors walked) were {climbs}")
    return f"{len(climbs)} climbs, floors {[c[1] for c in climbs]}"


@check("skypeak", "Sky Peak: a climb lost goes back to where it set out")
def peak_climb_lost(t):
    yield from t.wait_event("peak_climb_lost")
    back, where, sc = t.run.data["peak_climb_lost"]
    expect(back and where == "MAP_SKY_SHAYMIN_VILLAGE" and sc == (29, 11), f"ended on {where} at {sc}")
    return f"back in the village at {sc}"


@check("skypeak", "Sky Peak's epilogue: the campfire at the 8th Station Clearing, the view from the summit")
def peak_epilogue(t):
    yield from t.wait_event("peak_epilogue")
    got = t.run.data["peak_epilogue"]
    expect([g[4] for g in got] == [g[0] for g in got] and len(got) == 5, f"stopped at {got}")
    expect(all(g[1] == (29, 31) for g in got), f"the story went back: {got}")
    expect([g[2] for g in got] == [False, False, True, False, False], f"the campfire: {got}")
    expect(got[2][3] == got[1][3] + 1, f"no Sky Gift from the Ampharos: {got}")
    return "campfire once at the 8th, then home from the summit at (29, 31)"
