"""The graduation exam (EoS's S01 scripts: documentation/Features/SkyGraduation.md)."""

from harness import check, expect


@check("graduation", "The guild, the town and the forest's way in: Mystifying Forest")
def grad_forest(t):
    yield from t.wait_event("grad_forest")
    sc, where = t.run.data["grad_forest"]
    expect(where[0] == 31, f"dungeon {where}")
    return f"Mystifying Forest at {sc}"


@check("graduation", "Forest cleared: the Grand Master's scenes, Luminous Spring")
def grad_spring(t):
    yield from t.wait_event("grad_spring")
    sc, where = t.run.data["grad_spring"]
    expect(where[0] == 46, f"dungeon {where}")
    return f"Luminous Spring at {sc}"


@check("graduation", "Beaten at Luminous Spring: back to the fight")
def grad_again(t):
    yield from t.wait_event("grad_again")
    sc, where = t.run.data["grad_again"]
    expect(where[0] == 46, f"dungeon {where}")
    return f"back at Luminous Spring at {sc}"


@check("graduation", "Luminous Spring won by attacking: the nine bosses fall, the dungeon is over")
def grad_fight(t):
    yield from t.wait_event("grad_fight")
    foes, fainted = t.run.data["grad_fight"]
    expect(foes == 9 and fainted == 9, f"{fainted} of {foes} foes fainted")
    return f"{fainted} of {foes} bosses fainted to the leader's attacks"


@check("graduation", "Won: the evolution and graduation, to the demo end")
def grad_done(t):
    yield from t.wait_event("grad_done")
    sc, where = t.run.data["grad_done"]
    expect(sc == (29, 5), f"scenario {sc}")
    return f"graduated at {sc} on {where}"


@check("gradfaint", "Beaten back out of Mystifying Forest: the scenes and the forest again")
def grad_forest_again(t):
    yield from t.wait_event("grad_forest_again")
    sc, where = t.run.data["grad_forest_again"]
    expect(where[0] == 31, f"dungeon {where}")
    return f"back in Mystifying Forest at {sc}"


@check("ch21", "A Continue after the ending starts the graduation exam")
def grad_continue(t):
    yield from t.wait_event("ch21_continued")
    return "Continue into the guild's graduation scene"
