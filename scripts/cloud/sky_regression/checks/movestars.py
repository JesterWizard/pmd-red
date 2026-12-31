"""Gen 4 moves' info screens (GetMoveCategory, src/moves.c)."""

from harness import check, expect


@check("movestars", "Gen 4 attacks show EoS's category and power stars on their info screen")
def gen4_move_stars(t):
    f = yield from t.wait_event("movestars_done")
    close_combat, dark_pulse, aqua_ring = t.run.data["stars"]
    t.snap(f, "gen4_move_stars")
    expect(close_combat > dark_pulse > 0 and aqua_ring == 0,
           f"white pixels on the Power line: Close Combat {close_combat}, Dark Pulse {dark_pulse}, "
           f"Aqua Ring {aqua_ring} (expected more, some, none)")
    return f"stars drawn: Close Combat {close_combat} px, Dark Pulse {dark_pulse} px, Aqua Ring none"
