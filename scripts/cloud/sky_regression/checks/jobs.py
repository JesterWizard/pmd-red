"""Job rewards (EoS's SCRIPT/G01P03A/request.ssb; documentation/Features/SkyDemake.md,
"Job rewards"): the `jobreward` ROM boots as if back from a job run in Drenched
Bluff (DEBUG_BOOT_EVENT=SKY_JOB_REWARD_DEBUG_EVENT: DUNGEON_ENTER 81, two jobs
done, SkyJobs_DebugDone: an outlaw, Shellos, for Starly; a rescue of Chingling for
Bidoof, Poké and an Oran Berry) at (4, 7), and plays the day's end: the
rewards at the guild's B1F, then dinner."""

import re

from harness import check, expect, fail

MONEY_OFF = 0x2D0         # TeamInventory.teamMoney (include/structs/str_items.h)
JOB_SLOTS_OFF = 0xF0      # unkStruct_203B490.jobSlots (include/code_80958E8.h)
MAIL_SIZE = 0x14          # WonderMail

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
    expect(shares == [200, 100], f"the team's shares {shares}, expected [200, 100] (a tenth of 2,000 and 1,000 Poké)")
    money = f.s32(inv + MONEY_OFF)
    expect(money - money0 == 300, f"the team's money went from {money0} to {money}, expected +300")
    jobs = f.u32(t.syms["gUnknown_203B490"]) + JOB_SLOTS_OFF
    left = [f.u8(jobs + i * MAIL_SIZE) for i in range(2)]
    expect(left == [0, 0], f"the job slots' mail types after the rewards {left}, expected both empty")
    return f"{len(seen)} lines in order, shares {shares}, money +{money - money0}, the jobs gone, dinner at {f.n}"
