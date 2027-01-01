"""Job rewards (EoS's SCRIPT/G01P03A/request.ssb; documentation/Features/SkyJobRewards.md):
the `jobreward` ROM boots as if back from a job run in Drenched
Bluff (DEBUG_BOOT_EVENT=SKY_JOB_REWARD_DEBUG_EVENT: DUNGEON_ENTER 81, two jobs
done, SkyJobs_DebugDone: an outlaw, Shellos, for Starly; a rescue of Chingling for
Bidoof, Poké and an Oran Berry) at (4, 7), and plays the day's end: the
rewards at the guild's B1F, then dinner."""

import re
import struct

from harness import check, expect, fail
from probes import count_color

MONEY_OFF = 0x36C         # TeamInventory.teamMoney (include/structs/str_items.h)
JOB_SLOTS_OFF = 0xF0      # unkStruct_203B490.jobSlots (include/code_80958E8.h)
MAIL_SIZE = 0x14          # WonderMail
# unkDungeon644: dungeonLocation at 0x644, missionKind 0x34 into it
# (include/structs/str_dungeon.h).
DUNGEON_644_OFF = 0x644
MISSION_KIND_OFF = DUNGEON_644_OFF + 0x34
MISSION_ACCEPTEDJOB_RELATED = 2
MAIL_TYPE_TAKEN_JOB = 6
MISSION_RESCUE_CLIENT = 0
MONSTER_STARLY, MONSTER_SHELLOS = 433, 459   # include/constants/sky_gen4.h

# (what, text it must contain), in order: EoS MESSAGE/text_e.str 619, 649,
# 622, 672, then 610, 647, 622 and the item
LINES = [
    ("Magnezone: the arrest", "in for arrest! ZZZT!"),
    ("Magnezone: the bounty", "the bounty"),
    ("the team's share of the bounty", "the team~27s share of"),
    ("Explorer Rank Points", "Explorer Rank Points"),
    ("Bidoof: the thanks for Chingling", "Thank you for rescuing"),
    ("Bidoof: the reward of 1,000", "Here~27s your reward of"),
    ("the team's share of the reward", "the team~27s share of"),
    ("the Oran Berry", "Oran Berry"),
]


def plain(text):
    return re.sub(r"#C.|#R|#c\{..\}|#r|#\+", "", text)


@check("objectives", "Mission objectives in a dungeon lists an accepted job (its floor and target, the name in "
                     "yellow), not just \"Just go!\"")
def mission_objectives_job(t):
    f = yield from t.wait_event("dungeon_control")
    gd = f.u32(t.syms["gDungeon"])
    dungeon = f.u8(gd + DUNGEON_644_OFF)
    # A job taken from EoS's Job Bulletin Board, and the job run that entering
    # its dungeon makes (DUNGEON_MISSION_ACCEPTEDJOB_RELATED, as in Red).
    mail = bytearray(MAIL_SIZE)
    mail[0] = MAIL_TYPE_TAKEN_JOB
    mail[1] = MISSION_RESCUE_CLIENT
    mail[4] = dungeon                         # dungeonSeed.location.id
    mail[5] = 3                               # dungeonSeed.location.floor
    struct.pack_into("<h", mail, 0xC, MONSTER_STARLY)    # clientSpecies
    struct.pack_into("<h", mail, 0xE, MONSTER_SHELLOS)   # targetSpecies
    jobs = f.u32(t.syms["gUnknown_203B490"]) + JOB_SLOTS_OFF
    t.run.emu.write(jobs, bytes(mail))
    t.run.emu.write(gd + MISSION_KIND_OFF, bytes([MISSION_ACCEPTEDJOB_RELATED]))

    f = yield from t.wait_event("objectives_shown")
    t.snap(f, "objectives")
    t.run.emu.write(gd + MISSION_KIND_OFF, b"\x00")   # the story dungeon again

    # The window at (2,2): its job line at y 32-45, where the format is
    # "  3F  Rescue {COLOR YELLOW}Shellos{RESET}"; "Just go!" is white only.
    row = f.region(24, 32, 170, 46)
    yellow = count_color(row, (255, 255, 0))
    white = count_color(row, (255, 255, 255))
    expect(yellow > 20, f"the job line has {yellow} yellow pixels ({white} white): the accepted job's name is "
                        "missing (\"Just go!\")")
    expect(white > 20, f"the job line has {white} white pixels: no floor or mission text")
    return f"the job line: {white} white pixels (3F, Rescue), {yellow} yellow (Shellos)"


@check("jobreward", "Back from a job run with two jobs done: EoS's rewards at the guild's B1F in order (Officer "
                    "Magnezone's arrest and bounty, Bidoof's thanks and reward), the team's share (a tenth) of the "
                    "Poké, the jobs off the Job List, then the day goes on to dinner")
def job_rewards(t):
    f = yield from t.wait(lambda f: t.game.map_name(f) == "MAP_SKY_GUILD_B1F_CH3", "the guild's B1F")
    inv = f.u32(t.syms["gTeamInventoryRef"])
    money0 = f.s32(inv + MONEY_OFF)
    seen, shares, last = [], [], None
    while True:
        f = yield
        if f is None:
            fail(f"the run ended after {seen}")
        text = f.text
        if text and text != last:
            last = text
            p = plain(text)
            if len(seen) < len(LINES) and LINES[len(seen)][1] in text:
                seen.append(LINES[len(seen)][0])
                m = re.search(r"share of (\d+)", p)
                if m:
                    shares.append(int(m.group(1)))
        if t.game.map_name(f) == "MAP_SKY_GUILD_MESS_HALL":
            break
    expect(len(seen) == len(LINES), f"saw {seen}, missing {[w for w, _ in LINES[len(seen):]]}")
    expect(shares == [300, 200], f"the team's shares {shares}, expected [300, 200] (a tenth of 3,000 and 2,000 Poké: "
           "EoS ranks Drenched Bluff B3F-B4F D)")
    money = f.s32(inv + MONEY_OFF)
    expect(money - money0 == 500, f"the team's money went from {money0} to {money}, expected +500")
    jobs = f.u32(t.syms["gUnknown_203B490"]) + JOB_SLOTS_OFF
    left = [f.u8(jobs + i * MAIL_SIZE) for i in range(2)]
    expect(left == [0, 0], f"the job slots' mail types after the rewards {left}, expected both empty")
    return f"{len(seen)} lines in order, shares {shares}, money +{money - money0}, the jobs gone, dinner at {f.n}"


@check("boards", "a job accepted on a board can be taken from the Job List")
def job_take(t):
    f = yield from t.wait_event("job_taken")
    t.snap(f, "job_taken")
    jobs = f.u32(t.syms["gUnknown_203B490"]) + JOB_SLOTS_OFF
    types = [f.u8(jobs + i * MAIL_SIZE) for i in range(8)]
    expect(MAIL_TYPE_TAKEN_JOB in types, f"the job slots' mail types {types}: no job is taken "
           f"(expected one of type {MAIL_TYPE_TAKEN_JOB}; \"Take Job\" greyed out?)")
    return f"job slots' mail types {types}"


@check("jobrun", "a taken job makes the dungeon a job run with its objective")
def job_run(t):
    f = yield from t.wait_event("job_floor")
    t.snap(f, "job_floor")
    kind, target, _ = t.run.data["job_floor"]
    expect(kind == MISSION_ACCEPTEDJOB_RELATED, f"the run's mission kind {kind}, expected a job run "
           f"({MISSION_ACCEPTEDJOB_RELATED}): the taken job is not in the dungeon")
    expect(target == MONSTER_SHELLOS, f"the floor's job target {target}: expected Shellos ({MONSTER_SHELLOS})")
    return "a job run; the floor's target is the job's"
