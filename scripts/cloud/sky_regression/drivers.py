"""Input drivers: what each test ROM's run presses, frame by frame.

A driver is a generator: it yields the keys to hold for the next frame and is
sent the frame that was just emulated. It can post named events
(run.events[name] = frame number) so checks know when a step happened, e.g.
"main_menu" when the dungeon menu has been opened. Everything is driven by
frame counts and game state, so runs are deterministic.
"""

import os
import struct
import numpy as np

from emu import keymask
from game import PRINT_WAITING
from tileset import unpacked


# The boot presses the other tools use: skip the logos, START at the title,
# then A every 60 frames from 2100 (the press holds 6 frames).
BOOT = {600: "START", 900: "A", 1200: "A", 1500: "A", 1800: "A"}
MASH_FROM, MASH_EVERY, HOLD = 2100, 60, 6


# The crossroads: EoS P01P01A, or from (6, 4) P01P03A with Spinda's Café's
# stairs (gs181's g5 station selects MAP_SKY_CROSSROADS_OPEN; same station).
CROSSROADS = ("MAP_SKY_CROSSROADS", "MAP_SKY_CROSSROADS_OPEN")


def story_keys(n):
    for s in range(HOLD):
        m = n - s
        if m in BOOT:
            return keymask(BOOT[m])
        if m >= MASH_FROM and (m - MASH_FROM) % MASH_EVERY == 0:
            return keymask("A")
    return 0


class D:
    """Helpers for writing drivers with `yield from`."""

    def __init__(self, run):
        self.run = run
        self.game = None
        self.f = None
        self.n = 0  # frames emulated so far
        self.base = 0  # the frame of the last reset: the boot presses count from it

    def step(self, keys=0):
        f = yield keymask(keys)
        self.f, self.n = f, f.n
        self.game = self.run.game
        return f

    def hold(self, keys, frames):
        for _ in range(frames):
            yield from self.step(keys)

    def idle(self, frames):
        yield from self.hold(0, frames)

    def press(self, keys, hold=4, after=12):
        yield from self.hold(keys, hold)
        yield from self.idle(after)

    def mash_until(self, cond, limit=None):
        """The story presses (boot, then A every 60 frames) until cond(f)."""
        while True:
            f = yield from self.step(story_keys(self.n + 1 - self.base))
            if cond(f):
                return f

    def mash(self):
        while True:
            yield from self.step(story_keys(self.n + 1 - self.base))

    def reset_and_continue(self, name, cond=None):
        """Reset the console (the save data stays) and boot again with the
        boot presses: with a save, the top menu's first choice is Continue.
        Posts name when cond(f) (default: the game is back on a sky map;
        run.data: the map)."""
        game = self.run.game
        self.run.emu.reset()
        self.base = self.n
        self.post(f"{name}_reset")
        f = yield from self.mash_until(cond or (lambda f: (game.map_name(f) or "").startswith("MAP_SKY")))
        self.post(name, game.map_name(f) if game.map_id(f) is not None else None)
        return f

    def wait_control(self, frames=20, limit=3000, nudge=None):
        """Idle until the dungeon has waited for the leader's input for
        `frames` frames in a row (sArrowsFrames advancing). With `nudge`,
        press A after that many frames without control (a floor's hint box
        waits for a press)."""
        prev, streak, start, still = None, 0, self.n, 0
        while streak < frames:
            f = yield from self.step(0)
            v = self.game.input_waits(f)
            streak = streak + 1 if prev is not None and v != prev else 0
            still = 0 if streak else still + 1
            prev = v
            if nudge and still >= nudge:
                yield from self.press("A", 4, 8)
                still = 0
                f = self.f
            if self.n - start > limit:
                self.post("control_timeout")
                return f
        return self.f

    def post(self, name, value=None):
        self.run.events[name] = self.n
        if os.environ.get("SKY_REG_EVENTS"):   # debugging: the driver's steps as they happen
            print(f"    [{self.run.name if hasattr(self.run, 'name') else ''}] {self.n}: {name} {value!r}", flush=True)
        if value is not None:
            self.run.data[name] = value

    def load_state(self, name):
        """Resume from build/sky_tests/states/<rom>-<hash>/<name>.state when a
        previous run of this exact ROM made one. Returns True when loaded."""
        path = self.run.state_path(name)
        if not os.path.exists(path):
            return False
        self.n = self.run.emu.load_savestate(path)
        self.f = None
        return True

    def save_state(self, name):
        path = self.run.state_path(name)
        self.run.emu.save_state(path)


def story(run):
    """Mash through the story (the after-Pit scenes)."""
    d = D(run)
    yield from d.mash()


def after(run):
    """Chapter 1's last scenes (the story presses) to its save prompt (A:
    save), then reset and Continue from that save; the story presses on.
    Posts "ch1_saved", "ch1_continued_reset" and "ch1_continued"."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: game.print_state(f) in PRINT_WAITING and "adventure has been saved" in f.text)
    d.post("ch1_saved")
    yield from d.idle(30)
    yield from d.reset_and_continue("ch1_continued")
    yield from d.mash()


def divide(run):
    """Chapter 1 from the storm to Beach Cave B1F; then the dungeon menu."""
    d = D(run)
    yield from d.mash_until(lambda f: d.game.in_dungeon(f) and d.game.input_waits(f) > 0)
    yield from d.wait_control()
    d.post("dungeon_control")
    yield from d.press("B", 4, 36)
    d.post("main_menu")
    yield from d.press("B", 4, 30)
    yield from d.wait_control()
    d.post("menu_closed")
    yield from d.idle(40)
    yield from d.mash()


def objectives(run):
    """Beach Cave B1F, then the Others menu's Mission objectives with a job the
    check has taken (it writes the job and the job run's missionKind at
    "dungeon_control"). The second run of the same ROM loads the B1F savestate.
    Posts "dungeon_control", "main_menu", "others_menu", "objectives_shown" and
    "objectives_closed"."""
    d = D(run)
    if d.load_state("beach_b1f"):
        yield from d.step(0)           # so the event lands on a delivered frame
    else:
        yield from d.mash_until(lambda f: d.game.in_dungeon(f) and d.game.input_waits(f) > 0)
        yield from d.wait_control()
    d.post("dungeon_control")
    d.save_state("beach_b1f")
    yield from d.idle(60)              # the check takes the job

    yield from d.press("B", 4, 36)     # the main menu
    d.post("main_menu")
    for _ in range(3):                 # Moves, Items, Team, Others
        yield from d.press("DOWN", 4, 10)
    yield from d.press("A", 4, 30)     # the Others list
    d.post("others_menu")
    for _ in range(2):                 # Options, Message log, Mission objectives
        yield from d.press("DOWN", 4, 10)
    yield from d.press("A", 4, 40)     # the objectives window
    d.post("objectives_shown")
    yield from d.press("B", 4, 20)
    yield from d.press("B", 4, 20)
    yield from d.press("B", 4, 20)
    d.post("objectives_closed")
    yield from d.idle(40)
    yield from d.mash()


def pit(run):
    """Beach Cave Pit: the cutscene, then (in the fight) rotate mode."""
    d = D(run)
    boss = run.game.song_headers[63]  # MUS_SKY_BOSS_BATTLE
    yield from d.mash_until(lambda f: f.songs.get("bgm") == boss)
    d.post("boss_music")
    yield from d.wait_control()
    d.post("rotate_before")
    yield from d.press("R", 3, 40)  # a short R press: rotate mode, grid shown
    d.post("rotate_shown")
    yield from d.press("B", 4, 30)
    yield from d.mash()


WALK = {(0, -1): "UP", (0, 1): "DOWN", (-1, 0): "LEFT", (1, 0): "RIGHT"}
PERF_TILES = 60       # tiles per tour (walking, then dashing)
PERF_STEP_LIMIT = 300  # frames to wait for one tile (a fight on the way)


def _routes(m, start):
    """Breadth-first over the floor from `start`: {tile: previous tile}, and
    the farthest tile. Stairs, items, traps and other Pokémon block."""
    prev = {start: None}
    order = [start]
    for c in order:
        for d in WALK:
            n = (c[0] + d[0], c[1] + d[1])
            if n not in prev and m[n[1]][n[0]] in ".,PL":
                prev[n] = c
                order.append(n)
    return prev, order[-1]


def _tour(d, dash, tiles, out):
    """Walk towards the farthest reachable tile, one tile at a time, holding
    the direction (and B to dash). Appends a dict per tile to out["tiles"]
    and each frame's busy cycles to out["busy"]."""
    game = d.game
    target = None
    while len(out["tiles"]) < tiles:
        f = d.f
        m = game.dungeon_map(f)
        p = tuple(game.leader_pos(f))
        prev, far = _routes(m, p)
        if target is None or target not in prev or target == p:
            target = far
            if target == p:
                return
        c = target
        while prev[c] != p:
            c = prev[c]
        keys = WALK[(c[0] - p[0], c[1] - p[1])] + ("+B" if dash else "")
        near = sum(row[max(0, p[0] - 5):p[0] + 6].count("m") for row in m[max(0, p[1] - 4):p[1] + 5])
        corridor = "," in (m[p[1]][p[0]], m[c[1]][c[0]])
        loops0 = game.loops(f)
        n = freeze = longest = 0
        last = loops0
        while tuple(game.leader_pos(d.f)) == p and n < PERF_STEP_LIMIT:
            # a dash that stopped starts again when the direction is pressed anew
            f = yield from d.step("B" if dash and n % 16 == 15 else keys)
            n += 1
            out["busy"].append(f.busy)
            now = game.loops(f)
            freeze = freeze + 1 if now == last else 0
            longest = max(longest, freeze)
            last = now
        out["tiles"].append(dict(frames=n, dropped=n - (last - loops0), quiet=near == 0,
                                 corridor=corridor, freeze=longest, pos=p))


def perf(run):
    """Beach Cave B1F (the seeded floor): stand, walk PERF_TILES tiles, dash
    PERF_TILES tiles, with CPU load measured (run.profile). Posts
    "perf_done" with {"idle": [busy], "walk": tour, "dash": tour}
    (run.data["perf_done"]; a tour is _tour's out)."""
    d = D(run)
    yield from d.mash_until(lambda f: d.game.in_dungeon(f) and d.game.input_waits(f) > 0)
    yield from d.wait_control()
    run.profile = True
    yield from d.idle(1)
    d.post("perf_start")
    data = dict(idle=[], walk=dict(tiles=[], busy=[]), dash=dict(tiles=[], busy=[]))
    for _ in range(120):
        f = yield from d.step(0)
        data["idle"].append(f.busy)
    yield from _tour(d, False, PERF_TILES, data["walk"])
    yield from d.wait_control(8)
    yield from _tour(d, True, PERF_TILES, data["dash"])
    run.profile = False
    d.post("perf_done", data)
    yield from d.idle(2)


BLUFF_PASS = ".,PLoSm"  # tiles a path to the stairs may cross ('m': fight it)
BLUFF_STEP_LIMIT = 40    # frames holding a direction before the step counts as blocked
BLUFF_FLOOR_LIMIT = 9000  # frames for one floor before the driver gives up


def _path(m, start, goal="S"):
    """Breadth-first from `start` to the nearest tile in `goal`: the list of
    tiles after start, or None."""
    prev = {start: None}
    order = [start]
    for c in order:
        if m[c[1]][c[0]] in goal and c != start:
            path = []
            while c != start:
                path.append(c)
                c = prev[c]
            return path[::-1]
        for d in WALK:
            n = (c[0] + d[0], c[1] + d[1])
            if n not in prev and 0 <= n[1] < len(m) and 0 <= n[0] < len(m[0]) and m[n[1]][n[0]] in BLUFF_PASS:
                prev[n] = c
                order.append(n)
    return None


def bluff(run):
    """Drenched Bluff from its first floor to the end: on each floor walk to
    the stairs (a Pokémon in the way is faced and attacked; a waiting
    dialogue box gets A) and take them (A on the stairs menu). Posts
    "floor_<n>" when the leader first waits for input on floor n
    (run.data: the frame's (dungeon, floor)), "stairs_<n>" on reaching the
    stairs, "left_dungeon" when the dungeon is over, then the story presses."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: game.in_dungeon(f) and game.input_waits(f) > 0)
    floor_start = d.n
    floor = None
    while game.in_dungeon(d.f):
        f = d.f
        if "nickname" in (f.text or ""):
            # a Pokémon asked to join and the A presses took it: its name
            # keyboard, START (to END) and A keep the name it has
            yield from d.press("START", 4, 20)
            yield from d.press("A", 4, 40)
            continue
        if game.print_state(f) in PRINT_WAITING:
            yield from d.press("A", 4, 8)
            continue
        loc = game.dungeon_location(f)
        if loc[1] != floor:
            # a new floor: wait for control (the floor title, the log; A
            # for a hint box)
            yield from d.wait_control(10, nudge=90)
            if not game.in_dungeon(d.f):
                break
            floor, floor_start = game.dungeon_location(d.f)[1], d.n
            d._on_stairs = 0
            d.post(f"floor_{floor}", game.dungeon_location(d.f))
            continue
        if d.n - floor_start > BLUFF_FLOOR_LIMIT:
            d.post("bluff_stuck")
            break
        m = game.dungeon_map(f)
        p = tuple(game.leader_pos(f))
        path = _path(m, p)
        if path is None:
            # on the stairs (the map shows the leader over them): A on
            # the stairs menu's "Proceed"
            yield from d.press("A", 4, 30)
            continue
        c = path[0]
        keys = WALK[(c[0] - p[0], c[1] - p[1])]
        if len(path) == 1:
            d.post(f"stairs_{floor}")
        n = 0
        while tuple(game.leader_pos(d.f)) == p and n < BLUFF_STEP_LIMIT and game.in_dungeon(d.f):
            if game.print_state(d.f) in PRINT_WAITING:
                break
            yield from d.step(keys)
            n += 1
        if tuple(game.leader_pos(d.f)) == p and game.in_dungeon(d.f):
            # blocked: facing a Pokémon (or the stairs menu is up): A
            yield from d.press("A", 4, 30)
    d.post("left_dungeon")
    # chapter 3's start (the card, the morning, its save: Yes) to free roam
    # in the crew room, then Continue from that save
    yield from ch3_story(d, lambda f: False, free_frames=30, limit=20000)
    d.post("ch3_morning_free", game.map_name(d.f))
    yield from d.idle(30)
    yield from d.reset_and_continue("ch3_morning_continued", lambda f: game.ground_free(f))
    yield from d.idle(30)


def _face_foe(d):
    """Turn the leader to a wild Pokémon beside them, if any."""
    import struct
    game = d.run.game
    x, y = game.leader_pos(d.f)
    for m in game.pokemon(d.f):
        dx, dy = m["pos"][0] - x, m["pos"][1] - y
        if max(abs(dx), abs(dy)) == 1:
            way = {(0, 1): 0, (1, 1): 1, (1, 0): 2, (1, -1): 3, (0, -1): 4, (-1, -1): 5, (-1, 0): 6, (-1, 1): 7}[dx, dy]
            base = d.f.u32(d.run.syms["gDungeon"])
            info = d.f.u32(d.f.u32(base + game._dungeon_offsets(d.f)[0]) + 0x70)
            d.run.emu.write(info + 0x46, struct.pack("<B", way))
            return True
    return False


def _walk_run(d, prefix, limit=BLUFF_FLOOR_LIMIT, attack=False):
    """One dungeon run, as `bluff`: each floor to its stairs; on a floor with
    no stairs (a boss room) to the nearest wild Pokémon, which is attacked.
    Posts "<prefix>floor_<n>" when the leader first waits for input on floor
    n, "<prefix>stairs_<n>" on reaching the stairs, "<prefix>fight" when the
    leader first heads for a Pokémon on a floor without stairs. Returns when
    the dungeon is over."""
    game = d.run.game
    floor = None
    floor_start = d.n
    while game.in_dungeon(d.f):
        f = d.f
        if "nickname" in (f.text or ""):
            # a Pokémon asked to join and the A presses took it: its name
            # keyboard, START (to END) and A keep the name it has
            yield from d.press("START", 4, 20)
            yield from d.press("A", 4, 40)
            continue
        if game.print_state(f) in PRINT_WAITING:
            yield from d.press("A", 4, 8)
            continue
        loc = game.dungeon_location(f)
        if loc[1] != floor:
            yield from d.wait_control(10, nudge=90)
            if not game.in_dungeon(d.f):
                break
            floor, floor_start = game.dungeon_location(d.f)[1], d.n
            d._saw_stairs = False
            d._on_stairs = 0
            d.post(f"{prefix}floor_{floor}", game.dungeon_location(d.f))
            continue
        if d.n - floor_start > limit:
            d.post(f"{prefix}stuck", (game.dungeon_location(d.f), game.leader_pos(d.f), game.stairs_pos(d.f)))
            break
        if attack and _face_foe(d):   # (a monster house: clear it first)
            yield from d.press("A", 4, 30)
            continue
        m = game.dungeon_map(f)
        p = tuple(game.leader_pos(f))
        stairs = game.stairs_pos(f) if attack else None
        if stairs and stairs != p and max(abs(stairs[0] - p[0]), abs(stairs[1] - p[1])) > 1:
            # a shortcut: the stairs beside the leader (a floor's walk is
            # long, and a monster house longer)
            for dx, dy in ((0, 1), (0, -1), (1, 0), (-1, 0)):
                if m[p[1] + dy][p[0] + dx] in ".,":
                    game.move_stairs(f, d.run.emu, (p[0] + dx, p[1] + dy))
                    break
            yield from d.step(0)   # (none beside it free: wait for a turn)
            if any(m[p[1] + dy][p[0] + dx] in ".," for dx, dy in ((0, 1), (0, -1), (1, 0), (-1, 0))):
                continue
        if stairs and stairs != p:   # (a Pokémon on the stairs hides them)
            x, y = stairs
            m[y] = m[y][:x] + "S" + m[y][x + 1:]
        d._saw_stairs = getattr(d, "_saw_stairs", False) or any("S" in row for row in m)
        boss = not d._saw_stairs and not stairs
        path = None if stairs == p else _path(m, p, "m" if boss else "S")
        if boss and f"{prefix}fight" not in d.run.events:
            d.post(f"{prefix}fight")
        if path is None:
            # on the stairs: A on the stairs menu's "Proceed" (a boss floor:
            # nobody to reach, wait a turn). Every third time the menu did not
            # take it (its cursor on Info, a window over it): close what is up,
            # back to Proceed, A
            on_stairs = getattr(d, "_on_stairs", 0) + 1
            d._on_stairs = on_stairs
            if attack and on_stairs % 6 == 0:
                # the menu is closed for good: step off, and the path leads
                # back onto the stairs (which opens it again)
                for c, key in WALK.items():
                    n = (p[0] + c[0], p[1] + c[1])
                    if c[0] * c[1] == 0 and m[n[1]][n[0]] in ".,o":
                        yield from d.press(key, 12, 30)
                        break
            elif not boss and on_stairs % 3 == 0 and not attack:
                for k in ("B", "B", "A", "UP", "UP", "A"):
                    yield from d.press(k, 4, 20)
            else:
                yield from d.press("A", 4, 30)
            continue
        c = path[0]
        keys = WALK[(c[0] - p[0], c[1] - p[1])]
        if len(path) == 1 and not boss:
            d.post(f"{prefix}stairs_{floor}")
        n = 0
        while tuple(game.leader_pos(d.f)) == p and n < BLUFF_STEP_LIMIT and game.in_dungeon(d.f):
            if game.print_state(d.f) in PRINT_WAITING:
                break
            yield from d.step(keys)
            n += 1
        if tuple(game.leader_pos(d.f)) == p and game.in_dungeon(d.f):
            # blocked: facing a Pokémon (or the stairs menu is up): A, the
            # leader turned to a wild Pokémon beside them
            _face_foe(d)
            yield from d.press("A", 4, 30)


def bristle(run):
    """Mt. Bristle (chapter 3) 1F-9F, then (the cleared event enters it)
    Mt. Bristle Peak: the cutscene, then walk to Drowzee and attack until
    the dungeon ends; then EVENT_M03_10_13 (the story presses) to the next
    morning (4, 7) and its save (chapter 4's days: SkyChapter4.md), free
    roam, reset and Continue. Events as `_walk_run` ("floor_<n>",
    "stairs_<n>"; "peak_floor_1", "peak_fight"), "left_bristle",
    "peak_start" (the peak run's first frame), "left_peak", "next_morning_free",
    "next_morning_continued"."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: game.in_dungeon(f) and game.input_waits(f) > 0)
    yield from _walk_run(d, "")
    d.post("left_bristle")
    yield from _peak(d)
    yield from ch3_story(d, lambda f: game.scenario(f) == (4, 7) and game.ground_free(f), limit=30000)
    d.post("next_morning_free")
    yield from d.idle(60)
    yield from d.reset_and_continue("next_morning_continued", lambda f: game.ground_free(f))
    yield from d.idle(60)


def waterfall(run):
    """Waterfall Cave (chapter 5) B1F to B8F's stairs (events as `_walk_run`),
    "left_waterfall" when the dungeon is over; then the story presses."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: game.in_dungeon(f) and game.input_waits(f) > 0)
    yield from _walk_run(d, "")
    d.post("left_waterfall")
    yield from d.idle(600)


def boards_steps(d, run):
    """A job taken from each of the guild's two boards; ends on the
    destinations' list, its cursor on Waterfall Cave."""
    game = run.game
    yield from d.mash_until(lambda f: game.map_name(f) == "MAP_SKY_GUILD_B1F_CH3" and f.n > 2700)
    yield from d.idle(120)
    d.post("board_open")
    for _ in range(2):
        for k in ("B", "A", "UP", "A", "A", "A", "A", "A", "DOWN", "A", "UP", "A", "A", "A", "B", "B", "B"):
            yield from d.press(k, 4, 40)


def boards(run):
    """The guild's boards (DEBUG_BOOT_EVENT=SKY_BOARDS_DEBUG_EVENT): on the Job
    Bulletin Board, A on the first job, A (Accept), A through the messages;
    then B out; the Outlaw Notice Board the same. Posts "board_open" when the
    first list is up, "boards_done" at the end; then Cancel to free roam and
    "Take Job" in the Job List ("job_taken")."""
    d = D(run)
    yield from boards_steps(d, run)
    d.post("boards_done")
    yield from d.idle(60)
    # Cancel on the destinations, through the Assembly's scene, then the ground
    # menu's Job List: the first job's "Take Job"
    yield from d.press("DOWN", 4, 40)
    yield from d.press("A", 4, 40)
    yield from ch3_settle(d)
    yield from d.idle(60)
    for k in ("START", "B", "B", "START", "DOWN", "A", "A", "DOWN", "A"):
        yield from d.press(k, 4, 60)
    d.post("job_taken")
    yield from d.idle(30)


def jobrun(run):
    """The boards' test event with a taken rescue job for Beach Cave written
    into the first job slot, then Beach Cave from the destinations: posts
    "job_floor" with (missionKind, the floor's rescue target, its flag)."""
    import struct
    d = D(run)
    game = run.game
    gen = boards_steps(d, run)
    yield from gen
    mail = bytearray(0x14)
    mail[0] = 6                                   # MAIL_TYPE_TAKEN_JOB
    mail[1] = 1                                   # rescue a client
    mail[4] = 0                                   # dungeonSeed.location.id: Tiny Woods (Beach Cave)
    mail[5] = 1                                   # .floor
    struct.pack_into("<h", mail, 0xC, 433)        # clientSpecies: Starly
    struct.pack_into("<h", mail, 0xE, 459)        # targetSpecies: Shellos
    run.emu.write(d.f.u32(run.syms["gUnknown_203B490"]) + 0xF0, bytes(mail))
    for k in ("UP", "UP", "UP", "A"):
        yield from d.press(k, 4, 40)
    for _ in range(600):
        yield from d.step("A" if _ % 60 < 3 and not game.in_dungeon(d.f) else 0)
        if game.in_dungeon(d.f):
            break
    yield from d.idle(400)   # the floor's objectives window, left up
    gd = d.f.u32(run.syms["gDungeon"])
    d.post("job_floor", (d.f.u8(gd + 0x644 + 0x34), d.f.u16(gd + 0x644 + 0x44), d.f.u8(gd + 9)))
    yield from d.idle(30)


def dojo(run):
    """Marowak Dojo (DEBUG_BOOT_EVENT=SKY_DOJO_DEBUG_EVENT): mash through
    m00p0501 to the hall's free roam. Posts "dojo_free" with the map name.
    Then the mazes' doorway: the list's first maze (Normal Maze), Yes;
    "dojo_maze" on B1F; the leader's HP poked to 1 and A pressed until he
    faints; "dojo_back" with Marowak's lines (m00p0901) on the way back to
    the hall's free roam."""
    import struct
    d = D(run)
    game = run.game
    f = yield from d.mash_until(lambda f: game.ground_free(f) and game.map_name(f) == "MAP_SKY_MAROWAK_DOJO"
                                and f.n > 1500)
    run.data["dojo_free"] = game.map_name(f)
    d.post("dojo_free")
    yield from d.idle(30)
    yield from ch3_goto(d, 37, None)
    for _ in range(300):   # up into enter02 (35, 15): the maze list
        yield from d.step("UP")
        if d.f.text:
            break
    for _ in range(12):    # the first maze, the caution's Yes
        yield from d.press("A", 4, 40)
        if game.in_dungeon(d.f):
            break
    for _ in range(2000):
        yield from d.step()
        if game.in_dungeon(d.f):
            break
    yield from d.idle(400)
    d.post("dojo_maze", game.dungeon_location(d.f))
    base = d.f.u32(run.syms["gDungeon"])
    info = d.f.u32(d.f.u32(base + game._dungeon_offsets(d.f)[0]) + 0x70)
    run.emu.write(info + 0xE, struct.pack("<h", 1))   # EntityInfo.HP
    for k in range(6000):
        yield from d.step("A" if k % 8 == 0 else 0)
        if not game.in_dungeon(d.f) and game.map_name(d.f) == "MAP_SKY_MAROWAK_DOJO":
            break
    lines = []
    for k in range(80):
        yield from d.idle(20)
        if d.f.text and d.f.text not in lines:
            lines.append(d.f.text)
        if game.ground_free(d.f) and k > 5:
            break
        yield from d.press("A", 4, 4)
    d.post("dojo_back", lines)
    yield from d.idle(30)


def ch5(run):
    """Chapter 5 from its start (DEBUG_BOOT_EVENT=SKY_CH5_START, scenario (6, 0)):
    the card, the morning and its save; reset and Continue (the crew room); out
    of the crew room: EVENT_M05_01_02 (the address, the vision, the world map,
    "Understood?") to free roam on B2F at (6, 2). Posts "ch5_first_map",
    "ch5_morning_free", "ch5_morning_continued", "ch5_briefing_start",
    "ch5_briefing_free"."""
    d = D(run)
    game = run.game
    not_free = lambda f: not game.ground_free(f)  # noqa: E731
    yield from d.mash_until(lambda f: (game.map_name(f) or "").startswith("MAP_SKY"))
    d.post("ch5_first_map")
    yield from ch3_story(d, lambda f: False, free_frames=30)
    d.post("ch5_morning_free")
    yield from d.idle(30)
    yield from d.reset_and_continue("ch5_morning_continued", lambda f: game.ground_free(f))
    yield from d.idle(20)
    yield from ch3_walk(d, "LEFT", 400, not_free)
    d.post("ch5_briefing_start")
    yield from ch3_story(d, lambda f: game.scenario(f) == (6, 2) and game.ground_free(f),
                         free_frames=None, limit=30000)
    d.post("ch5_briefing_free", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(60)


def ch6(run):
    """Chapter 6 from its start (DEBUG_BOOT_EVENT=SKY_CH6_START, scenario (7, 0)):
    the card, the morning and its save; reset and Continue (the crew room); out
    of the crew room: EVENT_M06_01 (m06a0101) to free roam on B2F at (7, 1); up
    the B2F ladder: EVENT_M06_02 (m06a0201, the Beach Cave pit, Team Skull) to
    free roam on B1F at (7, 2). Posts "ch6_first_map", "ch6_morning_free",
    "ch6_morning_continued", "ch6_address_start", "ch6_b2f_free",
    "ch6_b1f_start", "ch6_b1f_free"."""
    d = D(run)
    game = run.game
    not_free = lambda f: not game.ground_free(f)  # noqa: E731
    yield from d.mash_until(lambda f: (game.map_name(f) or "").startswith("MAP_SKY"))
    d.post("ch6_first_map")
    yield from ch3_story(d, lambda f: False, free_frames=30)
    d.post("ch6_morning_free", game.map_name(d.f))
    yield from d.idle(30)
    yield from d.reset_and_continue("ch6_morning_continued", lambda f: game.ground_free(f))
    yield from d.idle(20)
    yield from ch3_walk(d, "LEFT", 400, not_free)
    d.post("ch6_address_start")
    yield from ch3_story(d, lambda f: game.scenario(f) == (7, 1) and game.ground_free(f),
                         free_frames=None, limit=20000)
    d.post("ch6_b2f_free", (game.scenario(d.f), game.map_name(d.f)))
    yield from ch3_settle(d)
    # to the ladder up to B1F (as the peak run's way to the boards): the trigger
    # in front of it starts EVENT_M06_02
    yield from ch3_goto(d, 60, None)
    yield from ch3_goto(d, None, 31.5)
    yield from ch3_goto(d, 40.5, None)
    yield from ch3_walk(d, "UP", 600, not_free)
    d.post("ch6_b1f_start", game.map_name(d.f))
    yield from ch3_story(d, lambda f: game.scenario(f) == (7, 2) and game.ground_free(f),
                         free_frames=None, limit=30000)
    d.post("ch6_b1f_free", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(60)


def ch6sentry(run):
    """Chapter 6's last days (DEBUG_BOOT_EVENT=SKY_CH6_SENTRY_START, scenario
    (7, 2) after EVENT_M06_03): EVENT_M06_04 (the address, Loudred's sentry
    duty, the mini-game, its results), the day's end, the morning at (7, 5) in
    the crew room; out of it: EVENT_M06_05 (Team Skull joins, Wigglytuff) to
    free roam at (7, 6). Posts "ch6s_first_map", "ch6s_morning_free",
    "ch6_skull_start", "ch6_skull_free"."""
    d = D(run)
    game = run.game
    not_free = lambda f: not game.ground_free(f)  # noqa: E731
    yield from d.mash_until(lambda f: (game.map_name(f) or "").startswith("MAP_SKY"))
    d.post("ch6s_first_map")
    yield from ch3_story(d, lambda f: game.scenario(f) == (7, 5) and game.ground_free(f),
                         free_frames=None, limit=40000)
    d.post("ch6s_morning_free", (game.scenario(d.f), game.map_name(d.f)))
    yield from ch3_settle(d)
    yield from ch3_walk(d, "LEFT", 400, not_free)
    d.post("ch6_skull_start")
    yield from ch3_story(d, lambda f: game.scenario(f) == (7, 6) and game.ground_free(f),
                         free_frames=None, limit=30000)
    d.post("ch6_skull_free", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(60)


def ch6b(run):
    """Chapter 6b from its start (DEBUG_BOOT_EVENT=SKY_CH6B_START, scenario (8, 0)):
    EVENT_M07_01_02 (dinner with Team Skull, the night, the morning and its
    save); reset and Continue (the crew room); out of the crew room:
    EVENT_M07_03 (the address, Chatot's errand) to the guild's gate at (8, 1);
    down to the crossroads and east: "Apple Woods" (the list's cursor starts on it),
    EVENT_M07_04 into the dungeon at (8, 2). Posts "ch6b_first_map",
    "ch6b_morning_free", "ch6b_morning_continued", "ch6b_address_start",
    "ch6b_gate_free", "ch6b_cross", "ch6b_dungeon"."""
    d = D(run)
    game = run.game
    not_free = lambda f: not game.ground_free(f)  # noqa: E731
    yield from d.mash_until(lambda f: (game.map_name(f) or "").startswith("MAP_SKY"))
    d.post("ch6b_first_map")
    yield from ch3_story(d, lambda f: False, free_frames=30)
    d.post("ch6b_morning_free", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(30)
    yield from d.reset_and_continue("ch6b_morning_continued", lambda f: game.ground_free(f))
    yield from d.idle(20)
    yield from ch3_walk(d, "LEFT", 400, not_free)
    d.post("ch6b_address_start")
    yield from ch3_story(d, lambda f: game.scenario(f) == (8, 1) and game.ground_free(f),
                         free_frames=None, limit=20000)
    d.post("ch6b_gate_free", (game.scenario(d.f), game.map_name(d.f)))
    yield from ch3_settle(d)
    # the gate's way down to the crossroads (its exit at y 49), then the crossroads'
    # exploration exit to the east (x 51)
    yield from ch3_goto(d, 30, None)
    yield from ch3_through(d, None, 52)
    d.post("ch6b_cross", game.map_name(d.f))
    yield from ch3_goto(d, None, 24.5)
    yield from ch3_walk(d, "RIGHT", 400, not_free)
    yield from ch3_story(d, lambda f: game.in_dungeon(f), free_frames=None, limit=20000)
    yield from d.mash_until(lambda f: game.in_dungeon(f) and game.input_waits(f) > 0)
    d.post("ch6b_dungeon", (game.scenario(d.f), game.dungeon_location(d.f)))
    yield from d.idle(120)


def ch6b_cleared(run):
    """Apple Woods cleared (DEBUG_BOOT_EVENT=SKY_APPLE_WOODS_DEBUG_EVENT): 1F-12F
    (events as `_walk_run`), EVENT_M07_07_12 (the Perfect Apples, Team Skull's
    gas, the guild, Wigglytuff) to the morning at (8, 3) in the crew room; out
    of it: EVENT_M07_13 (the crew's apples) to free roam at (8, 4). Posts
    "ch6b_left_woods", "ch6b_saved", "ch6b_saved_continued" (m07a0701's save; Continue
    goes on with the return), "ch6b_cleared_morning", "ch6b_apples_start",
    "ch6b_apples_free"."""
    d = D(run)
    game = run.game
    not_free = lambda f: not game.ground_free(f)  # noqa: E731
    yield from d.mash_until(lambda f: game.in_dungeon(f) and game.input_waits(f) > 0)
    yield from _walk_run(d, "")
    d.post("ch6b_left_woods")
    # m07a0701's compulsory save: A saves; reset and Continue: the return to the guild
    yield from d.mash_until(lambda f: game.print_state(f) in PRINT_WAITING and "adventure has been saved" in f.text)
    d.post("ch6b_saved")
    yield from d.reset_and_continue("ch6b_saved_continued",
                                    lambda f: (game.map_name(f) or "").startswith("MAP_SKY_GUILD"))
    yield from ch3_story(d, lambda f: game.scenario(f) == (8, 3) and game.ground_free(f),
                         free_frames=None, limit=40000)
    d.post("ch6b_cleared_morning", (game.scenario(d.f), game.map_name(d.f)))
    yield from ch3_settle(d)
    yield from ch3_walk(d, "LEFT", 400, not_free)
    d.post("ch6b_apples_start")
    yield from ch3_story(d, lambda f: game.scenario(f) == (8, 4) and game.ground_free(f),
                         free_frames=None, limit=30000)
    d.post("ch6b_apples_free", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(60)


def cafe(run):
    """The free roam's new places (DEBUG_BOOT_EVENT=SKY_FREE_ROAM_DEBUG_EVENT, the
    crossroads at (8, 4)): down the stairs at (16, 28) into Spinda's Café, talk
    to Spinda (A facing up at his counter: the Juice Bar, B out to "Have a great day"), back up; then the crossroads' list
    (east exit): the Hot Spring. Posts "cross_free", "cafe_free", "cafe_spinda" (his first box), "cafe_talk",
    "cafe_back", "spring_free" (each with the map), "cafe_juice" (the Juice Bar's text)."""
    d = D(run)
    game = run.game
    not_free = lambda f: not game.ground_free(f)  # noqa: E731
    yield from d.mash_until(lambda f: game.map_name(f) in CROSSROADS and game.ground_free(f))
    yield from ch3_settle(d)
    d.post("cross_free", game.map_name(d.f))
    yield from ch3_goto(d, None, 24.5)                   # down the road, past the signpost
    yield from ch3_goto(d, 12.5, None)
    yield from ch3_goto(d, None, 28.5)
    yield from ch3_through(d, 18, None)                  # east to the boulder's door (16, 28)
    yield from ch3_settle(d)
    d.post("cafe_free", (game.map_name(d.f), game.hero_tile(d.f)))
    yield from ch3_goto(d, None, 23.5)                   # below Spinda's counter
    yield from ch3_goto(d, 32, None)
    yield from d.hold("UP", 30)
    yield from d.press("UP+A", 4, 60)
    said = ""
    for _ in range(30):
        said = game.textbox_text(d.f)
        if said.strip():
            break
        yield from d.idle(10)
    d.post("cafe_spinda", said)
    f = yield from d.mash_until(lambda f: "Juice Bar" in (f.text or "") or d.n > 20000)
    d.post("cafe_juice", f.text)
    for _ in range(12):                                  # B out of the Juice Bar, to "Have a great day"
        if "Have a great day" in (d.f.text or ""):
            break
        yield from d.press("B", 4, 30)
    # no stray B in free roam: a B tap there opens the ground menu
    yield from ch3_story(d, lambda f: game.ground_free(f) and not f.text, limit=3000)
    d.post("cafe_talk", game.map_name(d.f))
    yield from ch3_goto(d, 29, None)                     # round the partner (beside the hero)
    yield from ch3_goto(d, None, 24.5)
    yield from ch3_goto(d, 43, None)
    yield from ch3_through(d, None, 46)
    yield from ch3_settle(d)
    d.post("cafe_back", game.map_name(d.f))
    yield from ch3_goto(d, None, 24.5)
    yield from ch3_walk(d, "RIGHT", 400, not_free)
    # the list (oldest first): Beach Cave, Drenched Bluff, Mt. Bristle, Waterfall Cave, Hot Spring, ...
    yield from d.idle(30)
    for k in ("DOWN", "DOWN", "DOWN", "DOWN", "A"):
        yield from d.press(k, 4, 30)
    yield from d.mash_until(lambda f: game.map_name(f) == "MAP_SKY_HOT_SPRING_CH3" and game.ground_free(f))
    yield from ch3_settle(d)
    d.post("spring_free", game.map_name(d.f))
    yield from d.idle(60)


def ch7(run):
    """Chapter 7 from its start (DEBUG_BOOT_EVENT=SKY_CH7_START, scenario (9, 0)):
    EVENT_M08_01_02 (the announcement, the night, Grovyle, the morning and its
    save); reset and Continue (the crew room); out of the crew room:
    EVENT_M08_03 to B2F at (9, 1); Chatot (A from below him): "Yes", "I know!":
    EVENT_M08_05_06 to m08a0503's save; reset and Continue: the card, the way
    to Craggy Coast, m08a0603's "Craggy Coast" into the dungeon at (9, 2).
    Posts "ch7_first_map", "ch7_morning_free", "ch7_morning_continued",
    "ch7_address_start", "ch7_b2f_free", "ch7_chatot", "ch7_saved",
    "ch7_saved_continued", "ch7_dungeon"."""
    d = D(run)
    game = run.game
    not_free = lambda f: not game.ground_free(f)  # noqa: E731
    yield from d.mash_until(lambda f: (game.map_name(f) or "").startswith("MAP_SKY"))
    d.post("ch7_first_map")
    yield from ch3_story(d, lambda f: False, free_frames=30, limit=30000)
    d.post("ch7_morning_free", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(30)
    yield from d.reset_and_continue("ch7_morning_continued", lambda f: game.ground_free(f))
    yield from d.idle(20)
    yield from ch3_walk(d, "LEFT", 400, not_free)
    d.post("ch7_address_start")
    yield from ch3_story(d, lambda f: game.scenario(f) == (9, 1) and game.ground_free(f),
                         free_frames=None, limit=30000)
    yield from ch3_settle(d)
    d.post("ch7_b2f_free", (game.scenario(d.f), game.map_name(d.f), game.hero_tile(d.f)))
    # Chatot stands at (57, 27.5): up to him from below
    yield from ch3_goto(d, 57, None)
    yield from ch3_goto(d, None, 29)
    yield from d.hold("UP", 20)
    yield from d.press("UP+A", 4, 30)
    yield from d.mash_until(lambda f: game.print_state(f) in PRINT_WAITING)
    d.post("ch7_chatot", f.text if (f := d.f) else "")
    yield from d.mash_until(lambda f: game.print_state(f) in PRINT_WAITING and "adventure has been saved" in f.text)
    d.post("ch7_saved", game.scenario(d.f))
    yield from d.reset_and_continue("ch7_saved_continued",
                                    lambda f: (game.map_name(f) or "") in ("MAP_SKY_CRAGGY_COAST", "MAP_SKY_WORLD_MAP_CH7"))
    yield from d.mash_until(lambda f: game.in_dungeon(f) and game.input_waits(f) > 0)
    d.post("ch7_dungeon", (game.scenario(d.f), game.dungeon_location(d.f)))
    yield from d.idle(120)


def _screen_stats(f):
    """(colours on an 8-pixel grid, mean brightness) of a frame: a picture or a
    plain black / white screen."""
    fb = np.asarray(f.fb)
    return len({tuple(p) for row in fb[::8, ::8] for p in row}), round(float(fb.mean()), 1)


def _camp_way_on(d, x, y, second=False, ask=None):
    """In a camp's free roam: walk to (x, y) (the way on's trigger) and take the
    partner's first answers (A) until the dungeon; second: "Which way should we
    go?" takes the second way (Side Path, Rock Path). ask: post this name with
    the screen (_screen_stats, the hero's and the partner's places) once the
    first question waits."""
    game = d.run.game
    yield from ch3_settle(d)
    yield from ch3_goto(d, x, None, stop=lambda f: not game.ground_free(f))
    yield from ch3_goto(d, None, y, stop=lambda f: not game.ground_free(f))
    if ask:
        for _ in range(3000):
            f = yield from d.step(0)
            if game.print_state(f) in PRINT_WAITING and "ready" in (f.text or ""):
                break
        yield from d.idle(20)
        d.post(ask, (_screen_stats(d.f), d.f.text, game.lives_positions(d.f)[:2]))
    if second:
        # A on each box and the first question ("Are you ready?": "All set!"), not on this one
        for _ in range(3000):
            f = yield from d.step(0)
            if "Which way" in (f.text or ""):
                break
            if game.print_state(f) in PRINT_WAITING or game.print_state(f) == 4:
                yield from d.idle(20)
                if "Which way" not in (d.f.text or ""):
                    yield from d.press("A", 4, 4)
        yield from d.idle(20)
        for k in ("DOWN", "A"):
            yield from d.press(k, 4, 20)
    # (sArrowsFrames keeps the last dungeon's count until the new floor starts)
    yield from d.mash_until(lambda f: game.in_dungeon(f) and game.dungeon_location(f)[1] >= 1
                            and game.input_waits(f) > 0)


def ch7coast(run):
    """Craggy Coast's camp (DEBUG_BOOT_EVENT=SKY_COAST_CAMP_DEBUG_EVENT, (9, 2)):
    Bidoof (A facing him), the rock (A: its menu, Cancel), the way on (EoS
    um0801: m08a0901, "Craggy Coast"), Craggy Coast 1F-9F (as `_walk_run`),
    EVENT_M08_10 to Mt. Horn's camp at (9, 4); its way on: m08b1301, "Mt.
    Horn" into the dungeon at (9, 5). Posts "coast_free", "coast_bidoof",
    "coast_rock", "coast_dungeon", "coast_left", "horn_free", "horn_dungeon"."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: game.map_name(f) == "MAP_SKY_CRAGGY_COAST_CH3" and game.ground_free(f))
    yield from ch3_settle(d)
    d.post("coast_free", (game.scenario(d.f), game.map_name(d.f), game.hero_tile(d.f)))
    # Bidoof at (49, 30.5), the cliff on his right: from above him (the partner
    # trails behind, to the left)
    yield from ch3_goto(d, None, 28)
    yield from ch3_goto(d, 49, None)
    yield from d.hold("DOWN", 10)
    yield from d.press("DOWN+A", 4, 30)
    d.post("coast_at_bidoof", game.hero_tile(d.f))
    yield from d.mash_until(lambda f: game.print_state(f) in PRINT_WAITING)
    d.post("coast_bidoof", d.f.text)
    yield from ch3_story(d, lambda f: False, free_frames=30, limit=3000)
    # the rock at (39-40, 27): from below
    yield from ch3_goto(d, 40, None)
    yield from ch3_goto(d, None, 29)
    yield from d.hold("UP", 10)
    yield from d.press("UP+A", 4, 30)
    yield from d.mash_until(lambda f: game.print_state(f) in PRINT_WAITING or game.print_state(f) == 4, limit=300)
    d.post("coast_rock", d.f.text)
    for k in ("DOWN", "DOWN", "A"):
        yield from d.press(k, 4, 20)
    yield from ch3_story(d, lambda f: False, free_frames=30, limit=3000)
    yield from _camp_way_on(d, 45, 24)
    d.post("coast_dungeon", (game.scenario(d.f), game.dungeon_location(d.f)))
    yield from _walk_run(d, "coast_")
    d.post("coast_left")
    yield from ch3_story(d, lambda f: game.map_name(f) == "MAP_SKY_MT_HORN_CH3" and game.ground_free(f),
                         free_frames=None, limit=40000)
    d.post("horn_free", (game.scenario(d.f), game.map_name(d.f)))
    yield from _camp_way_on(d, 44, 16)
    d.post("horn_dungeon", (game.scenario(d.f), game.dungeon_location(d.f)))
    yield from d.idle(60)


def ch7paths(run):
    """The expedition's second ways: Craggy Coast's camp at (9, 2)
    (DEBUG_BOOT_EVENT=SKY_COAST_CAMP_DEBUG_EVENT): "Side Path", its 5 floors,
    EVENT_M08_07 (m08a0701: (9, 3)) back to the camp. Posts "side_dungeon",
    "side_left", "side_camp"."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: game.map_name(f) == "MAP_SKY_CRAGGY_COAST_CH3" and game.ground_free(f))
    yield from _camp_way_on(d, 45, 24, second=True)
    d.post("side_dungeon", (game.scenario(d.f), game.dungeon_location(d.f)))
    yield from _walk_run(d, "side_")
    d.post("side_left")
    yield from ch3_story(d, lambda f: game.map_name(f) == "MAP_SKY_CRAGGY_COAST_CH3" and game.ground_free(f),
                         free_frames=None, limit=30000)
    d.post("side_camp", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(60)


def ch7rock(run):
    """Mt. Horn's camp at (9, 4) (DEBUG_BOOT_EVENT=SKY_HORN_CAMP_DEBUG_EVENT): "Rock
    Path", its 5 floors, EVENT_M08_11 (m08a1101: (9, 6)) back to the camp.
    Posts "rock_dungeon", "rock_left", "rock_camp"."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: game.map_name(f) == "MAP_SKY_MT_HORN_CH3" and game.ground_free(f))
    yield from _camp_way_on(d, 44, 16, second=True)
    d.post("rock_dungeon", (game.scenario(d.f), game.dungeon_location(d.f)))
    yield from _walk_run(d, "rock_")
    d.post("rock_left")
    yield from ch3_story(d, lambda f: game.map_name(f) == "MAP_SKY_MT_HORN_CH3" and game.ground_free(f),
                         free_frames=None, limit=30000)
    d.post("rock_camp", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(60)


def ch8(run):
    """Chapter 8 from its start (DEBUG_BOOT_EVENT=SKY_CH8_START, (10, 0)): EVENT_M09_01
    (the card, the base camp: (10, 1)); the camp's free roam: Chatot (A), the
    way on (m09a0201: "Foggy Forest") into Foggy Forest at (10, 2). Posts
    "ch8_camp_free", "ch8_chatot", "ch8_dungeon"."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: game.map_name(f) == "MAP_SKY_BASE_CAMP_CH3" and game.ground_free(f))
    yield from ch3_settle(d)
    d.post("ch8_camp_free", (game.scenario(d.f), game.map_name(d.f), game.hero_tile(d.f)))
    # Chatot at (46, 47.5), the tent behind him: up to his row, then left into him
    yield from ch3_goto(d, None, 47.5)
    yield from d.hold("LEFT", 40)
    d.post("ch8_at_chatot", (game.hero_tile(d.f), game.lives_positions(d.f)[:4]))
    yield from d.press("LEFT+A", 4, 30)
    yield from d.mash_until(lambda f: game.print_state(f) in PRINT_WAITING, limit=600)
    d.post("ch8_chatot", d.f.text)
    # (Chatot turns between his lines: a moment of free roam that is not the end)
    yield from ch3_story(d, lambda f: False, free_frames=150, limit=4000)
    # around Chatot: down, across to the camp's path, then up to the way on
    yield from ch3_goto(d, None, 51.5)
    yield from ch3_goto(d, 38, None)
    yield from _camp_way_on(d, 38, 37, ask="ch8_way_on_ask")
    d.post("ch8_dungeon", (game.scenario(d.f), game.dungeon_location(d.f)))
    yield from d.idle(60)


def ch8forest(run):
    """Foggy Forest (DEBUG_BOOT_EVENT=SKY_FOGGY_FOREST_DEBUG_EVENT, (10, 2)): 1F-11F (as
    `_walk_run`), EVENT_M09_06_07 to m09a0608's save; reset and Continue: m09a0701,
    (11, 0): chapter 9's arrival at Steam Cave. Posts "forest_left", "ch8_saved",
    "ch8_saved_continued", "ch8_apples_last_line", "ch8_next_chapter"."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: game.in_dungeon(f) and game.input_waits(f) > 0)
    yield from _walk_run(d, "forest_")
    d.post("forest_left")
    # on the way: the screens of m09d0612 ("That's it!", after the dizzy spell's
    # white), m09d0212 (the flashback at the camp) and m09a0605's statue (its eye
    # glows red: EoS's palette row 4, the most red pixels after the stone goes in)
    seen, first, red = set(), {}, [0, None]

    def watch(f):
        text = f.text or ""
        # (the text as the game holds it: "'" and "," come as ~27 / ~2c)
        for key, name in (("s it!", "ch8_vision_text"), ("Huh? What is this", "ch8_stone_flashback")):
            # the line's screen once it has been up a moment (the box drawn, any fade done)
            if key in text and name not in seen:
                first.setdefault(name, f.n)
                if f.n - first[name] >= 20:
                    seen.add(name)
                    d.post(name, (_screen_stats(f), np.asarray(f.fb).copy()))
        if "stone chest" in text:
            seen.add("stone")
        if "stone" in seen and game.map_name(f) == "MAP_SKY_FOGGY_FOREST_END":
            fb = np.asarray(f.fb).astype(int)
            n = int(((fb[..., 0] >= 224) & (fb[..., 1] < 64) & (fb[..., 2] < 64)).sum())
            if n > red[0]:
                red[0], red[1] = n, fb.astype(np.uint8)
        return game.print_state(f) in PRINT_WAITING and "adventure has been saved" in text

    yield from d.mash_until(watch)
    d.post("ch8_eye_red", tuple(red))
    d.post("ch8_saved", game.scenario(d.f))
    yield from d.reset_and_continue("ch8_saved_continued",
                                    lambda f: game.map_name(f) == "MAP_SKY_FOGGY_FOREST_END")
    yield from d.mash_until(lambda f: "Is finished!" in (f.text or ""))
    d.post("ch8_apples_last_line", game.any_se_playing(d.f, 576))
    yield from d.mash_until(lambda f: game.map_name(f) == "MAP_SKY_STEAM_CAVE_CH3" and game.ground_free(f))
    d.post("ch8_next_chapter", (game.scenario(d.f), game.map_name(d.f), game.any_se_playing(d.f, 576)))
    yield from d.idle(60)


def ch9(run):
    """Chapter 9 from its start (DEBUG_BOOT_EVENT=SKY_CH9_START, (11, 0)):
    EVENT_M10_01 (the card, Steam Cave's way in: (11, 1)); the free roam; the way on
    (m10a0201: "Yes"), EVENT_M10_03 (m10a0301: the guild at the lake, (11, 2)) into
    Steam Cave. Posts "ch9_free", "ch9_dungeon"."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: game.map_name(f) == "MAP_SKY_STEAM_CAVE_CH3" and game.ground_free(f))
    yield from ch3_settle(d)
    d.post("ch9_free", (game.scenario(d.f), game.map_name(d.f), game.hero_tile(d.f)))
    yield from _camp_way_on(d, 32, 25)
    d.post("ch9_dungeon", (game.scenario(d.f), game.dungeon_location(d.f)))
    yield from d.idle(60)


def ch9cave(run):
    """Chapter 9 as `ch9`, then Steam Cave floor by floor (as `bluff`) to its end
    (DEC-162: the floors after the first). Posts "ch9cave_floor_<n>",
    "ch9cave_stairs_<n>", then "ch9cave_after" (scenario, map) once out."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: game.map_name(f) == "MAP_SKY_STEAM_CAVE_CH3" and game.ground_free(f))
    yield from ch3_settle(d)
    yield from _camp_way_on(d, 32, 25)
    yield from _walk_run(d, "ch9cave_")
    yield from d.mash_until(lambda f: game.ground_free(f) or game.in_dungeon(f))
    d.post("ch9cave_after", (game.scenario(d.f), game.map_name(d.f), game.in_dungeon(d.f)))
    yield from d.idle(60)


def ch9rest(run):
    """Upper Steam Cave's rest stop at (11, 4) (DEBUG_BOOT_EVENT=SKY_REST_STOP_DEBUG_EVENT):
    the free roam, the way on (m10a0601: "Yes") into Upper Steam Cave. Posts
    "rest_free" (scenario, map, the screen's colours), "rest_dungeon"."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: game.map_name(f) == "MAP_SKY_UPPER_STEAM_CAVE_CH3" and game.ground_free(f))
    yield from ch3_settle(d)
    d.post("rest_free", (game.scenario(d.f), game.map_name(d.f), len({tuple(p) for row in d.f.fb[::8, ::8] for p in row})))
    yield from _camp_way_on(d, 26, 13)   # left of the rock (29.5, 29), then up
    d.post("rest_dungeon", (game.scenario(d.f), game.dungeon_location(d.f)))
    yield from d.idle(60)


def _leave_crew_room(d):
    """From the crew room's free roam: west to its exit (the address follows)."""
    game = d.run.game
    yield from ch3_settle(d)
    yield from ch3_walk(d, "LEFT", 400, lambda f: not game.ground_free(f))


def _story_to(d, map_name, limit=30000):
    game = d.run.game
    yield from ch3_story(d, lambda f: game.map_name(f) == map_name and game.ground_free(f), free_frames=None, limit=limit)


def ch10(run):
    """Chapter 10 from its start (DEBUG_BOOT_EVENT=SKY_CH10_START, (12, 0)): EVENT_M11_01
    (the card, the crew room); out of the crew room: the address and m11a0201 to the
    free roam on B2F at (12, 1). Posts "ch10_crew", "ch10_b2f"."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: game.map_name(f) == "MAP_SKY_GUILD_CREW_ROOM_CH3" and game.ground_free(f))
    d.post("ch10_crew", (game.scenario(d.f), game.map_name(d.f)))
    yield from _leave_crew_room(d)
    yield from _story_to(d, "MAP_SKY_GUILD_B2F_CH3")
    d.post("ch10_b2f", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(60)


def ch10night(run):
    """(12, 1)'s end (DEBUG_BOOT_EVENT=SKY_CH10_DAY_END_EVENT DEBUG_BOOT_SCENARIO=12,1):
    EVENT_M11_03 (dinner, m11a0301, m11a0303, the morning) to the crew room at (12, 2);
    out of it: EVENT_M11_04 (m11a0401) to B2F at (12, 3); the square's west exit:
    EVENT_M11_05 (Dusknoir in town) to B2F at (12, 4). Posts "ch10_morning",
    "ch10_b2f3", "ch10_town"."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: game.map_name(f) == "MAP_SKY_GUILD_CREW_ROOM_CH3" and game.ground_free(f))
    d.post("ch10_morning", (game.scenario(d.f), game.map_name(d.f)))
    yield from _leave_crew_room(d)
    yield from _story_to(d, "MAP_SKY_GUILD_B2F_CH3")
    d.post("ch10_b2f3", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(60)


def ch10town(run):
    """(12, 3) (DEBUG_BOOT_EVENT=SKY_FREE_ROAM_DEBUG_EVENT DEBUG_BOOT_SCENARIO=12,3): from
    the crossroads west into the square, then its west exit: EVENT_M11_05 (m11a0501:
    Dusknoir, (12, 4); m11a0502) to the free roam on B2F. Posts "ch10_square", "ch10_town"."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: game.map_name(f) in CROSSROADS and game.ground_free(f))
    yield from ch3_settle(d)
    yield from ch3_goto(d, None, 24.5)
    yield from ch3_walk(d, "LEFT", 600, lambda f: game.map_name(f) == "MAP_SKY_TREASURE_TOWN_SQUARE" and not game.ground_free(f))
    yield from ch3_story(d, lambda f: game.map_name(f) == "MAP_SKY_TREASURE_TOWN_SQUARE" and game.ground_free(f),
                         free_frames=None, limit=4000)
    d.post("ch10_square", (game.scenario(d.f), game.map_name(d.f)))
    yield from ch3_settle(d)
    yield from ch3_goto(d, None, 26.5)
    yield from ch3_walk(d, "LEFT", 900, lambda f: not game.ground_free(f))
    yield from _story_to(d, "MAP_SKY_GUILD_B2F_CH3")
    d.post("ch10_town", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(60)


def town_shops(run):
    """Treasure Town's services from EoS's (12, 0) (DEBUG_BOOT_EVENT=SKY_FREE_ROAM_DEBUG_EVENT
    DEBUG_BOOT_SCENARIO=12,5): from the crossroads west into the square; A facing up at
    Electivire (the Link Shop) and at Chansey (the Day Care); the square's west exit to
    the west side; A at Xatu (the Appraisal). Posts "shops_square", "shops_link",
    "shops_daycare", "shops_west", "shops_appraisal" (each one's boxes up to its service's line)."""
    d = D(run)
    game = run.game

    def talk(name, want):
        yield from d.hold("UP", 3)
        yield from d.press("A", 4, 30)
        f = yield from d.mash_until(lambda f: bool(f.text) or d.n > 40000)
        seen = [f.text]
        for _ in range(8):                        # on through EoS's chat (A) to the service's own line
            if want in seen[-1]:
                break
            yield from d.press("A", 4, 40)
            if d.f.text and d.f.text != seen[-1]:
                seen.append(d.f.text)
        d.post(name, " | ".join(seen))
        for _ in range(30):                       # out of the boxes and menus (no stray B in free roam)
            if game.ground_free(d.f) and not d.f.text:
                break
            yield from d.press("B", 4, 30)
        yield from ch3_story(d, lambda f: game.ground_free(f) and not f.text, limit=3000)

    yield from d.mash_until(lambda f: game.map_name(f) in CROSSROADS and game.ground_free(f))
    yield from ch3_settle(d)
    yield from ch3_goto(d, None, 24.5)
    yield from ch3_walk(d, "LEFT", 600, lambda f: game.map_name(f) == "MAP_SKY_TREASURE_TOWN_SQUARE" and not game.ground_free(f))
    yield from ch3_story(d, lambda f: game.map_name(f) == "MAP_SKY_TREASURE_TOWN_SQUARE" and game.ground_free(f),
                         free_frames=None, limit=4000)
    yield from ch3_settle(d)
    d.post("shops_square", (game.scenario(d.f), game.map_name(d.f), game.hero_tile(d.f)))
    yield from ch3_goto(d, None, 26.5)
    yield from ch3_goto(d, 23, None)                   # Electivire's stall
    yield from ch3_goto(d, None, 21.5)
    yield from talk("shops_link", "Link Shop")
    yield from ch3_goto(d, None, 26.5)
    yield from ch3_goto(d, 42, None)                   # the way down past the fences
    yield from ch3_goto(d, None, 46.5)
    yield from ch3_goto(d, 34, None)                   # Chansey's door
    yield from talk("shops_daycare", "Day Care")
    yield from ch3_goto(d, None, 46.5)
    yield from ch3_goto(d, 42, None)
    yield from ch3_goto(d, None, 26.5)
    yield from ch3_walk(d, "LEFT", 900, lambda f: game.map_name(f) == "MAP_SKY_TREASURE_TOWN_WEST")
    yield from ch3_settle(d)
    d.post("shops_west", (game.map_name(d.f), game.hero_tile(d.f)))
    yield from ch3_goto(d, None, 26.5)
    yield from ch3_goto(d, 42, None)                   # the way down (collision x 39-44)
    yield from ch3_goto(d, None, 46.5)
    yield from ch3_goto(d, 30, None)                   # below Xatu's ledge
    yield from talk("shops_appraisal", "Appraisal")
    yield from d.idle(60)


def treasure(run):
    """EoS's treasure box and Egg (make DEBUG_SKY_TREASURE=1 DEBUG_BOOT_EVENT=SKY_FREE_ROAM_DEBUG_EVENT
    DEBUG_BOOT_SCENARIO=12,5: a Gorgeous Box, 1000 Poké and an Egg due to hatch,
    src/sky_treasure.c). The route of town_shops: at Chansey, Check Egg (A) on through the
    hatching to "Accept ... into the team?" Yes; at Xatu, Appraise, the bag's box, Yes, on
    through the reveal. Posts "treasure_daycare" and "treasure_appraisal" (the boxes seen)."""
    d = D(run)
    game = run.game

    def talk(name, stop, presses=40):
        yield from d.hold("UP", 3)
        yield from d.press("A", 4, 30)
        yield from d.mash_until(lambda f: bool(f.text) or d.n > 60000)
        seen = [d.f.text]
        for _ in range(presses):                  # A on through every box and menu (each menu's first choice)
            if stop in seen[-1]:
                break
            yield from d.press("A", 4, 40)
            for _ in range(20):
                if d.f.text and d.f.text != seen[-1]:
                    seen.append(d.f.text)
                    break
                yield from d.idle(4)
        d.post(name, seen)
        for _ in range(40):                       # out of the boxes and menus
            if game.ground_free(d.f) and not d.f.text:
                break
            yield from d.press("B", 4, 30)
        yield from ch3_story(d, lambda f: game.ground_free(f) and not f.text, limit=3000)

    yield from d.mash_until(lambda f: game.map_name(f) in CROSSROADS and game.ground_free(f))
    yield from ch3_settle(d)
    yield from ch3_goto(d, None, 24.5)
    yield from ch3_walk(d, "LEFT", 600, lambda f: game.map_name(f) == "MAP_SKY_TREASURE_TOWN_SQUARE" and not game.ground_free(f))
    yield from ch3_story(d, lambda f: game.map_name(f) == "MAP_SKY_TREASURE_TOWN_SQUARE" and game.ground_free(f),
                         free_frames=None, limit=4000)
    yield from ch3_settle(d)
    yield from ch3_goto(d, None, 26.5)
    yield from ch3_goto(d, 42, None)
    yield from ch3_goto(d, None, 46.5)
    yield from ch3_goto(d, 34, None)                   # Chansey's door
    yield from talk("treasure_daycare", "anything else")
    yield from ch3_goto(d, None, 46.5)
    yield from ch3_goto(d, 42, None)
    yield from ch3_goto(d, None, 26.5)
    yield from ch3_walk(d, "LEFT", 900, lambda f: game.map_name(f) == "MAP_SKY_TREASURE_TOWN_WEST")
    yield from ch3_settle(d)
    yield from ch3_goto(d, None, 26.5)
    yield from ch3_goto(d, 42, None)
    yield from ch3_goto(d, None, 46.5)
    yield from ch3_goto(d, 30, None)                   # below Xatu's ledge
    yield from talk("treasure_appraisal", "What more")
    yield from d.idle(60)


def town(run):
    """Treasure Town's free roam at any scenario (DEBUG_BOOT_EVENT=SKY_FREE_ROAM_DEBUG_EVENT
    DEBUG_BOOT_SCENARIO=a,b): from the crossroads west into the square, west again
    to Kecleon Market, A at the green brother. Posts "town_square" and "town_west"
    ((scenario, map, the ground actors' species)), "town_shop" (the first box's text)."""
    d = D(run)
    game = run.game
    in_town = lambda name: lambda f: (game.map_name(f) or "").startswith(name)  # noqa: E731
    species = lambda: sorted({s for _, s, _ in game.lives_positions(d.f)})  # noqa: E731
    yield from d.mash_until(lambda f: game.map_name(f) in CROSSROADS and game.ground_free(f))
    yield from ch3_settle(d)
    yield from ch3_goto(d, None, 24.5)
    yield from ch3_walk(d, "LEFT", 600, in_town("MAP_SKY_TREASURE_TOWN_SQUARE"))
    yield from ch3_settle(d)
    d.post("town_square", (game.scenario(d.f), game.map_name(d.f), species()))
    yield from ch3_goto(d, None, 26.5)
    yield from ch3_through(d, -2, None)
    d.post("town_west", (game.scenario(d.f), game.map_name(d.f), species()))
    yield from ch3_goto(d, None, 26.5)
    yield from ch3_goto(d, 41.5, None)
    yield from ch3_goto(d, None, 21.5)
    yield from d.hold("UP", 3)
    yield from d.press("A", 4, 30)
    text = ""
    for _ in range(90):
        text = game.textbox_text(d.f)
        if text.strip():
            break
        yield from d.idle(10)
    # on through the brother's lines (A) until the shop's own greeting
    seen = [text]
    for _ in range(12):
        if "Welcome" in text:
            break
        yield from d.press("A", 4, 40)
        text = game.textbox_text(d.f)
        if text.strip() and text != seen[-1]:
            seen.append(text)
    d.post("town_shop", " | ".join(seen))
    for _ in range(6):
        yield from d.idle(60)
        yield from d.press("B", 4, 30)
    yield from ch3_settle(d)
    # the square, the crossroads, the guild's entrance, 1F, B1F: Chimecho (65, 29.5)
    yield from ch3_goto(d, None, 26.5)
    yield from ch3_through(d, 70, None)
    yield from ch3_goto(d, None, 26.5)
    yield from ch3_through(d, 85, None)
    if game.map_name(d.f) != "MAP_SKY_SPINDA_CAFE" and game.scenario(d.f) == (7, 2):
        # (7, 2) into the crossroads: EoS EVENT_S30_02 (the café opens), then free roam in the café
        yield from ch3_story(d, lambda f: game.map_name(f) == "MAP_SKY_SPINDA_CAFE" and game.ground_free(f)
                             and not f.text, limit=12000)
    if game.map_name(d.f) == "MAP_SKY_SPINDA_CAFE":        # back up the café's stairs (as cafe())
        yield from ch3_settle(d)
        yield from ch3_goto(d, 29, None)
        yield from ch3_goto(d, None, 24.5)
        yield from ch3_goto(d, 43, None)
        yield from ch3_through(d, None, 46)
    yield from ch3_through(d, 27, 0)
    yield from ch3_through(d, 30, 15)
    yield from ch3_through(d, 25.5, 18)
    yield from ch3_goto(d, None, 34.5)   # below the Assembly's counter
    yield from ch3_goto(d, 65, None)
    yield from d.hold("UP", 40)                          # up to the counter
    yield from d.press("A", 4, 30)
    seen = []
    for _ in range(14):
        text = game.textbox_text(d.f)
        if text.strip() and (not seen or text != seen[-1]):
            seen.append(text)
        if "Assembly!" in text:
            break
        yield from d.press("A", 4, 40)
    d.post("town_chimecho", (game.map_name(d.f), " | ".join(seen), game.lives_positions(d.f)[:2]))
    # Members: the friend list
    yield from d.idle(60)
    yield from d.press("A", 4, 90)
    d.post("town_assembly_list")
    yield from d.idle(30)


def beachcave(run):
    """The beach's cave mouth (EoS D01P11A enter02) at any scenario (DEBUG_BOOT_EVENT=
    SKY_FREE_ROAM_DEBUG_EVENT DEBUG_BOOT_SCENARIO=a,b): from the crossroads south to
    the beach path, west to the beach, west into the mouth; A (Yes) into Beach Cave.
    Posts "beach_free" (the map), "beach_cave_ask" (the box at the mouth),
    "beach_cave_entered" (in a dungeon)."""
    d = D(run)
    game = run.game
    on = lambda name: lambda f: game.map_name(f) == name  # noqa: E731
    yield from d.mash_until(lambda f: game.map_name(f) in CROSSROADS and game.ground_free(f))
    yield from ch3_settle(d)
    yield from ch3_goto(d, 27, None)
    yield from ch3_walk(d, "DOWN", 900, on("MAP_SKY_BEACH_PATH"))
    yield from ch3_settle(d)
    yield from ch3_goto(d, None, 30)
    yield from ch3_walk(d, "LEFT", 900, lambda f: (game.map_name(f) or "").startswith("MAP_SKY_BEACH_DAY"))
    yield from ch3_settle(d)
    d.post("beach_free", game.map_name(d.f))
    yield from ch3_goto(d, 9, None)                      # along the shore (rocks above)
    yield from ch3_walk(d, "UP", 600, lambda f: not game.ground_free(f))
    text = ""
    for _ in range(60):
        text = game.textbox_text(d.f)
        if text.strip():
            break
        yield from d.idle(10)
    d.post("beach_cave_ask", text)
    d.post("beach_cave_at", game.hero_tile(d.f))
    for _ in range(30):
        if game.in_dungeon(d.f):
            break
        yield from d.press("A", 4, 40)
    yield from ch3_story(d, lambda f: game.in_dungeon(f), limit=3000)
    d.post("beach_cave_entered", game.in_dungeon(d.f))
    yield from d.idle(30)


def bluffbush(run):
    """Sharpedo Bluff's greenery over the cave's mouth (EoS H01P99A layer 10) at any
    scenario (DEBUG_BOOT_EVENT=SKY_FREE_ROAM_DEBUG_EVENT): from the crossroads through
    town to the bluff, up into the greenery from below, then A at it. Posts
    "bush_free" (the map), "bush_walk" (the hero's tile after walking up into it),
    "bush_a" (the box A brought up, '' for none; and whether free roam went on)."""
    d = D(run)
    game = run.game
    in_town = lambda name: lambda f: (game.map_name(f) or "").startswith(name)  # noqa: E731
    yield from d.mash_until(lambda f: game.map_name(f) in CROSSROADS and game.ground_free(f))
    yield from ch3_settle(d)
    yield from ch3_goto(d, None, 24.5)
    yield from ch3_walk(d, "LEFT", 600, in_town("MAP_SKY_TREASURE_TOWN_SQUARE"))
    yield from ch3_settle(d)
    yield from ch3_goto(d, None, 26.5)
    yield from ch3_through(d, -2, None)
    yield from ch3_through(d, -2, None)
    d.post("bush_free", game.map_name(d.f))
    yield from ch3_goto(d, 35.5, None)
    yield from ch3_walk(d, "UP", 120, lambda f: False)
    d.post("bush_walk", game.hero_tile(d.f))
    yield from d.press("A", 4, 60)
    text = ""
    for _ in range(20):
        text = game.textbox_text(d.f)
        if text.strip():
            break
        yield from d.idle(6)
    yield from d.idle(60)
    # its blocking box on the right (EoS's NULL object): A there too
    yield from d.hold("RIGHT", 40)
    yield from d.press("A", 4, 60)
    for _ in range(20):
        if game.textbox_text(d.f).strip():
            text += " | " + game.textbox_text(d.f)
            break
        yield from d.idle(6)
    yield from d.idle(60)
    d.post("bush_a", (text, game.ground_free(d.f)))
    yield from d.idle(30)


def ch10dusk(run):
    """(12, 4)'s end (DEBUG_BOOT_EVENT=SKY_CH10_DAY_END_EVENT DEBUG_BOOT_SCENARIO=12,4):
    EVENT_M11_06_07 (dinner with Dusknoir, the night, the dream: (13, 0)), then
    chapter 10b's morning in the crew room. Posts "ch10_next_morning"."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: game.map_name(f) == "MAP_SKY_GUILD_CREW_ROOM_CH3" and game.ground_free(f))
    d.post("ch10_next_morning", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(60)


def ch10b(run):
    """Chapter 10b from its morning (DEBUG_BOOT_EVENT=SKY_CH10B_START, (13, 0)): out of
    the crew room: EVENT_M12_01 (the address, m12a0101; the gate, m12a0102: (13, 1)) to
    the gate's free roam; down to the crossroads and east: "Amp Plains" (the list's
    cursor starts on it), EVENT_M12_02 (m12a0201) into Amp Plains at (13, 2). Posts
    "ch10b_crew", "ch10b_gate", "ch10b_cross", "ch10b_dungeon"."""
    d = D(run)
    game = run.game
    not_free = lambda f: not game.ground_free(f)  # noqa: E731
    yield from d.mash_until(lambda f: game.map_name(f) == "MAP_SKY_GUILD_CREW_ROOM_CH3" and game.ground_free(f))
    d.post("ch10b_crew", (game.scenario(d.f), game.map_name(d.f)))
    yield from _leave_crew_room(d)
    yield from ch3_story(d, lambda f: game.scenario(f) == (13, 1) and game.ground_free(f),
                         free_frames=None, limit=20000)
    d.post("ch10b_gate", (game.scenario(d.f), game.map_name(d.f)))
    yield from ch3_settle(d)
    yield from ch3_goto(d, 30, None)
    yield from ch3_through(d, None, 52)
    d.post("ch10b_cross", game.map_name(d.f))
    yield from ch3_goto(d, None, 24.5)
    yield from ch3_walk(d, "RIGHT", 400, not_free)
    yield from ch3_story(d, lambda f: game.in_dungeon(f), free_frames=None, limit=20000)
    yield from d.mash_until(lambda f: game.in_dungeon(f) and game.input_waits(f) > 0)
    d.post("ch10b_dungeon", (game.scenario(d.f), game.dungeon_location(d.f)))
    yield from d.idle(120)


def ch10b_rest(run):
    """Far Amp Plains' rest stop at (13, 2) (DEBUG_BOOT_EVENT=SKY_CH10B_START
    DEBUG_BOOT_SCENARIO=13,2): the free roam; the way on (m12a0501: "Yes"):
    EVENT_M12_06 (m12a0601 at the rest stop and in Treasure Town: (13, 3)) into Far
    Amp Plains. Posts "ch10b_rest_free" (scenario, map, the screen's colours),
    "ch10b_rest_dungeon"."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: game.map_name(f) == "MAP_SKY_FAR_AMP_PLAINS_CH3" and game.ground_free(f))
    yield from ch3_settle(d)
    d.post("ch10b_rest_free", (game.scenario(d.f), game.map_name(d.f),
                              len({tuple(p) for row in d.f.fb[::8, ::8] for p in row})))
    yield from _camp_way_on(d, 26, 13)   # left of the rock (29.5, 29), then up
    d.post("ch10b_rest_dungeon", (game.scenario(d.f), game.dungeon_location(d.f)))
    yield from d.idle(60)


def ch10b_clearing(run):
    """Far Amp Plains cleared at (13, 3) (DEBUG_BOOT_EVENT=SKY_CH10B_START
    DEBUG_BOOT_SCENARIO=13,3): EVENT_M12_08 (m12a0801: Manectric, (13, 4)) into Amp
    Clearing; the fight (as `_walk_run`); EVENT_M12_10_12: m12a1001 to its save;
    reset and Continue: Treasure Town (m12a1101), the beach (m12a1201: (14, 0)),
    the demo's end. Posts "ch10b_clearing", "ch10b_clearing_left", "ch10b_saved",
    "ch10b_continued", "ch10b_demo_end"."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: game.in_dungeon(f) and game.dungeon_location(f)[1] >= 1
                            and game.input_waits(f) > 0)
    d.post("ch10b_clearing", (game.scenario(d.f), game.dungeon_location(d.f)))
    yield from _walk_run(d, "ch10b_clearing_")
    d.post("ch10b_clearing_left")
    yield from d.mash_until(lambda f: game.print_state(f) in PRINT_WAITING and "adventure has been saved" in (f.text or ""))
    d.post("ch10b_saved", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(120)
    yield from d.reset_and_continue("ch10b_continued", lambda f: game.map_name(f) == "MAP_SKY_TREASURE_TOWN_WEST_CH10B")
    yield from d.mash_until(lambda f: game.map_name(f) == "MAP_SKY_TREASURE_TOWN_SQUARE" and game.ground_free(f))
    d.post("ch10b_next_chapter", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(60)


def ch11gate(run):
    """(14, 1) at the guild's gate (DEBUG_BOOT_EVENT=SKY_CH11_START
    DEBUG_BOOT_SCENARIO=14,1): up into the guild's door: EVENT_M13_03 (the
    meeting, (14, 2); Chatot's map; the teams) to the free roam on B1F. Posts
    "ch11_gate", "ch11_b1f"."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: game.map_name(f) == "MAP_SKY_GUILD_ENTRANCE_DAY" and game.ground_free(f))
    yield from ch3_settle(d)
    d.post("ch11_gate", (game.scenario(d.f), game.map_name(d.f)))
    yield from ch3_walk(d, "UP", 400, lambda f: not game.ground_free(f))
    yield from _story_to(d, "MAP_SKY_GUILD_B1F_CH3")
    d.post("ch11_b1f", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(60)


def swapshop(run):
    """The Croagunk Swap Shop (DEBUG_BOOT_EVENT=SKY_CH11_START
    DEBUG_BOOT_SCENARIO=14,1 DEBUG_SKY_TREASURE=1): ch11gate's way to B1F, down to B2F,
    A at Croagunk's ledge, "Swap", the first item (the debug boot holds what it takes), "Yes". Posts "swap_boxes" (each box's text) and "swap_done"."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: game.map_name(f) == "MAP_SKY_GUILD_ENTRANCE_DAY" and game.ground_free(f))
    yield from ch3_settle(d)
    yield from ch3_walk(d, "UP", 400, lambda f: not game.ground_free(f))
    yield from _story_to(d, "MAP_SKY_GUILD_B1F_CH3")
    yield from ch3_settle(d)
    yield from ch3_goto(d, 46, None)                   # up the ladder's foot: down to B2F
    yield from ch3_walk(d, "UP", 300, lambda f: game.map_name(f) == "MAP_SKY_GUILD_B2F_CH3")
    yield from ch3_settle(d)
    d.post("swap_b2f", game.hero_tile(d.f))
    yield from ch3_goto(d, None, 33)
    yield from ch3_goto(d, 28.5, None)
    yield from ch3_goto(d, None, 31)
    # walking up to him the first time: EoS m00p0201, the shop's opening
    opening = []
    d.post("swap_opening_start", game.ground_free(d.f))
    for _ in range(80):
        yield from d.idle(30)
        if d.f.text and (not opening or d.f.text != opening[-1]):
            opening.append(d.f.text)
        if opening and game.ground_free(d.f):
            break
        yield from d.press("A", 4, 30)
    d.post("swap_opening", opening)
    yield from ch3_settle(d)
    d.post("swap_after", game.hero_tile(d.f))
    yield from ch3_goto(d, 28.5, None)
    yield from ch3_goto(d, None, 31)
    yield from d.hold("UP", 8)
    d.post("swap_at", (game.hero_tile(d.f), game.map_name(d.f), run.data.get("swap_b2f")))
    yield from d.press("A", 4, 40)
    seen = []
    for _ in range(60):                        # every menu's first choice
        yield from d.idle(30)
        if d.f.text and (not seen or d.f.text != seen[-1]):
            seen.append(d.f.text)
            d.post(f"swap_box{len(seen)}")
        if any("Anything else" in x.replace("\n", " ") for x in seen):
            break
        yield from d.press("A", 4, 20 if len(seen) < 1 else 100)
        if any("cost ya" in x.replace("\n", " ") for x in seen) and not run.data.get("swap_screened"):   # "Swap": the screen of rewards
            run.data["swap_screened"] = True
            yield from d.idle(30)
            d.post("swap_screen")
    d.post("swap_boxes", seen)
    d.post("swap_done")
    yield from d.idle(60)


def ch11desert(run):
    """(14, 2) at the crossroads (DEBUG_BOOT_EVENT=SKY_CH11_START
    DEBUG_BOOT_SCENARIO=14,2): east, "Northern Desert" (the list's cursor starts on it):
    EVENT_M13_04 (m13a0401) into the dungeon at (14, 4). Posts "ch11_cross",
    "ch11_dungeon"."""
    d = D(run)
    game = run.game
    not_free = lambda f: not game.ground_free(f)  # noqa: E731
    yield from d.mash_until(lambda f: game.map_name(f) in CROSSROADS and game.ground_free(f))
    yield from ch3_settle(d)
    d.post("ch11_cross", (game.scenario(d.f), game.map_name(d.f)))
    yield from ch3_goto(d, None, 24.5)
    yield from ch3_walk(d, "RIGHT", 400, not_free)
    yield from ch3_story(d, lambda f: game.in_dungeon(f), free_frames=None, limit=20000)
    yield from d.mash_until(lambda f: game.in_dungeon(f) and game.input_waits(f) > 0)
    d.post("ch11_dungeon", (game.scenario(d.f), game.dungeon_location(d.f)))
    yield from d.idle(120)
    # the debug menu's R+B clear: on as a real clear (EVENT_M13_07: m13a0701 at the
    # desert's end, the report, dinner, the night, the morning)
    yield from d.press("R+B", 4, 30)
    maps = []
    run.data["ch11_desert_rb_maps"] = maps

    def to_morning(f):
        m = None if game.in_dungeon(f) else game.map_name(f)
        if m and m.startswith("MAP_SKY") and (not maps or maps[-1] != m):
            maps.append(m)
        return bool(maps) and game.ground_free(f)
    yield from ch3_story(d, to_morning, free_frames=None, limit=40000)
    d.post("ch11_desert_rb", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(60)


def ch11end(run):
    """Northern Desert cleared at (14, 4) (DEBUG_BOOT_EVENT=SKY_CH11_START
    DEBUG_BOOT_SCENARIO=14,5): EVENT_M13_07 (the desert's end, (14, 5); the
    report, dinner, the night) to the morning; out of the crew room:
    EVENT_M13_09 (the plan, the vision, (14, 6)) to the free roam on B2F. Posts
    "ch11_morning", "ch11_b2f"."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: game.map_name(f) == "MAP_SKY_GUILD_CREW_ROOM_CH3" and game.ground_free(f))
    d.post("ch11_morning", (game.scenario(d.f), game.map_name(d.f)))
    yield from _leave_crew_room(d)
    yield from _story_to(d, "MAP_SKY_GUILD_B2F_CH3")
    d.post("ch11_b2f", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(60)


def ch11quick(run):
    """(14, 6) at the crossroads (DEBUG_BOOT_EVENT=SKY_CH11_START
    DEBUG_BOOT_SCENARIO=14,6): east, "Quicksand Cave" (the list's cursor starts on it):
    EVENT_M14_01 (m14a0101, (15, 1); m05d0334; m14a0112; m14a0103) into Quicksand
    Cave; then the debug menu's R+B clear (runtime option rb_complete_dungeon):
    out to the rest stop's free roam, as a real clear. Posts "ch11_quick_cross",
    "ch11_quick_dungeon", "ch11_quick_rb" (the scenario and the map)."""
    d = D(run)
    game = run.game
    not_free = lambda f: not game.ground_free(f)  # noqa: E731
    yield from d.mash_until(lambda f: game.map_name(f) in CROSSROADS and game.ground_free(f))
    yield from ch3_settle(d)
    d.post("ch11_quick_cross", (game.scenario(d.f), game.map_name(d.f)))
    yield from ch3_goto(d, None, 24.5)
    yield from ch3_walk(d, "RIGHT", 400, not_free)
    yield from ch3_story(d, lambda f: game.in_dungeon(f), free_frames=None, limit=30000)
    yield from d.mash_until(lambda f: game.in_dungeon(f) and game.input_waits(f) > 0)
    d.post("ch11_quick_dungeon", (game.scenario(d.f), game.dungeon_location(d.f)))
    yield from d.idle(120)
    yield from d.press("R+B", 4, 30)
    # the first free roam out of the dungeon (the rest stop; the day's end
    # would be the crew room)
    yield from ch3_story(d, lambda f: not game.in_dungeon(f) and game.ground_free(f)
                         and (game.map_name(f) or "").startswith("MAP_SKY"), free_frames=None, limit=20000)
    d.post("ch11_quick_rb", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(60)


def ch11rest(run):
    """Quicksand Pit's rest stop at (15, 2) (DEBUG_BOOT_EVENT=SKY_CH11_START
    DEBUG_BOOT_SCENARIO=15,2): the free roam (the screen's colours), the way on
    (m14a0501: "Yes") into Quicksand Pit. Posts "ch11_rest_free", "ch11_rest_dungeon"."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: game.map_name(f) == "MAP_SKY_QUICKSAND_REST_STOP_CH3" and game.ground_free(f))
    yield from ch3_settle(d)
    d.post("ch11_rest_free", (game.scenario(d.f), game.map_name(d.f),
                              len({tuple(p) for row in d.f.fb[::8, ::8] for p in row})))
    yield from _camp_way_on(d, 26, 13)   # left of the rock (29.5, 29), then up
    d.post("ch11_rest_dungeon", (game.scenario(d.f), game.dungeon_location(d.f)))
    yield from d.idle(60)
    # the debug menu's R+B clear: on as a real clear (EVENT_M14_06: m14a0601 into Underground Lake)
    yield from d.press("R+B", 4, 30)
    maps = []
    run.data["ch11_rest_rb_maps"] = maps

    def out_and_in(f):
        m = None if game.in_dungeon(f) else game.map_name(f)
        if m and m.startswith("MAP_SKY") and (not maps or maps[-1] != m):
            maps.append(m)
        return bool(maps) and game.in_dungeon(f) and game.input_waits(f) > 0
    yield from ch3_story(d, out_and_in, free_frames=None, limit=20000)
    d.post("ch11_rest_rb", (game.scenario(d.f), game.dungeon_location(d.f)))
    yield from d.idle(60)


def ch11lake(run):
    """Quicksand Pit cleared at (15, 2) (DEBUG_BOOT_EVENT=SKY_CH11_START
    DEBUG_BOOT_SCENARIO=15,3): EVENT_M14_06 (m14a0601: Mesprit, (15, 3)) into
    Underground Lake; the fight (as `_walk_run`); EVENT_M14_08_09 up to its save
    (m14a0801 .. m14a0804, the world map); reset and Continue: chapter 12's card,
    the vision, the plan, (15, 4) to the free roam on B2F. Posts "ch11_lake",
    "ch11_lake_left", "ch11_saved", "ch11_continued", "ch12_b2f"."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: game.in_dungeon(f) and game.dungeon_location(f)[1] >= 1
                            and game.input_waits(f) > 0)
    d.post("ch11_lake", (game.scenario(d.f), game.dungeon_location(d.f)))
    yield from _walk_run(d, "ch11lake_")
    d.post("ch11_lake_left")
    yield from d.mash_until(lambda f: game.print_state(f) in PRINT_WAITING and "adventure has been saved" in (f.text or ""))
    d.post("ch11_saved", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(120)
    yield from d.reset_and_continue("ch11_continued", lambda f: game.map_name(f) == "MAP_SKY_GUILD_B2F_CH12")
    yield from d.mash_until(lambda f: game.map_name(f) == "MAP_SKY_GUILD_B2F_CH3" and game.ground_free(f))
    d.post("ch12_b2f", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(60)

def ch12cave(run):
    """(15, 4) at the crossroads (DEBUG_BOOT_EVENT=SKY_CH12_START
    DEBUG_BOOT_SCENARIO=15,4): east, "Crystal Cave" (the list's cursor starts on it):
    EVENT_M15_01 (m15a0101, (16, 1)) into Crystal Cave. Posts "ch12_cave_dungeon"."""
    d = D(run)
    game = run.game
    not_free = lambda f: not game.ground_free(f)  # noqa: E731
    yield from d.mash_until(lambda f: game.map_name(f) in CROSSROADS and game.ground_free(f))
    yield from ch3_settle(d)
    yield from ch3_goto(d, None, 24.5)
    yield from ch3_walk(d, "RIGHT", 400, not_free)
    yield from ch3_story(d, lambda f: game.in_dungeon(f), free_frames=None, limit=30000)
    yield from d.mash_until(lambda f: game.in_dungeon(f) and game.input_waits(f) > 0)
    d.post("ch12_cave_dungeon", (game.scenario(d.f), game.dungeon_location(d.f)))
    yield from d.idle(120)


# the crystal room's crystals (EoS D16P31A; gs193 group 33): where to stand below each
CRYSTAL_SPOTS = [(28.5, 31.5), (37.5, 21.5), (46.5, 31.5)]


def _touch_crystal(d, c):
    """Below crystal c (0-2), facing up: A, then on until free roam again."""
    game = d.run.game
    x, y = CRYSTAL_SPOTS[c]
    yield from ch3_goto(d, None, 36)
    yield from ch3_goto(d, x, None)
    yield from ch3_goto(d, None, y)
    yield from d.hold("UP", 8)
    yield from d.press("A", 4, 30)
    yield from ch3_story(d, lambda f: game.in_dungeon(f), free_frames=45)


def ch12crystals(run):
    """The crystal room at (16, 2) (DEBUG_BOOT_EVENT=SKY_CH12_START
    DEBUG_BOOT_SCENARIO=16,2: EoS's colours green, orange, red): the partner's
    talk (m15a0501, the hint), then the crystals touched to blue (4, 2 and 5
    touches): EVENT_M15_06 (m15a0601, m15a0602, m15b0603) into Crystal
    Crossing. Posts "ch12_room", "ch12_hint", "ch12_touch", "ch12_crossing_dungeon"."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: game.map_name(f) == "MAP_SKY_CRYSTAL_CAVE_DEPTHS" and game.ground_free(f))
    yield from ch3_settle(d)
    d.post("ch12_room", (game.scenario(d.f), game.map_name(d.f), game.hero_tile(d.f),
                         len({tuple(p) for row in d.f.fb[::8, ::8] for p in row})))
    # the partner, behind: a few steps up (the partner follows), then face down, A
    yield from d.hold("UP", 40)
    yield from d.idle(30)
    yield from d.hold("DOWN", 2)
    yield from d.press("A", 4, 30)
    f = yield from d.mash_until(lambda f: "three crystals" in (f.text or "") or d.n > 8000)
    d.post("ch12_hint", f.text)
    yield from ch3_settle(d)
    for c, n in ((0, 4), (1, 2), (2, 5)):
        for _ in range(n):
            yield from _touch_crystal(d, c)
            d.post("ch12_touch", (c, game.map_name(d.f)))
            if game.in_dungeon(d.f):
                break
    yield from d.mash_until(lambda f: game.in_dungeon(f) and game.input_waits(f) > 0)
    d.post("ch12_crossing_dungeon", (game.scenario(d.f), game.dungeon_location(d.f)))
    yield from d.idle(120)


def ch12lake(run):
    """Crystal Crossing cleared (DEBUG_BOOT_EVENT=SKY_CH12_START
    DEBUG_BOOT_SCENARIO=16,3): EVENT_M15_09 (m15b0901 .. m15b0909: to Crystal
    Lake, Azelf, Grovyle) into Crystal Lake; the fight (as `_walk_run`); EVENT_M15_10_12
    (m15b1001, the world map) to its save; reset and Continue: the crew room
    (m15b1101), B2F (m15b1201: (17, 0)), then chapter 13's card (m16a0101).
    Posts "ch12_lake", "ch12_lake_left", "ch12_saved", "ch12_continued",
    "ch12_chapter13"."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: game.in_dungeon(f) and game.dungeon_location(f)[1] >= 1
                            and game.input_waits(f) > 0)
    d.post("ch12_lake", (game.scenario(d.f), game.dungeon_location(d.f)))
    yield from _walk_run(d, "ch12lake_")
    d.post("ch12_lake_left")
    yield from d.mash_until(lambda f: game.print_state(f) in PRINT_WAITING and "adventure has been saved" in (f.text or ""))
    d.post("ch12_saved", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(120)
    yield from d.reset_and_continue("ch12_continued", lambda f: game.map_name(f) == "MAP_SKY_GUILD_CREW_ROOM_CH12")
    yield from d.mash_until(lambda f: game.map_name(f) == "MAP_SKY_CROSSROADS_CH13")
    yield from d.idle(5)
    d.post("ch12_chapter13", game.scenario(d.f))
    yield from d.idle(60)


def ch13(run):
    """Chapter 13's start (DEBUG_BOOT_EVENT=SKY_CH13_START
    DEBUG_BOOT_SCENARIO=17,0): EVENT_M16_01 to the free roam on B2F at
    (17, 1); also the night (SKY_CH13_NIGHT_EVENT at (17, 1)) to the free roam
    at (17, 3). Posts "ch13_b2f"."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: game.map_name(f) == "MAP_SKY_GUILD_B2F_CH3" and game.ground_free(f))
    d.post("ch13_b2f", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(60)


def ch13capture(run):
    """(17, 3)'s day end (DEBUG_BOOT_EVENT=SKY_CH13_CAPTURE_EVENT
    DEBUG_BOOT_SCENARIO=17,3): dinner, the night, the morning, Grovyle's
    capture, then chapter 14's card (m17a0101). Posts "ch13_chapter14"."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: game.map_name(f) == "MAP_SKY_FUTURE_VIEW_CH14")
    yield from d.idle(5)
    d.post("ch13_chapter14", game.scenario(d.f))
    yield from d.idle(60)


def ch14(run):
    """Chapter 14's start (DEBUG_BOOT_EVENT=SKY_CH14_START
    DEBUG_BOOT_SCENARIO=18,0): EVENT_M17_01 to the jail's free roam (18, 1);
    the doors (m17a0201), the Sableye and the stockade to the save (18, 2);
    reset and Continue: the way out. Posts "ch14_jail", "ch14_saved",
    "ch14_continued"."""
    d = D(run)
    game = run.game
    not_free = lambda f: not game.ground_free(f)  # noqa: E731
    yield from d.mash_until(lambda f: game.map_name(f) == "MAP_SKY_FUTURE_JAIL" and game.ground_free(f))
    yield from ch3_settle(d)
    d.post("ch14_jail", (game.scenario(d.f), game.map_name(d.f)))
    yield from ch3_goto(d, 31.5, None)
    yield from ch3_walk(d, "UP", 400, not_free)
    d.post("ch14_doors", game.hero_tile(d.f))
    # "What can you do right now?": the third answer, "Attack!" (the others ask again)
    yield from d.mash_until(lambda f: "what to do" in (f.text or ""))
    yield from d.idle(60)
    for _ in range(2):
        yield from d.press("DOWN", 4, 12)
    yield from d.press("A", 4, 30)
    yield from d.mash_until(lambda f: game.print_state(f) in PRINT_WAITING and "adventure has been saved" in (f.text or ""))
    d.post("ch14_saved", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(120)
    yield from d.reset_and_continue("ch14_continued", lambda f: game.map_name(f) == "MAP_SKY_STOCKADE_EXIT")
    yield from d.idle(60)


STORED = ((497, 9), (504, 3), (505, 4), (632, 15))     # lookalikes; the rest of EoS's items


def ch14way(run):
    """The way out (DEBUG_BOOT_EVENT=SKY_CH14_AFTER_SAVE_EVENT
    DEBUG_BOOT_SCENARIO=18,2): EVENT_M17_03_05 after its save to the free roam
    at Chasm Cave's way in (18, 3); a save at the Kangaskhan Rock, reset and
    Continue (by the rock); the way on: "Not yet...", then "All set!": the
    demo's end, its note, the free roam at the crossroads. Posts
    "ch14_way_in", "ch14_rock_saved", "ch14_rock_continued", "ch14_not_yet",
    "ch14_demo_end", "ch14_demo_note", "ch14_after_demo"."""
    d = D(run)
    game = run.game
    not_free = lambda f: not game.ground_free(f)  # noqa: E731
    asks = lambda text: lambda f: text in (f.text or "")  # noqa: E731
    way_in = lambda f: game.map_name(f) == "MAP_SKY_CHASM_CAVE_WAY_IN" and game.ground_free(f)  # noqa: E731
    yield from d.mash_until(way_in)
    yield from ch3_settle(d)
    d.post("ch14_way_in", (game.scenario(d.f), game.map_name(d.f)))
    # storage past the team inventory's save chunk (SaveSkyStorage), checked
    # after the Continue below
    inv = d.f.u32(run.syms["gTeamInventoryRef"])
    for item, count in STORED:
        run.emu.write(inv + 0xC0 + item, bytes([count]))
    yield from ch3_goto(d, None, 24.5)
    yield from ch3_goto(d, 54.5, None)
    yield from ch3_walk(d, "UP", 60, not_free)
    yield from d.press("A", 4, 40)
    yield from d.press("DOWN", 4, 12)
    yield from d.press("A", 4, 40)
    yield from d.mash_until(asks("adventure has been saved"))
    d.post("ch14_rock_saved", game.scenario(d.f))
    yield from d.idle(120)
    yield from d.reset_and_continue("ch14_rock_continued", way_in)
    yield from ch3_settle(d)
    inv = d.f.u32(run.syms["gTeamInventoryRef"])
    d.post("ch14_storage", [(item, d.f.u8(inv + 0xC0 + item)) for item, _ in STORED])
    yield from ch3_goto(d, None, 24.5)
    yield from ch3_goto(d, 48.5, None)
    yield from ch3_walk(d, "UP", 400, asks("Are you ready"))
    yield from d.idle(60)
    yield from d.press("DOWN", 4, 12)
    yield from d.press("A", 4, 40)
    yield from d.mash_until(asks("before\nthose Sableye"))
    yield from d.mash_until(lambda f: way_in(f) and game.print_state(f) == 0)
    yield from d.idle(30)
    d.post("ch14_not_yet", (game.scenario(d.f), game.hero_tile(d.f)))
    yield from ch3_goto(d, None, 21)
    yield from ch3_walk(d, "UP", 400, not_free)
    yield from _ch14_on_floor(d, "ch14_cave")


def _ch14_on_floor(d, name):
    """On the dungeon's floor with control: posts name (the scenario, the place)."""
    game = d.run.game
    yield from ch3_story(d, lambda f: game.in_dungeon(f) and game.dungeon_location(f)[1] >= 1
                         and game.input_waits(f) > 0, free_frames=None, limit=30000)
    d.post(name, (game.scenario(d.f), game.dungeon_location(d.f)))
    yield from d.idle(120)


def _ch14_way_in(d, name, map_name):
    """The free roam on map_name: posts name."""
    game = d.run.game
    yield from _story_to(d, map_name, limit=60000)
    yield from ch3_settle(d)
    d.post(name, (game.scenario(d.f), game.map_name(d.f)))


def ch14cave(run):
    """Fainted in Chasm Cave (DEBUG_BOOT_EVENT=SKY_CH14_GETOUT_EVENT
    DEBUG_BOOT_SCENARIO=18,4): m17a0701 to the cave's way in, and on through
    chapter 14's dungeons by their free roams' ways on and the debug menu's R+B
    clear; Spiritomb is fought; m18b1301's save; reset and Continue: chapter
    15's start. Posts "ch14c_fainted", "ch14c_chasm", "ch14c_dark_way",
    "ch14c_dark", "ch14c_ruin_way", "ch14c_ruin", "ch14c_hall", "ch14c_pit",
    "ch14c_spiritomb", "ch14c_saved", "ch14c_chapter15"."""
    d = D(run)
    game = run.game
    not_free = lambda f: not game.ground_free(f)  # noqa: E731
    asks = lambda text: lambda f: text in (f.text or "")  # noqa: E731
    yield from _ch14_way_in(d, "ch14c_fainted", "MAP_SKY_CHASM_CAVE_WAY_IN")
    yield from ch3_goto(d, 48.5, 21)
    yield from ch3_walk(d, "UP", 400, not_free)
    yield from _ch14_on_floor(d, "ch14c_chasm")
    yield from d.press("R+B", 4, 30)
    yield from _ch14_way_in(d, "ch14c_dark_way", "MAP_SKY_DARK_HILL_WAY_IN")
    yield from ch3_goto(d, None, 25.5)
    yield from ch3_walk(d, "RIGHT", 900, not_free)
    yield from _ch14_on_floor(d, "ch14c_dark")
    yield from d.press("R+B", 4, 30)
    yield from _ch14_way_in(d, "ch14c_ruin_way", "MAP_SKY_SEALED_RUIN_WAY_IN")
    yield from ch3_goto(d, 46, None)
    yield from ch3_walk(d, "UP", 400, not_free)
    yield from _ch14_on_floor(d, "ch14c_ruin")
    yield from d.press("R+B", 4, 30)
    yield from _ch14_way_in(d, "ch14c_hall", "MAP_SKY_SEALED_RUIN_HALL")
    yield from ch3_goto(d, 25, None)     # round the rock
    yield from ch3_walk(d, "UP", 600, not_free)
    yield from _ch14_on_floor(d, "ch14c_pit")
    yield from d.press("R+B", 4, 30)
    yield from ch3_story(d, lambda f: game.in_dungeon(f) is False, free_frames=None, limit=3000)
    yield from _ch14_on_floor(d, "ch14c_spiritomb")
    yield from _walk_run(d, "ch14c_fight_")
    yield from d.mash_until(lambda f: game.print_state(f) in PRINT_WAITING and "adventure has been saved" in (f.text or ""))
    d.post("ch14c_saved", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(120)
    yield from d.reset_and_continue("ch14c_continued", lambda f: game.map_name(f) == "MAP_SKY_FUTURE_HIDEOUT")
    d.post("ch14c_chapter15", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(60)


def _ch15_dungeon(d, name):
    """On floor 1 with control: posts name (the scenario, the dungeon's place)."""
    game = d.run.game
    yield from ch3_story(d, lambda f: game.in_dungeon(f) and game.dungeon_location(f)[1] >= 1
                         and game.input_waits(f) > 0, free_frames=None, limit=30000)
    d.post(name, (game.scenario(d.f), game.dungeon_location(d.f)))
    yield from d.idle(120)


def _ch15_way_on(d, x, y, line):   # (chapter 16 too)
    """A way in's way on, up to (x, y)'s area: "No" (line: the answer's words) gives control
    back, then "Yes"."""
    game = d.run.game
    not_free = lambda f: not game.ground_free(f)  # noqa: E731
    asks = lambda text: lambda f: text in (f.text or "").replace("\n", " ")  # noqa: E731
    yield from ch3_goto(d, x, None)
    yield from ch3_walk(d, "UP", 500, not_free)
    yield from d.mash_until(lambda f: game.print_state(f) == 4)
    yield from d.idle(30)
    yield from d.press("DOWN", 4, 12)
    yield from d.press("A", 4, 40)
    yield from d.mash_until(asks(line))
    for _ in range(600):   # past the reply's box
        if game.ground_free(d.f) and game.print_state(d.f) == 0:
            break
        yield from d.press("A", 4, 16)
    yield from d.idle(30)
    d.post("ch15_no", (game.scenario(d.f), game.hero_tile(d.f)))
    yield from ch3_goto(d, None, y)
    yield from ch3_walk(d, "UP", 400, not_free)


def ch15(run):
    """Chapter 15's start (DEBUG_BOOT_EVENT=SKY_CH15_START
    DEBUG_BOOT_SCENARIO=20,0): the card, the hideout, the cliffs to Dusk
    Forest's way in (20, 1); a save at the Kangaskhan Rock, reset and Continue;
    the way on into Dusk Forest (20, 2); the debug menu's R+B clear: Celebi,
    Deep Dusk Forest's way in (20, 3). Posts "ch15_way_in", "ch15_rock_saved",
    "ch15_rock_continued", "ch15_no", "ch15_dusk", "ch15_deep_way_in"."""
    d = D(run)
    game = run.game
    not_free = lambda f: not game.ground_free(f)  # noqa: E731
    asks = lambda text: lambda f: text in (f.text or "")  # noqa: E731
    way_in = lambda f: game.map_name(f) == "MAP_SKY_DUSK_FOREST_WAY_IN" and game.ground_free(f)  # noqa: E731
    yield from d.mash_until(way_in)
    yield from ch3_settle(d)
    d.post("ch15_way_in", (game.scenario(d.f), game.map_name(d.f)))
    yield from ch3_goto(d, None, 33)
    yield from ch3_goto(d, 29, None)
    yield from ch3_walk(d, "UP", 60, not_free)
    yield from d.press("A", 4, 40)
    yield from d.press("DOWN", 4, 12)
    yield from d.press("A", 4, 40)
    yield from d.mash_until(asks("adventure has been saved"))
    d.post("ch15_rock_saved", game.scenario(d.f))
    yield from d.idle(120)
    yield from d.reset_and_continue("ch15_rock_continued", way_in)
    yield from ch3_settle(d)
    yield from _ch15_way_on(d, 32, 18, "when you")
    yield from _ch15_dungeon(d, "ch15_dusk")
    yield from d.press("R+B", 4, 30)
    yield from _story_to(d, "MAP_SKY_DEEP_DUSK_FOREST_WAY_IN")
    d.post("ch15_deep_way_in", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(60)


def ch15faint(run):
    """Fainted in Dusk Forest (DEBUG_BOOT_EVENT=SKY_CH15_START
    DEBUG_BOOT_SCENARIO=20,1): EVENT_M19_05 to the way in's free roam (20, 2),
    the way on straight into Dusk Forest. Posts "ch15_fainted", "ch15_dusk"."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: game.map_name(f) == "MAP_SKY_DUSK_FOREST_WAY_IN" and game.ground_free(f))
    yield from ch3_settle(d)
    d.post("ch15_fainted", (game.scenario(d.f), game.map_name(d.f)))
    yield from _ch15_way_on(d, 32, 18, "when you")
    yield from _ch15_dungeon(d, "ch15_dusk")


def ch15deep(run):
    """Fainted in Deep Dusk Forest (DEBUG_BOOT_EVENT=SKY_CH15_START
    DEBUG_BOOT_SCENARIO=20,3): EVENT_M19_09 to the way in's free roam (20, 4);
    the way on into Deep Dusk Forest; the debug menu's R+B clear: EVENT_M19_10
    (the Passage of Time) to m19b1014's save (21, 0); reset and Continue: the
    demo's end, its note, the free roam at the crossroads. Posts
    "ch15_deep_fainted", "ch15_no", "ch15_deep", "ch15_saved", "ch15_demo_end",
    "ch15_demo_note", "ch15_after_demo"."""
    d = D(run)
    game = run.game
    asks = lambda text: lambda f: text in (f.text or "")  # noqa: E731
    yield from d.mash_until(lambda f: game.map_name(f) == "MAP_SKY_DEEP_DUSK_FOREST_WAY_IN" and game.ground_free(f))
    yield from ch3_settle(d)
    d.post("ch15_deep_fainted", (game.scenario(d.f), game.map_name(d.f)))
    yield from _ch15_way_on(d, 30, 30, "when you")
    yield from _ch15_dungeon(d, "ch15_deep")
    yield from d.press("R+B", 4, 30)
    yield from ch3_story(d, asks("adventure has been saved"), free_frames=None, limit=60000)
    d.post("ch15_saved", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(120)
    yield from d.reset_and_continue("ch15_continued", lambda f: game.map_name(f) == "MAP_SKY_BEACH_CH16")
    d.post("ch15_chapter16", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(60)


def ch16(run):
    """Chapter 16's start (DEBUG_BOOT_EVENT=SKY_CH16_START
    DEBUG_BOOT_SCENARIO=21,0): the card and its save (21, 1), reset and Continue;
    the bluff to its save (m20a0207), reset and Continue; on to Brine Cave's way
    in; a save at the Kangaskhan Rock, reset and Continue; the way on ("No", then
    "Yes") into Brine Cave (21, 2); the debug menu's R+B clear: m20a0701 ..
    m20a0901's save (22, 0); reset and Continue: chapter 17. Posts
    "ch16_card_saved", "ch16_card_continued", "ch16_bluff_saved",
    "ch16_bluff_continued", "ch16_way_in", "ch16_rock_saved",
    "ch16_rock_continued", "ch15_no", "ch16_dungeon", "ch16_saved",
    "ch16_chapter17", "ch16_next"."""
    d = D(run)
    game = run.game
    not_free = lambda f: not game.ground_free(f)  # noqa: E731
    asks = lambda text: lambda f: text in (f.text or "")  # noqa: E731
    saved = asks("adventure has been saved")
    on = lambda name: lambda f: game.map_name(f) == name  # noqa: E731
    way_in = lambda f: game.map_name(f) == "MAP_SKY_BRINE_CAVE_WAY_IN" and game.ground_free(f)  # noqa: E731
    for name, after in (("card", "MAP_SKY_BLUFF_VIEW_CH16"), ("bluff", "MAP_SKY_BLUFF_INSIDE_NIGHT")):
        # (the last save's "has been saved" is still in the text buffer: the question first)
        yield from ch3_story(d, asks("Would you like to save"), free_frames=None, limit=60000)
        yield from ch3_story(d, saved, free_frames=None, limit=2000)
        d.post(f"ch16_{name}_saved", (game.scenario(d.f), game.map_name(d.f)))
        yield from d.idle(120)
        yield from d.reset_and_continue(f"ch16_{name}_continued", on(after))
    yield from ch3_story(d, way_in, free_frames=None, limit=90000)
    yield from ch3_settle(d)
    d.post("ch16_way_in", (game.scenario(d.f), game.map_name(d.f)))
    yield from ch3_goto(d, None, 32)
    yield from ch3_goto(d, 44, None)
    yield from ch3_walk(d, "UP", 60, not_free)
    yield from d.press("A", 4, 40)
    yield from d.press("DOWN", 4, 12)
    yield from d.press("A", 4, 40)
    yield from d.mash_until(lambda f: not saved(f))
    yield from d.mash_until(saved)
    d.post("ch16_rock_saved", game.scenario(d.f))
    yield from d.idle(120)
    yield from d.reset_and_continue("ch16_rock_continued", way_in)
    yield from ch3_settle(d)
    yield from ch3_goto(d, None, 31.5)   # (below the rock before the walk west)
    yield from ch3_goto(d, 29, None)
    yield from _ch15_way_on(d, 29, 18, "when you")
    yield from _ch15_dungeon(d, "ch16_dungeon")
    yield from d.press("R+B", 4, 30)
    yield from _story_to(d, "MAP_SKY_BRINE_CAVE_DEPTHS")
    # m20a0901's choice: "Treasure Town" asks again, so the second one, the guild
    yield from ch3_story(d, lambda f: game.print_state(f) == 4 and "Hm? What is it" in (f.text or ""),
                         free_frames=None, limit=90000)
    yield from d.idle(30)
    yield from d.press("DOWN", 4, 12)
    yield from d.press("A", 4, 40)
    yield from ch3_story(d, asks("Would you like to save"), free_frames=None, limit=90000)
    yield from ch3_story(d, saved, free_frames=None, limit=2000)
    d.post("ch16_saved", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(120)
    yield from d.reset_and_continue("ch16_chapter17", on("MAP_SKY_GUILD_ENTRANCE_CH17"))
    d.post("ch16_next", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(60)


def ch16faint(run):
    """Fainted in Brine Cave (DEBUG_BOOT_EVENT=SKY_CH16_START
    DEBUG_BOOT_SCENARIO=21,2): m20a0601 to the way in's free roam, the way on
    straight into Brine Cave. Posts "ch16_fainted", "ch16_dungeon"."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: game.map_name(f) == "MAP_SKY_BRINE_CAVE_WAY_IN" and game.ground_free(f))
    yield from ch3_settle(d)
    d.post("ch16_fainted", (game.scenario(d.f), game.map_name(d.f)))
    yield from _ch15_way_on(d, 29, 18, "when you")
    yield from _ch15_dungeon(d, "ch16_dungeon")


def ch18cave(run):
    """Chapter 18's Brine Cave expedition (DEBUG_BOOT_EVENT=SKY_CH18_CAVE
    DEBUG_BOOT_SCENARIO=24,0): m23a0101, 0201 into Brine Cave; cleared (R+B): the
    stop before Lower Brine Cave ("No", then "Yes"); cleared: into the pit;
    cleared: the carving and Lapras, then chapter 19's card at the guild gate.
    Posts "ch18_cave", "ch18_stop", "ch18_lower", "ch18_pit", "ch18_pit_art",
    "ch18_saved", "ch18_demo_note", "ch18_after_demo"."""
    d = D(run)
    game = run.game
    stop = lambda f: game.map_name(f) == "MAP_SKY_LOWER_BRINE_STOP" and game.ground_free(f)  # noqa: E731
    not_free = lambda f: not game.ground_free(f)  # noqa: E731
    asks = lambda text: lambda f: text in (f.text or "").replace("\n", " ")  # noqa: E731
    yield from _ch15_dungeon(d, "ch18_cave")
    yield from d.press("R+B", 4, 30)
    yield from ch3_story(d, stop, free_frames=None, limit=90000)
    yield from ch3_settle(d)
    d.post("ch18_stop", (game.scenario(d.f), game.map_name(d.f)))
    yield from ch3_goto(d, 33, None)   # (round the rock)
    yield from ch3_goto(d, None, 20)
    yield from ch3_goto(d, 28.5, None)
    yield from ch3_walk(d, "UP", 500, not_free)
    yield from d.mash_until(asks("Would you like to go on"))
    yield from d.idle(60)
    yield from d.press("DOWN", 4, 12)
    yield from d.press("A", 4, 60)
    yield from ch3_story(d, stop, free_frames=None, limit=3000)
    yield from ch3_settle(d)
    yield from ch3_goto(d, 33, None)
    yield from ch3_goto(d, None, 20)
    yield from ch3_goto(d, 28.5, None)
    yield from ch3_walk(d, "UP", 500, not_free)
    yield from _ch15_dungeon(d, "ch18_lower")
    yield from d.press("R+B", 4, 30)
    # (the pit's way: no floor to count before the fight)
    yield from ch3_story(d, lambda f: game.in_dungeon(f) and game.dungeon_location(f)[0] == 40
                         and game.input_waits(f) > 0, free_frames=None, limit=150000)
    d.post("ch18_pit", (game.scenario(d.f), game.dungeon_location(d.f)))
    yield from d.idle(120)
    # the fight draws the Pit's own background (dungeon_bg7), not another boss room's
    d.post("ch18_pit_art", d.f.emu.read(0x06008000, 4096) == unpacked(d.f.emu, game.syms, "sBrinePitBgTiles")[:4096])
    yield from d.press("R+B", 4, 30)
    # the carving and Lapras (m23a0901 .. 1008), then chapter 19's card
    yield from ch3_story(d, lambda f: game.map_name(f) == "MAP_SKY_GUILD_ENTRANCE_NIGHT_CH19",
                         free_frames=None, limit=200000)
    d.post("ch18_saved", (game.scenario(d.f), game.map_name(d.f)))
    d.post("ch18_demo_note", game.map_name(d.f))
    yield from d.idle(120)
    d.post("ch18_after_demo", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(60)


def ch19_start(run):
    """Chapter 19's start (DEBUG_BOOT_EVENT=SKY_CH19_START
    DEBUG_BOOT_SCENARIO=25,0): the guild farewell, the sea crossing views,
    ashore on the Hidden Land (m24a0301). Posts "ch19_shore"."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: (game.map_name(f) or "").startswith("MAP_SKY"))
    yield from ch3_story(d, lambda f: game.map_name(f) == "MAP_SKY_HIDDEN_LAND",
                         free_frames=None, limit=400000)
    d.post("ch19_shore", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(60)


def ch21_start(run):
    """Chapter 21's start (DEBUG_BOOT_EVENT=SKY_CH21_START
    DEBUG_BOOT_SCENARIO=27,0): the whole ending to the demo end's save, then
    (reset/Continue logic aside) the crossroads free roam it drops into.
    Posts "ch21_demo_note", "ch21_after_demo"."""
    d = D(run)
    game = run.game
    asks = lambda text: lambda f: text in (f.text or "").replace("\n", " ")  # noqa: E731
    yield from d.mash_until(lambda f: (game.map_name(f) or "").startswith("MAP_SKY"))
    yield from ch3_story(d, asks("demo ends here"), free_frames=None, limit=500000)
    yield from d.mash_until(asks("no new events"))
    d.post("ch21_demo_note", d.f.text)
    yield from d.mash_until(lambda f: game.map_name(f) in CROSSROADS and game.ground_free(f))
    d.post("ch21_after_demo", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(60)
    # a Continue after the ending: the graduation exam
    yield from d.reset_and_continue("ch21_continued",
                                    lambda f: game.map_name(f) == "MAP_SKY_MYSTIFYING_FOREST")
    yield from d.idle(30)


def ch20_start(run):
    """Chapter 20's start (DEBUG_BOOT_EVENT=SKY_CH20_START
    DEBUG_BOOT_SCENARIO=26,0): the summit confrontation, the card, the climb
    pictures, ashore on the Rainbow Stoneship (m25a0501) and its free roam.
    Posts "ch20_stoneship"."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: (game.map_name(f) or "").startswith("MAP_SKY"))
    yield from ch3_story(d, lambda f: game.map_name(f) == "MAP_SKY_RAINBOW_STONESHIP" and game.ground_free(f),
                         free_frames=None, limit=400000)
    yield from ch3_settle(d)
    d.post("ch20_stoneship", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(60)


def ch20_tower(run):
    """EoS 41 cleared (DEBUG_BOOT_EVENT=SKY_CH20_GETOUT_EVENT
    DEBUG_BOOT_SCENARIO=26,3): the arrival (m25a0801) and the approach's free
    roam. Posts "ch20_arrival"."""
    d = D(run)
    game = run.game
    yield from ch3_story(d, lambda f: game.map_name(f) == "MAP_SKY_TEMPORAL_APPROACH" and game.ground_free(f),
                         free_frames=None, limit=150000)
    yield from ch3_settle(d)
    d.post("ch20_arrival", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(60)


def ch20_faint(run):
    """Beaten back out of EoS 41 (DEBUG_BOOT_EVENT=SKY_CH20_GETOUT_EVENT
    DEBUG_BOOT_SCENARIO=26,2): m25a0701 to the Stoneship's free roam.
    Posts "ch20_beaten"."""
    d = D(run)
    game = run.game
    yield from ch3_story(d, lambda f: game.map_name(f) == "MAP_SKY_RAINBOW_STONESHIP" and game.ground_free(f),
                         free_frames=None, limit=150000)
    yield from ch3_settle(d)
    d.post("ch20_beaten", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(60)


def ch19_tower(run):
    """EoS 39 cleared (DEBUG_BOOT_EVENT=SKY_CH19_GETOUT_EVENT
    DEBUG_BOOT_SCENARIO=25,3): the ascent (m24a0801 .. 0804) on to EoS 40.
    Posts "ch19_summit"."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: (game.map_name(f) or "").startswith("MAP_SKY"))
    yield from ch3_story(d, lambda f: game.in_dungeon(f) and game.dungeon_location(f)[0] == 23,
                         free_frames=None, limit=300000)
    d.post("ch19_summit", (game.scenario(d.f), game.dungeon_location(d.f)))
    yield from d.idle(60)


def ch19_highland(run):
    """Into EoS 39 (DEBUG_BOOT_EVENT=EVENT_S05E01A_L001, the tower entrance's
    way on; DEBUG_BOOT_SCENARIO=25,1 DEBUG_BOOT_LEVEL=50). Posts
    "ch19_highland" with the dungeon and the team's levels."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: game.in_dungeon(f) and game.input_waits(f) > 0)
    yield from d.wait_control(10, nudge=90)
    d.post("ch19_highland", (game.dungeon_location(d.f),
                             [p["level"] for p in game.pokemon(d.f, wild=False)]))
    yield from d.idle(2)


def ch19_faint(run):
    """Beaten back out of EoS 39 (DEBUG_BOOT_EVENT=SKY_CH19_GETOUT_EVENT
    DEBUG_BOOT_SCENARIO=25,2): m24a0701 to the tower entrance's free roam.
    Posts "ch19_beaten"."""
    d = D(run)
    game = run.game
    yield from ch3_story(d, lambda f: game.map_name(f) == "MAP_SKY_TEMPORAL_TOWER" and game.ground_free(f),
                         free_frames=None, limit=150000)
    yield from ch3_settle(d)
    d.post("ch19_beaten", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(60)


def ch18faint(run):
    """Beaten back out of Brine Cave (DEBUG_BOOT_EVENT=SKY_CH18_CAVE
    DEBUG_BOOT_SCENARIO=24,1): m23a0301 to the way in's free roam; a save at the
    Kangaskhan Rock, reset and Continue; the way on ("Not yet", then "Yes")
    back into Brine Cave. Posts "ch18_beaten", "ch18_rock_saved",
    "ch18_rock_continued", "ch15_no", "ch18_back"."""
    d = D(run)
    game = run.game
    way_in = lambda f: game.map_name(f) == "MAP_SKY_BRINE_CAVE_MOUTH" and game.ground_free(f)  # noqa: E731
    saved = lambda f: "adventure has been saved" in (f.text or "")  # noqa: E731
    yield from ch3_story(d, way_in, free_frames=None, limit=30000)
    yield from ch3_settle(d)
    d.post("ch18_beaten", (game.scenario(d.f), game.map_name(d.f)))
    yield from ch3_goto(d, None, 35)
    yield from ch3_goto(d, 48, None)
    yield from ch3_walk(d, "UP", 60, lambda f: not game.ground_free(f))
    yield from ch3_walk(d, "UP", 60, lambda f: not game.ground_free(f))
    yield from d.press("A", 4, 40)
    yield from d.press("DOWN", 4, 12)
    yield from d.press("A", 4, 40)
    yield from d.mash_until(lambda f: not saved(f))
    yield from d.mash_until(saved)
    d.post("ch18_rock_saved", game.scenario(d.f))
    yield from d.idle(120)
    yield from d.reset_and_continue("ch18_rock_continued", way_in)
    yield from ch3_settle(d)
    yield from ch3_goto(d, None, 36)
    yield from ch3_goto(d, 34, None)
    asks = lambda text: lambda f: text in (f.text or "").replace("\n", " ")  # noqa: E731
    not_free = lambda f: not game.ground_free(f)  # noqa: E731
    yield from ch3_goto(d, 32, None)
    yield from ch3_walk(d, "UP", 500, not_free)
    yield from d.mash_until(asks("Ready"))
    yield from d.idle(60)
    yield from d.press("DOWN", 4, 12)
    yield from d.press("A", 4, 40)
    for _ in range(600):   # past the reply's boxes
        if game.ground_free(d.f) and game.print_state(d.f) == 0:
            break
        yield from d.press("A", 4, 16)
    yield from d.idle(30)
    d.post("ch15_no", (game.scenario(d.f), game.hero_tile(d.f)))
    yield from ch3_goto(d, 32, None)
    yield from ch3_walk(d, "UP", 500, not_free)
    yield from _ch15_dungeon(d, "ch18_back")


def ch18lowerfaint(run):
    """Beaten back out of Lower Brine Cave (DEBUG_BOOT_EVENT=SKY_CH18_CAVE
    DEBUG_BOOT_SCENARIO=24,2): m23a0601 to the stop's free roam, then on into
    Lower Brine Cave again. Posts "ch18_lower_beaten", "ch18_lower_back"."""
    d = D(run)
    game = run.game
    stop = lambda f: game.map_name(f) == "MAP_SKY_LOWER_BRINE_STOP" and game.ground_free(f)  # noqa: E731
    not_free = lambda f: not game.ground_free(f)  # noqa: E731
    yield from ch3_story(d, stop, free_frames=None, limit=30000)
    yield from ch3_settle(d)
    d.post("ch18_lower_beaten", (game.scenario(d.f), game.map_name(d.f)))
    yield from ch3_goto(d, 33, None)   # (round the rock)
    yield from ch3_goto(d, None, 20)
    yield from ch3_goto(d, 28.5, None)
    yield from ch3_walk(d, "UP", 500, not_free)
    yield from _ch15_dungeon(d, "ch18_lower_back")


def ch18pitloss(run):
    """Beaten by the pit's boss (DEBUG_BOOT_EVENT=SKY_CH18_CAVE
    DEBUG_BOOT_SCENARIO=24,3): m23a0801 goes straight back into the fight.
    Posts "ch18_pit_back"."""
    d = D(run)
    game = run.game
    yield from ch3_story(d, lambda f: game.in_dungeon(f) and game.dungeon_location(f)[0] == 40
                         and game.input_waits(f) > 0, free_frames=None, limit=90000)
    d.post("ch18_pit_back", (game.scenario(d.f), game.dungeon_location(d.f)))
    yield from d.idle(60)

INVENTORY_SIZE = 48


def _beat_room(d, turns=900):
    """A fixed room won by attacking: every foe's HP poked to 1 and the team's
    to 999, the leader turning to a foe beside them (or stepping toward the
    nearest) and pressing A until the dungeon is left. Returns (foes on the
    floor at the start, fainted by the end)."""
    import struct
    game, emu = d.run.game, d.run.emu
    dirs = {(0, 1): (0, "DOWN"), (1, 1): (1, "DOWN+RIGHT"), (1, 0): (2, "RIGHT"), (1, -1): (3, "UP+RIGHT"),
            (0, -1): (4, "UP"), (-1, -1): (5, "UP+LEFT"), (-1, 0): (6, "LEFT"), (-1, 1): (7, "DOWN+LEFT")}
    first, left = None, 0
    for turn in range(turns):
        f = d.f
        if not game.in_dungeon(f):
            break
        if turn % 25 == 24:   # (an A can open a teammate's "Which?" menu)
            yield from d.press("B", 4, 30)
        base = f.u32(d.run.syms["gDungeon"])
        team = base + game._dungeon_offsets(f)[0]

        def alive(at):
            e = f.u32(at)
            if not e or f.u32(e) == 0:
                return None
            x, y = struct.unpack("<hh", f.read(e + 4, 4))
            return f.u32(e + 0x70), x, y

        for k in range(4):
            m = alive(team + 4 * k)
            if m:
                emu.write(m[0] + 0xE, struct.pack("<h", 999))
        foes = [m for m in (alive(team + 0x10 + 4 * k) for k in range(16)) if m]
        first = first or len(foes)
        left = len(foes)
        for m in foes:
            emu.write(m[0] + 0xE, struct.pack("<h", 1))
        lead = alive(team)
        if not foes or not lead:
            yield from d.press("A", 4, 30)
            continue
        info, x, y = lead
        near = min(foes, key=lambda m: max(abs(m[1] - x), abs(m[2] - y)))
        dx, dy = near[1] - x, near[2] - y
        way = dirs.get(((dx > 0) - (dx < 0), (dy > 0) - (dy < 0)), (0, "DOWN"))
        if max(abs(dx), abs(dy)) <= 1:
            emu.write(info + 0x46, struct.pack("<B", way[0]))
            yield from d.press("A", 4, 40)
        else:
            yield from d.press(way[1], 4, 20)
            yield from d.press("A", 4, 30)   # (blocked: the turn still passes)
    return first, (first or 0) - (left if game.in_dungeon(d.f) else 0)


def graduation(run):
    """The graduation exam from its start (DEBUG_BOOT_EVENT=SKY_GRAD_START
    DEBUG_BOOT_SCENARIO=29,0): the guild, town and forest scenes into
    Mystifying Forest; cleared (R+B): the Grand Master's scenes into Luminous
    Spring; beaten there (the leader's HP poked to 1): back to the fight;
    the fight won by
    attacking; the evolution and graduation to the demo end. Posts "grad_forest",
    "grad_spring", "grad_again", "grad_fight",
    "grad_done"."""
    import struct
    d = D(run)
    game = run.game

    def inside(dungeon):
        return lambda f: (game.in_dungeon(f) and game.dungeon_location(f)[0] == dungeon
                          and game.input_waits(f) > 0)

    yield from ch3_story(d, inside(31), free_frames=None, limit=150000)
    d.post("grad_forest", (game.scenario(d.f), game.dungeon_location(d.f)))
    yield from d.idle(120)
    yield from d.press("R+B", 4, 30)
    yield from ch3_story(d, inside(46), free_frames=None, limit=150000)
    d.post("grad_spring", (game.scenario(d.f), game.dungeon_location(d.f)))
    yield from d.idle(300)
    base = d.f.u32(run.syms["gDungeon"])
    info = d.f.u32(d.f.u32(base + game._dungeon_offsets(d.f)[0]) + 0x70)
    run.emu.write(info + 0xE, struct.pack("<h", 1))   # EntityInfo.HP
    for k in range(9000):
        yield from d.step("A" if k % 8 == 0 else 0)
        if not game.in_dungeon(d.f):
            break
    yield from ch3_story(d, inside(46), free_frames=None, limit=60000)
    d.post("grad_again", (game.scenario(d.f), game.dungeon_location(d.f)))
    yield from d.idle(120)
    fought = yield from _beat_room(d)
    d.post("grad_fight", fought)
    yield from ch3_story(d, lambda f: game.map_name(f) in CROSSROADS and game.ground_free(f),
                         free_frames=None, limit=300000)
    d.post("grad_done", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(60)
    # a Continue after graduating goes on into Sky Peak
    yield from d.reset_and_continue("grad_peak",
                                    lambda f: game.map_name(f) in ("MAP_SKY_CROSSROADS_PEAK",
                                                                   "MAP_SKY_SPINDA_CAFE_PEAK"))
    yield from d.idle(30)


def _peak_roam_at(game, map_name):
    return lambda f: game.map_name(f) == map_name and game.ground_free(f)


def _peak_walk_exit(d, game, tx, ty):
    """Walk into an upper-exit trigger (the GETOUT fires: control is lost).
    Step south out of the trigger first (after a "No" the hero stands in it,
    and only entering fires it)."""
    yield from ch3_goto(d, tx, ty + 6, limit=2500)
    yield from ch3_goto(d, tx, ty, stop=lambda f: not game.ground_free(f), limit=2500)


def _peak_climb(d, prefix):
    """Walk a Sky Peak climb (inside it, waiting for input) to its end: the
    team kept full, wild Pokémon on 1 HP, long floors cut short by
    `_walk_run`. Returns (climb 0..9, the last floor seen)."""
    import struct
    run, game = d.run, d.run.game
    which = [k for k in range(10) if game.array_bit(d.f, "EVENT_T01P02", k)]
    floors = set()
    step = d.step

    def guarded(keys=0):
        f = yield from step(keys)
        if f.n % 16 == 0 and game.in_dungeon(f):
            base = f.u32(run.syms["gDungeon"])
            team = base + game._dungeon_offsets(f)[0]
            floors.add(game.dungeon_location(f)[1])
            for k in range(20):
                e = f.u32(team + 4 * k)
                if e and f.u32(e) == 1:
                    run.emu.write(f.u32(e + 0x70) + 0xE, struct.pack("<h", 999 if k < 4 else 1))
        return f

    d.step = guarded
    yield from _walk_run(d, prefix, limit=20000, attack=True)
    d.step = step
    return which[0] if which else None, max(floors, default=0)


def skypeak(run):
    """Sky Peak from the start (DEBUG_BOOT_EVENT=SKY_PEAK_START
    DEBUG_BOOT_SCENARIO=29,5): the café, the village free roam, and up every
    station clearing (walking to each upper exit, "Would you like to go on?")
    with the Carnivine fight at the 5th; the summit fight lost, then won;
    the cleansing and the 5th Station Clearing's free roam at (29, 31). Posts
    "peak_fights" (per fight: dungeon, team size, foes, foes left). Posts "peak_done": whether it got there, the maps seen,
    and where it ended."""
    d = D(run)
    game = run.game
    maps, reset = set(), []

    def track(f):
        if f.n % 20 == 0:
            name = game.map_name(f)
            if name and name.startswith("MAP_LOGO") and "MAP_SKY_SPINDA_CAFE_PEAK" in maps:
                reset.append(f.n)   # the game restarted: a crash
            if name:
                maps.add(name)
        return bool(reset)

    def inside(dungeon):
        return lambda f: (game.in_dungeon(f) and game.dungeon_location(f)[0] == dungeon
                          and game.input_waits(f) > 0)

    fights = []   # (dungeon, monsters on the team, foes, foes left)
    climbs = []   # (climb 0..9, floors walked, tileset-bearing dungeon id)

    def climb():
        yield from ch3_story(d, lambda f: track(f) or inside(57)(f), free_frames=None, limit=150000)
        climbs.append((yield from _peak_climb(d, f"climb{len(climbs)}_")))

    def fight(dungeon, lose=False):
        import struct
        yield from ch3_story(d, lambda f: track(f) or inside(dungeon)(f), free_frames=None, limit=150000)
        yield from d.idle(200)
        base = d.f.u32(run.syms["gDungeon"])
        team = base + game._dungeon_offsets(d.f)[0]
        members = sum(1 for k in range(4) if d.f.u32(team + 4 * k) and d.f.u32(d.f.u32(team + 4 * k)))
        if lose:
            info = d.f.u32(d.f.u32(team) + 0x70)
            run.emu.write(info + 0xE, struct.pack("<h", 1))   # EntityInfo.HP
            for k in range(9000):
                if k % 8 == 0:   # face down, at nobody (A at a guest ahead only talks)
                    run.emu.write(info + 0x46, struct.pack("<B", 0))
                yield from d.step("A" if k % 8 == 0 else 0)
                if not game.in_dungeon(d.f):
                    break
            fights.append((dungeon, members, None, None))
        else:
            fought = yield from _beat_room(d)
            fights.append((dungeon, members) + fought)

    def climb_to(map_name, tx, ty, sub=None, dungeon=None, lose=False):
        if map_name == "MAP_SKY_PEAK_STATION_6":   # the 5th Station's Jumpluff is in the straight line
            yield from ch3_goto(d, 31, 27, limit=2500)
            yield from ch3_goto(d, 31, 18, limit=2500)
        yield from _peak_walk_exit(d, game, tx, ty)
        yield from climb()
        if dungeon is not None:
            yield from fight(dungeon, lose)
        cond = _peak_roam_at(game, map_name)
        if sub is not None:
            base = cond
            cond = lambda f: base(f) and game.scenario(f) == sub  # noqa: E731
        return (yield from ch3_story(d, lambda f: track(f) or cond(f), free_frames=None, limit=150000))

    yield from d.mash_until(lambda f: (game.map_name(f) or "").startswith("MAP_SKY"))
    yield from ch3_story(d, lambda f: track(f) or _peak_roam_at(game, "MAP_SKY_SHAYMIN_VILLAGE")(f),
                         free_frames=None, limit=250000)
    # the first climb lost: back to the village, where it set out
    yield from _peak_walk_exit(d, game, 42, 14)
    yield from fight(57, lose=True)
    fights.pop()
    f = yield from ch3_story(d, lambda f: track(f) or _peak_roam_at(game, "MAP_SKY_SHAYMIN_VILLAGE")(f),
                             free_frames=None, limit=60000)
    d.post("peak_climb_lost", (f is not None, game.map_name(d.f), game.scenario(d.f)))
    for map_name, tx, ty in (("MAP_SKY_PEAK_STATION_1", 42, 14), ("MAP_SKY_PEAK_STATION_2", 26, 15),
                             ("MAP_SKY_PEAK_STATION_3", 26, 15), ("MAP_SKY_PEAK_STATION_4", 26, 15),
                             ("MAP_SKY_PEAK_STATION_5", 26, 15), ("MAP_SKY_PEAK_STATION_6", 26, 12),
                             ("MAP_SKY_PEAK_STATION_7", 26, 15), ("MAP_SKY_PEAK_STATION_8", 26, 12),
                             ("MAP_SKY_PEAK_SUMMIT_WAY", 26, 12)):
        # the 5th Station Clearing's arrival leads into the Carnivine fight
        f = yield from climb_to(map_name, tx, ty, dungeon=56 if map_name == "MAP_SKY_PEAK_STATION_5" else None)
        d.post(f"peak_at_{map_name}", (f is not None, game.map_name(d.f), game.scenario(d.f), game.in_dungeon(d.f),
                                       game.dungeon_location(d.f) if game.in_dungeon(d.f) else None,
                                       list(climbs)))
        if f is None:
            reset.append(d.n)
        if reset:
            break
    done = not reset
    if done:
        # up to the fouled summit and beaten there: s31a3501 to the summit way (29, 30)
        f = yield from climb_to("MAP_SKY_PEAK_SUMMIT_WAY", 26, 12, sub=(29, 30), dungeon=43, lose=True)
        done = f is not None and not reset
    if done:
        # up again (s31a3601), the fight won: the cleansing to the 5th Station Clearing
        f = yield from climb_to("MAP_SKY_PEAK_STATION_5", 26, 12, sub=(29, 31), dungeon=43)
        done = f is not None and not reset
    d.post("peak_fights", fights)
    d.post("peak_climbs", climbs)
    d.post("peak_done", (done, sorted(m for m in maps if m.startswith("MAP_")),
                         (game.scenario(d.f), game.map_name(d.f))))
    epilogue = []   # (stop, scenario, the scene's line showed, Sky Gifts in the bag)
    if done:   # (after the posts above: the climbs after the story)
        # EoS's S32: climbing on from the cleansed summit's 5th Station Clearing,
        # no arrival plays again; the 8th shows the campfire, the summit the view
        for map_name, tx, ty in (("MAP_SKY_PEAK_STATION_6", 26, 12), ("MAP_SKY_PEAK_STATION_7", 26, 15),
                                 ("MAP_SKY_PEAK_STATION_8", 26, 12), ("MAP_SKY_PEAK_SUMMIT_WAY", 26, 12),
                                 ("MAP_SKY_SHAYMIN_VILLAGE", 26, 12)):
            heard = []

            def listen(f, heard=heard):
                if f.text and "token of" in f.text:
                    heard.append(f.n)
                return track(f)

            if map_name == "MAP_SKY_PEAK_STATION_6":
                yield from ch3_goto(d, 31, 27, limit=2500)
                yield from ch3_goto(d, 31, 18, limit=2500)
            yield from _peak_walk_exit(d, game, tx, ty)
            yield from climb()
            cond = _peak_roam_at(game, map_name)
            f = yield from ch3_story(d, lambda f: listen(f) or cond(f), free_frames=None, limit=150000)
            epilogue.append((map_name, game.scenario(d.f), bool(heard),
                             sum(1 for i in game.bag_items(d.f) if i[0] == ITEM_SKY_GIFT), game.map_name(d.f)))
            if f is None or reset:
                break
    d.post("peak_epilogue", epilogue)
    yield from d.idle(60)


def peak_roam(run):
    """Sky Peak's free roam prompts (DEBUG_BOOT_EVENT=SKY_PEAK_START
    DEBUG_BOOT_SCENARIO=29,11: the village free roam): the climb question
    answered No stays at the village with its scenario; answered Yes goes on
    to the 1st Station Clearing, where Happiny talks and the rock offers its
    save. Posts "peak_roam_done"."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: (game.map_name(f) or "").startswith("MAP_SKY"))
    yield from ch3_story(d, _peak_roam_at(game, "MAP_SKY_SHAYMIN_VILLAGE"), free_frames=None, limit=120000)
    at_start = (game.scenario(d.f), game.map_name(d.f))
    # the climb question, answered No (B): back to the village free roam, (29, 11) kept
    yield from _peak_walk_exit(d, game, 44, 14)
    for _ in range(3000):   # until the question is up
        f = yield from d.step(0)
        if f.text and "Climb Sky Peak" in f.text:
            break
    yield from d.idle(45)   # the print done, the menu taking input
    yield from d.press("DOWN", 4, 10)   # the cursor off Yes, onto No
    yield from d.press("A", 4, 30)
    yield from ch3_story(d, _peak_roam_at(game, "MAP_SKY_SHAYMIN_VILLAGE"), free_frames=None, limit=60000)
    after_no = (game.scenario(d.f), game.map_name(d.f))
    # answered Yes (A): on to the 1st Station Clearing
    yield from _peak_walk_exit(d, game, 44, 14)
    yield from ch3_story(d, lambda f: (game.in_dungeon(f) and game.dungeon_location(f)[0] == 57
                                       and game.input_waits(f) > 0), free_frames=None, limit=150000)
    yield from _peak_climb(d, "climb_")
    yield from ch3_story(d, _peak_roam_at(game, "MAP_SKY_PEAK_STATION_1"), free_frames=None, limit=200000)
    # Happiny (17, 34): talk to her, through to the exchange's notice
    def free_again(map_name, needle=None):
        """Stop once a box has opened and closed again on map_name (recording
        any frame whose text carries needle)."""
        opened = []

        def cond(f):
            if needle and f.text and needle in f.text:
                saw.append(f.text)
            if not game.ground_free(f):
                opened.append(True)
            return bool(opened) and game.ground_free(f) and game.map_name(f) == map_name

        return cond

    saw = []
    yield from ch3_goto(d, 24, 39, limit=2500)   # the west cliffs block her south side; come from the east
    yield from ch3_goto(d, 24, 34, limit=2500)
    yield from ch3_goto(d, 18, 34, limit=2500)
    yield from d.press("LEFT", 4, 6)
    yield from d.press("A", 4, 12)
    yield from d.idle(30)
    yield from ch3_story(d, free_again("MAP_SKY_PEAK_STATION_1", "dropped"), free_frames=None, limit=120000)
    # the rock (28, 30): its save prompt, answered through
    yield from ch3_goto(d, 28, 32, limit=2500)
    yield from d.press("UP", 4, 6)
    yield from d.press("A", 4, 12)
    yield from d.idle(30)
    yield from ch3_story(d, free_again("MAP_SKY_PEAK_STATION_1"), free_frames=None, limit=60000)
    d.post("peak_roam_done", (at_start, after_no, bool(saw), (game.scenario(d.f), game.map_name(d.f))))
    yield from d.idle(60)


def peak_gondola(run):
    """Drifblim's gondola (DEBUG_BOOT_EVENT=SKY_PEAK_START
    DEBUG_BOOT_SCENARIO=29,15: the 2nd Station Clearing's free roam): ride
    from the 2nd Station Clearing to Shaymin Village (s31a0501) and its free
    roam. Posts "peak_gondola_done"."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: (game.map_name(f) or "").startswith("MAP_SKY"))
    yield from ch3_story(d, _peak_roam_at(game, "MAP_SKY_PEAK_STATION_2"), free_frames=None, limit=120000)
    yield from ch3_goto(d, 24, 35, limit=2500)   # the west cliffs block the direct row; round by the south
    yield from ch3_goto(d, 18, 35, limit=2500)
    yield from ch3_goto(d, 18, 30, limit=2500)
    yield from d.press("UP", 4, 6)
    yield from d.press("A", 4, 12)
    yield from ch3_story(d, _peak_roam_at(game, "MAP_SKY_SHAYMIN_VILLAGE"), free_frames=None, limit=150000)
    d.post("peak_gondola_done", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(60)


def gradfaint(run):
    """Beaten back out of Mystifying Forest (DEBUG_BOOT_EVENT=
    SKY_GRAD_GETOUT_EVENT DEBUG_BOOT_SCENARIO=29,3): s01p0401, s01p0501 and
    back into the forest. Posts "grad_forest_again"."""
    d = D(run)
    game = run.game
    yield from ch3_story(d, lambda f: game.in_dungeon(f) and game.dungeon_location(f)[0] == 31
                         and game.input_waits(f) > 0, free_frames=None, limit=90000)
    d.post("grad_forest_again", (game.scenario(d.f), game.dungeon_location(d.f)))
    yield from d.idle(60)


def ch17(run):
    """Chapter 17's start (DEBUG_BOOT_EVENT=SKY_CH17_START
    DEBUG_BOOT_SCENARIO=22,0): the card to the free roam on B2F at (22, 2). Posts
    "ch17_free"."""
    d = D(run)
    game = run.game
    b2f = lambda f: game.map_name(f) == "MAP_SKY_GUILD_B2F_CH3" and game.ground_free(f)  # noqa: E731
    yield from ch3_story(d, b2f, free_frames=None, limit=150000)
    yield from ch3_settle(d)
    d.post("ch17_free", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(60)


def ch17night(run):
    """The day's end at (22, 2) (DEBUG_BOOT_EVENT=SKY_CH17_NIGHT_EVENT
    DEBUG_BOOT_SCENARIO=22,2): the night, the morning and m21a0520 to the free
    roam at (22, 3). Posts "ch17_morning"."""
    d = D(run)
    game = run.game
    b2f = lambda f: game.map_name(f) == "MAP_SKY_GUILD_B2F_CH3" and game.ground_free(f)  # noqa: E731
    yield from ch3_story(d, b2f, free_frames=None, limit=90000)
    yield from ch3_settle(d)
    d.post("ch17_morning", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(60)


def ch17spring(run):
    """(22, 2) at the crossroads (DEBUG_BOOT_EVENT=SKY_CH12_START
    DEBUG_BOOT_SCENARIO=22,2): the list to the Hot Spring, Torkoal, EVENT_M21_06
    and the next morning (the second half): the free roam on B2F at (23, 1).
    Posts "ch17_spring", "ch17_next"."""
    d = D(run)
    game = run.game
    not_free = lambda f: not game.ground_free(f)  # noqa: E731
    yield from d.mash_until(lambda f: game.map_name(f) in CROSSROADS and game.ground_free(f))
    yield from ch3_settle(d)
    yield from ch3_goto(d, None, 24.5)
    for _ in range(12):
        yield from d.hold("RIGHT", 40)
        if "Where would" in (d.f.text or ""):
            break
    yield from d.idle(30)
    for k in ("DOWN", "DOWN", "DOWN", "DOWN", "A"):   # (no story dungeon now: from the top)
        yield from d.press(k, 4, 30)
    yield from d.mash_until(lambda f: game.map_name(f) == "MAP_SKY_HOT_SPRING_CH3" and game.ground_free(f))
    yield from ch3_settle(d)
    d.post("ch17_spring", (game.scenario(d.f), game.map_name(d.f)))
    yield from ch3_goto(d, None, 22)
    yield from ch3_goto(d, 33, None)
    yield from ch3_walk(d, "UP", 60, not_free)   # up against Torkoal
    yield from d.press("A", 4, 40)
    b2f = lambda f: game.map_name(f) == "MAP_SKY_GUILD_B2F_CH3" and game.ground_free(f)  # noqa: E731
    yield from ch3_story(d, b2f, free_frames=None, limit=120000)
    yield from ch3_settle(d)
    d.post("ch17_next", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(60)


def ch17b(run):
    """Chapter 17's second half (DEBUG_BOOT_EVENT=SKY_CH17B_START
    DEBUG_BOOT_SCENARIO=23,0): the morning to B2F at (23, 1); out of the guild:
    m22a0302 (23, 2); the town's west end: Sharpedo Bluff and the letter (23, 3).
    Posts "ch17b_free", "ch17b_left", "ch17b_bluff"."""
    d = D(run)
    game = run.game
    free = lambda name: lambda f: game.map_name(f) == name and game.ground_free(f)  # noqa: E731
    yield from ch3_story(d, free("MAP_SKY_GUILD_B2F_CH3"), free_frames=None, limit=120000)
    yield from ch3_settle(d)
    d.post("ch17b_free", (game.scenario(d.f), game.map_name(d.f)))
    yield from ch3_goto(d, 43, None)                    # past the pot, then up to B1F's ladder
    yield from ch3_goto(d, None, 14)
    yield from ch3_through(d, 40, 11)
    import sys  # DBG
    last = [None]  # DBG
    def dbg(f):  # DBG
        k = (game.map_name(f), game.scenario(f), (f.text or "")[:40], game.ground_free(f))  # DBG
        if k != last[0]: print("DBG", f.n if hasattr(f, "n") else d.n, k, file=sys.__stderr__, flush=True); last[0] = k  # DBG
        if d.n % 400 == 0: print("DBG", d.n, game.lives_positions(f)[:8], file=sys.__stderr__, flush=True)  # DBG
        return False  # DBG
    yield from ch3_story(d, dbg, free_frames=None, limit=14000)  # DBG
    yield from ch3_story(d, lambda f: game.map_name(f) in CROSSROADS and game.ground_free(f) and
                         game.scenario(f) == (23, 2), free_frames=None, limit=60000)
    yield from ch3_settle(d)
    d.post("ch17b_left", (game.scenario(d.f), game.map_name(d.f)))
    yield from ch3_goto(d, None, 23)
    yield from ch3_through(d, 1, None)                   # the square
    yield from ch3_goto(d, None, 26)
    yield from ch3_through(d, 1, None)                   # the town's west side
    yield from ch3_goto(d, None, 27)
    yield from ch3_through(d, 1, None)                   # the way to Sharpedo Bluff
    yield from ch3_story(d, lambda f: free("MAP_SKY_SHARPEDO_BLUFF")(f) and game.scenario(f) == (23, 3),
                         free_frames=None, limit=120000)
    yield from ch3_settle(d)
    d.post("ch17b_bluff", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(60)


def ch17beach(run):
    """(23, 3) at the crossroads (DEBUG_BOOT_EVENT=SKY_CH12_START
    DEBUG_BOOT_SCENARIO=23,3): down the path to the beach (23, 4), which starts
    chapter 18: on through the farewell and the crossing into Brine Cave.
    Posts "ch17_cave"."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: game.map_name(f) in CROSSROADS and game.ground_free(f))
    yield from ch3_settle(d)
    yield from ch3_goto(d, 27, None)
    yield from ch3_walk(d, "DOWN", 900, lambda f: game.scenario(f) == (23, 4))
    yield from ch3_story(d, lambda f: game.in_dungeon(f) and game.dungeon_location(f)[0] == 41
                         and game.input_waits(f) > 0, free_frames=None, limit=230000)
    d.post("ch17_cave", (game.scenario(d.f), game.dungeon_location(d.f)))
    yield from d.idle(60)


def ch13cave(run):
    """(17, 1) at the crossroads (DEBUG_BOOT_EVENT=SKY_CH12_START
    DEBUG_BOOT_SCENARIO=17,1): "Crystal Cave" plays EVENT_M16_02 (m16a0201),
    then the crossroads again. Posts "ch13_cave_back"."""
    d = D(run)
    game = run.game
    not_free = lambda f: not game.ground_free(f)  # noqa: E731
    yield from d.mash_until(lambda f: game.map_name(f) in CROSSROADS and game.ground_free(f))
    yield from ch3_settle(d)
    yield from ch3_goto(d, None, 24.5)
    yield from ch3_walk(d, "RIGHT", 400, not_free)
    yield from d.mash_until(lambda f: game.map_name(f) == "MAP_SKY_CRYSTAL_CAVE_CH13")
    yield from d.mash_until(lambda f: game.map_name(f) in CROSSROADS and game.ground_free(f))
    d.post("ch13_cave_back", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(60)


def ch9peak(run):
    """Upper Steam Cave cleared at (11, 4) (DEBUG_BOOT_EVENT=SKY_STEAM_CAVE_PEAK_DEBUG_EVENT):
    EVENT_M10_09 (the peak, the guild at the lake, the base camp, Groudon: (11, 5)) into
    Steam Cave Peak; the Groudon fight (as `_walk_run`); EVENT_M10_11_12: m10a1101 to
    its save; reset and Continue: Fogbound Lake, the Time Gear, (12, 0): chapter 10's crew room.
    Posts "ch9_peak", "ch9_peak_left", "ch9_saved", "ch9_continued", "ch9_next_chapter"."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: game.in_dungeon(f) and game.dungeon_location(f)[1] >= 1
                            and game.input_waits(f) > 0)
    d.post("ch9_peak", (game.scenario(d.f), game.dungeon_location(d.f)))
    yield from _walk_run(d, "ch9peak_")
    d.post("ch9_peak_left")
    yield from d.mash_until(lambda f: game.print_state(f) in PRINT_WAITING and "adventure has been saved" in (f.text or ""))
    d.post("ch9_saved", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(120)
    yield from d.reset_and_continue("ch9_continued", lambda f: game.map_name(f) == "MAP_SKY_FOGBOUND_LAKE")
    yield from d.mash_until(lambda f: game.map_name(f) == "MAP_SKY_GUILD_CREW_ROOM_CH3" and game.ground_free(f))
    d.post("ch9_next_chapter", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(60)

def crossave(run):
    """The crossroads' watering hole (EoS P01P01A enter42, across from Spinda's
    Café) saves: from the free roam (DEBUG_BOOT_EVENT=SKY_FREE_ROAM_DEBUG_EVENT)
    below it, A facing up, "Save"; reset and Continue: back by the watering hole.
    Posts "cross_free", "cross_asked", "cross_saved", "cross_continued" (the
    map) and "cross_continued_at" (the hero's tile)."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: game.map_name(f) in CROSSROADS and game.ground_free(f))
    yield from ch3_settle(d)
    d.post("cross_free", game.hero_tile(d.f))
    yield from ch3_goto(d, None, 24.5)                   # down the road, past the signpost (as `cafe`)
    yield from ch3_goto(d, 37.0, None)
    yield from ch3_goto(d, None, 19.5)                   # up to the watering hole's edge (left of the sign)
    yield from d.hold("UP", 30)                          # (the water stops the team)
    yield from d.press("A", 4, 60)
    f = yield from d.mash_until(lambda f: "save your adventure" in (f.text or "") or d.n > 20000)
    d.post("cross_asked", f.text)
    yield from d.mash_until(lambda f: "adventure has been saved" in (f.text or "") or d.n > 20000)
    d.post("cross_saved", game.map_name(d.f))
    yield from d.idle(60)
    yield from d.reset_and_continue("cross_continued",
                                    lambda f: game.map_name(f) in CROSSROADS and game.ground_free(f))
    yield from ch3_settle(d)
    d.post("cross_continued_at", game.hero_tile(d.f))
    yield from d.idle(30)
    # The Assembly Post beside it (EoS P01P01A enter27): solid, and A at it rings
    yield from ch3_goto(d, 39.5, None)
    p0 = game.hero_tile(d.f)
    yield from d.hold("UP", 40)
    p1 = game.hero_tile(d.f)
    d.post("post_bump", (p0, p1))
    yield from d.press("A", 4, 60)
    f = yield from d.mash_until(lambda f: "Assembly Post" in (f.text or "") or d.n > 20000)
    d.post("post_notice", f.text)
    f = yield from d.mash_until(lambda f: "Ring the bell" in (f.text or "") or d.n > 20000)
    d.post("post_question", f.text)
    yield from d.press("A", 4, 60)          # Yes
    f = yield from d.mash_until(lambda f: "Did you call me" in (f.text or "") or d.n > 20000)
    d.post("post_chimecho", (f.text, game.lives_positions(d.f)))
    f = yield from d.mash_until(lambda f: "Chimecho Assembly" in (f.text or "") or d.n > 20000)
    d.post("post_assembly", f.text)
    d.post("post_assembly_lives", game.lives_positions(d.f))
    for _ in range(8):          # the menu's bye, then back to the map
        yield from d.press("B", 4, 30)
    for _ in range(30):         # the second fade out and in
        yield from d.idle(10)
        if game.ground_free(d.f) and not (game.textbox_text(d.f) or ""):
            break
    d.post("post_free", game.ground_free(d.f))
    d.post("post_free_lives", game.lives_positions(d.f))
    d.post("post_camera", game.camera_view(d.f))
    d.post("post_back", game.hero_tile(d.f))
    yield from d.idle(30)


def storage(run):
    """Kangaskhan Storage on Treasure Town's west side: L+R selects the whole
    toolbox and deposits it, then Take shows the storage list and SELECT sorts
    it. Posts storage_state steps and before/after inventories."""
    d = D(run)
    game = run.game
    in_town = lambda name: lambda f: (game.map_name(f) or "").startswith(name)  # noqa: E731
    yield from d.mash_until(lambda f: game.map_name(f) in CROSSROADS and game.ground_free(f))
    yield from ch3_settle(d)
    yield from ch3_goto(d, None, 24.5)
    yield from ch3_walk(d, "LEFT", 600, in_town("MAP_SKY_TREASURE_TOWN_SQUARE"))
    yield from ch3_settle(d)
    yield from ch3_goto(d, None, 26.5)
    yield from ch3_through(d, -2, None)
    yield from ch3_settle(d)
    d.post("storage_map", game.map_name(d.f))
    # Test shortcut: a few different item kinds in the toolbox (item id, quantity).
    inv = d.f.u32(d.f.syms["gTeamInventoryRef"])
    for slot, (item, quantity) in enumerate(((55, 1), (56, 1), (58, 1), (62, 1),
                                             (63, 1), (66, 1), (67, 1), (69, 1),
                                             (71, 1), (72, 1), (73, 1), (74, 1),
                                             (75, 1), (76, 1), (1, 10), (7, 5))):
        d.f.emu.write(inv + slot * 4, bytes((1, quantity, item & 0xFF, item >> 8)))
    yield from ch3_goto(d, 22.5, None)                  # Kangaskhan (22.5, 20.5)
    yield from ch3_goto(d, None, 21.5)
    yield from d.hold("UP", 3)
    yield from d.press("A", 4, 30)
    d.post("storage_bag_before", game.bag_items(d.f))
    for _ in range(40):                                  # welcome, then Store
        yield from d.press("A", 4, 30)
        if game.storage_state(d.f) in (13, 14):
            break
    d.post("storage_store_state", game.storage_state(d.f))
    d.post("storage_store_list")
    yield from d.press("L+R", 8, 30)                     # select the whole toolbox
    yield from d.idle(30)
    d.post("storage_selected")
    yield from d.press("A", 4, 40)                       # deposit the selection
    for _ in range(16):
        st = game.storage_state(d.f)
        if st in (19, 12, 14, 0, 1):
            break
        yield from d.press("A", 4, 40)
    d.post("storage_after_deposit", game.storage_items(d.f))
    d.post("storage_bag_after", game.bag_items(d.f))
    for _ in range(20):                                  # back to the main menu
        if game.storage_state(d.f) in (0, 1):
            break
        yield from d.press("B", 4, 30)
    d.post("storage_main_state", game.storage_state(d.f))
    yield from d.idle(60)
    yield from d.press("DOWN", 8, 30)                    # Take
    yield from d.idle(30)
    yield from d.press("A", 8, 40)
    for _ in range(20):
        if game.storage_state(d.f) in (22, 23):
            break
        yield from d.press("A", 8, 40)
    d.post("storage_take_state", game.storage_state(d.f))
    d.post("storage_take_list")
    yield from d.idle(40)
    yield from d.press("RIGHT", 8, 30)                   # page 2 of the storage
    yield from d.idle(40)
    d.post("storage_page2")
    yield from d.press("LEFT", 8, 30)
    yield from d.idle(30)
    yield from d.press("SELECT", 4, 30)                  # sort with SELECT
    yield from d.idle(40)
    d.post("storage_sorted")
    yield from d.idle(30)


def juice(run):
    """Order a drink at Spinda's Juice Bar as on EoS: Order, the item's Give,
    the drinker's Drink, Yes, the mixing dance, the drink."""
    import os
    from PIL import Image
    d = D(run)
    game = run.game
    out = os.environ.get("JUICE_SHOTS")
    seen = []
    shots = []

    def note():
        text = game.textbox_text(d.f)
        if text and text.strip() and text not in seen:
            seen.append(text)
        if out:
            shots.append(game.juice_state(d.f))
            Image.fromarray(d.f.fb).resize((480, 320), 0).save(os.path.join(out, "%03d_%s.png" % (len(shots), shots[-1])))

    yield from d.mash_until(lambda f: game.map_name(f) in CROSSROADS and game.ground_free(f))
    yield from ch3_settle(d)
    inv = d.f.u32(d.f.syms["gTeamInventoryRef"])
    for slot, item in enumerate((55, 82, 66, 58)):
        d.f.emu.write(inv + slot * 4, bytes((1, 1, item & 0xFF, item >> 8)))
    yield from ch3_goto(d, None, 24.5)
    yield from ch3_goto(d, 12.5, None)
    yield from ch3_goto(d, None, 28.5)
    yield from ch3_through(d, 18, None)
    yield from ch3_settle(d)
    yield from ch3_goto(d, None, 23.5)
    yield from ch3_goto(d, 32, None)
    yield from d.hold("UP", 30)
    yield from d.press("UP+A", 4, 90)
    for _ in range(60):
        yield from d.idle(30)
        note()
        if game.juice_state(d.f) == 11:
            break
        yield from d.press("A", 4, 30)
    d.post("juice_texts", " | ".join(seen))
    d.post("juice_dance_start", game.juice_state(d.f))
    for _ in range(120):
        note()
        if game.juice_state(d.f) in (12, 13):
            break
        yield from d.press("A", 4, 30)
    d.post("juice_dance_texts", " | ".join(seen))
    d.post("juice_serve_state", game.juice_state(d.f))
    for _ in range(30):
        yield from d.idle(60)
        note()
        text = game.textbox_text(d.f) or ""
        if "drank the" in text:
            d.post("juice_reaction", text)
        if "anything else" in text:
            break
        yield from d.press("A", 4, 30)
    d.post("juice_end_texts", " | ".join(seen))
    yield from d.idle(30)


def ch8path(run):
    """The base camp at (10, 2) (DEBUG_BOOT_EVENT=SKY_BASE_CAMP_DEBUG_EVENT): the way on
    (m09a0501), "Forest Path", 1F-5F, EVENT_M09_03 (m09a0301: (10, 3)) back to the
    camp. Posts "path_dungeon", "path_left", "path_camp"."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: game.map_name(f) == "MAP_SKY_BASE_CAMP_CH3" and game.ground_free(f))
    yield from _camp_way_on(d, 38, 37, second=True)
    d.post("path_dungeon", (game.scenario(d.f), game.dungeon_location(d.f)))
    yield from _walk_run(d, "path_")
    d.post("path_left")
    yield from ch3_story(d, lambda f: game.map_name(f) == "MAP_SKY_BASE_CAMP_CH3" and game.ground_free(f),
                         free_frames=None, limit=30000)
    d.post("path_camp", (game.scenario(d.f), game.map_name(d.f)))
    # the Kangaskhan Rock at (49, 44.5), from below: "Save" (its second line), "Save"
    yield from ch3_settle(d)
    yield from ch3_goto(d, 49, None)
    yield from ch3_goto(d, None, 46)
    yield from d.hold("UP", 10)
    yield from d.press("UP+A", 4, 40)
    yield from d.press("DOWN", 4, 20)
    yield from d.press("A", 4, 40)
    yield from d.mash_until(lambda f: "adventure has been saved" in (f.text or "") or "could not be saved" in (f.text or ""))
    d.post("camp_saved", d.f.text)
    yield from d.idle(60)


def ch7horn(run):
    """Mt. Horn's camp (DEBUG_BOOT_EVENT=SKY_HORN_CAMP_DEBUG_EVENT, (9, 4)): the way
    on (m08b1301, "Mt. Horn"), Mt. Horn 1F-14F (as `_walk_run`), (10, 0): chapter
    9's arrival to the base camp. Posts "horn_free", "horn_dungeon", "horn_left",
    "ch7_next_chapter"."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: game.map_name(f) == "MAP_SKY_MT_HORN_CH3" and game.ground_free(f))
    d.post("horn_free", (game.scenario(d.f), game.map_name(d.f)))
    yield from _camp_way_on(d, 44, 16)
    d.post("horn_dungeon", (game.scenario(d.f), game.dungeon_location(d.f)))
    yield from _walk_run(d, "horn_")
    d.post("horn_left")
    yield from d.mash_until(lambda f: game.map_name(f) == "MAP_SKY_BASE_CAMP_CH3" and game.ground_free(f))
    d.post("ch7_next_chapter", game.scenario(d.f))
    yield from d.idle(60)


def ch5cave(run):
    """Chapter 5's expedition (DEBUG_BOOT_EVENT=SKY_WATERFALL_CAVE_ENTER_EVENT,
    the crossroads' "Waterfall Cave"): EVENT_M05_03's scenes into the dungeon,
    B1F-B8F (events as `_walk_run`), EVENT_M05_06_09 to the Hot Spring's save
    (A: save), the night, Wigglytuff (7, 0), chapter 6's morning (its crew
    room map). Posts "ch5_cave_start", "ch5_left_cave", "ch5_saved",
    "ch5_next_chapter"."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: game.in_dungeon(f) and game.input_waits(f) > 0)
    d.post("ch5_cave_start", (game.scenario(d.f), game.dungeon_location(d.f)))
    yield from _walk_run(d, "")
    d.post("ch5_left_cave")
    yield from d.mash_until(lambda f: game.print_state(f) in PRINT_WAITING and "adventure has been saved" in f.text)
    d.post("ch5_saved")
    yield from d.mash_until(lambda f: game.map_name(f) == "MAP_SKY_GUILD_CREW_ROOM_CH6")
    d.post("ch5_next_chapter", (game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(60)


def _peak(d):
    game = d.run.game
    yield from d.mash_until(lambda f: game.in_dungeon(f) and game.dungeon_location(f)[1] == 1)
    d.post("peak_start")
    yield from d.mash_until(lambda f: game.in_dungeon(f) and game.input_waits(f) > 0)
    yield from _walk_run(d, "peak_")
    d.post("left_peak")


def peak(run):
    """Mt. Bristle Peak from its debug boot (a level-1 team): the cutscene,
    then at Drowzee until the dungeon ends (the team faints); EVENT_M03_07A
    (m03a0701, the morning's save) to free roam in the crew room
    ("faint_free"), reset and Continue ("faint_continued"); out of the
    crew room: EVENT_M03_07B (the address, m03a0702) to free roam on B2F
    ("faint_b2f_free", run.data: the map)."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: run.game.in_dungeon(f))
    yield from _peak(d)
    yield from ch3_story(d, lambda f: False, free_frames=30)
    d.post("faint_free", game.map_name(d.f))
    yield from d.idle(30)
    yield from d.reset_and_continue("faint_continued", lambda f: game.ground_free(f))
    yield from d.idle(20)
    yield from ch3_walk(d, "LEFT", 400, lambda f: not game.ground_free(f))
    yield from ch3_settle(d)
    d.post("faint_b2f_free", game.map_name(d.f))
    yield from d.idle(30)
    # double back east from the main hall: the crew quarters' corridor, Sunflora's
    # and Bidoof's rooms, back to B2F (ch3_crew_quarters)
    tour = []
    run.data["crew_tour"] = tour
    def leg():
        tour.append((game.map_name(d.f), tuple(round(v, 1) for v in game.hero_tile(d.f))))
    leg()
    yield from ch3_goto(d, None, 35.5)                   # the row B2F's east entry uses
    yield from ch3_through(d, 82, None)                  # B2F's east exit
    leg()
    yield from ch3_goto(d, 16.5, None)
    yield from ch3_through(d, None, 14)                  # the north door
    leg()
    d.post("sunflora_room")
    yield from d.idle(20)
    yield from ch3_through(d, None, 34)                  # back out
    leg()
    yield from ch3_through(d, None, 34)                  # the south door
    leg()
    d.post("bidoof_room")
    yield from d.idle(20)
    yield from ch3_through(d, None, 13)                  # back out
    leg()
    yield from ch3_goto(d, None, 25.5)                   # the row the corridor's west entry uses
    yield from ch3_through(d, -2, None)                  # the west exit
    leg()
    d.post("crew_quarters_done", [m for m, _ in tour[1:]])
    yield from d.idle(30)
    # up to B1F: the Job Bulletin Board and the Outlaw Notice Board (ch3_job_boards)
    boards = []
    run.data["board_legs"] = boards
    def bleg():
        boards.append((game.map_name(d.f), tuple(round(v, 1) for v in game.hero_tile(d.f))))
    yield from ch3_goto(d, 60, None)
    yield from ch3_goto(d, None, 31.5)
    yield from ch3_goto(d, 40.5, None)
    yield from ch3_through(d, None, 9)                   # B2F's north exit
    bleg()
    # the boards are 5x5 objects (top-left (31.5, 22.5) / (55.5, 22.5)): talk
    # from the row under them, facing up
    for name, x in (("job_board", 31.5), ("outlaw_board", 57.5)):
        yield from ch3_goto(d, None, 28.5)
        yield from ch3_goto(d, x, None)
        yield from d.hold("UP", 40)                      # up against the board, facing it
        bleg()
        d.post(name)
        yield from d.press("UP+A", 4, 60)                # A with Up held: talk to what is above
        yield from d.idle(60)
        # B closes the board's list (a window darkening the top of the screen);
        # one B too many would open the field menu
        for _ in range(8):
            if float((np.array(d.f.fb)[4:40, 16:224].max(axis=2) < 56).mean()) <= 0.4:
                break
            yield from d.press("B", 4, 30)
        yield from ch3_settle(d)
    d.post("boards_done")
    yield from d.idle(30)
    # the field menu (a tap of B): EoS's entries and panel (ch3_field_menu)
    yield from d.press("B", 4, 40)
    d.post("field_menu")
    yield from d.idle(30)
    yield from d.press("B", 4, 30)
    yield from d.idle(30)


CH2_BOX_DELAY = 20   # frames a waiting box stays up before the A press
CH2_IDLE_A = 300     # frames with no box (a menu, the save prompt) before A every 60
CH2_DUNGEON_LIMIT = 12000  # frames in Drenched Bluff before the driver gives up
CH2_FIGHT_FRAMES = 5000    # then the leader is left 1 HP


def ch2_story(d, stop):
    """Chapter 2's story presses until stop(f): A 20 frames into each waiting
    box (CH2_BOX_DELAY); the team's name (after "good name for us": START, A
    on END, Up to Yes, A); A now and then when no box is up (the save
    prompts); free roam on B2F (after "HOORAY!"): walk up off the address's
    spot. Posts "team_named", "free_roam" and "free_roam_left"."""
    game = d.game
    waiting, idle, seen = None, 0, set()
    while True:
        f = yield from d.step(0)
        if stop(f):
            return f
        if game.print_state(f) in PRINT_WAITING:
            idle = 0
            text = f.text
            if waiting is None:
                waiting = d.n
                for key in ("good name for us", "HOORAY!"):
                    if key in text:
                        seen.add(key)
            if d.n - waiting >= CH2_BOX_DELAY:
                yield from d.press("A", 4, 4)
                waiting = None
            continue
        waiting = None
        idle += 1
        if "good name for us" in seen and "team_named" not in d.run.events and idle > 150:
            # Red's team name keyboard (RENAME_TEAM): END, then Yes (the cursor starts on No)
            yield from d.press("START", 4, 40)
            yield from d.press("A", 4, 60)
            yield from d.press("UP", 4, 30)
            yield from d.press("A", 4, 20)
            d.post("team_named")
            idle = 0
            continue
        if "HOORAY!" in seen and "free_roam_left" not in d.run.events and idle > 300:
            d.post("free_roam")
            yield from d.hold("UP", 40)   # onto UM02's trigger above the address's spot
            d.post("free_roam_left")
            idle = 0
            continue
        if idle > CH2_IDLE_A and idle % 60 == 0:
            yield from d.press("A", 4, 4)


def ch2(run):
    """Chapter 2 from its start (DEBUG_BOOT_EVENT=SKY_CH2_START, the level-1
    debug team): the boot presses, then the story (ch2_story); after the
    good night's save, reset and Continue (the morning); on to Drenched
    Bluff, where the leader stands and attacks forward (A every 40 frames)
    until the team faints; the faint path's scenes to the morning's save,
    reset and Continue, back to the bluff. Posts "dungeon_1" / "dungeon_2" on
    entering the dungeon, "fainted" when the first run is over,
    "goodnight_continued" / "faint_continued" (run.data: the map) after the
    resets."""
    d = D(run)
    game = run.game
    saved = lambda f: game.print_state(f) in PRINT_WAITING and "adventure has been saved" in f.text  # noqa: E731
    yield from d.mash_until(lambda f: (game.map_name(f) or "").startswith("MAP_SKY_GUILD"))
    d.post("ch2_first_map")
    yield from ch2_story(d, saved)
    d.post("goodnight_saved")
    yield from d.idle(30)
    yield from d.reset_and_continue("goodnight_continued")
    yield from ch2_story(d, lambda f: game.in_dungeon(f))
    d.post("dungeon_1")
    start, weakened = d.n, False
    while game.in_dungeon(d.f) and d.n - start < CH2_DUNGEON_LIMIT:
        if not weakened and d.n - start > CH2_FIGHT_FRAMES:
            # still standing (whether the foes win depends on the frame each
            # press lands on): leave the leader 1 HP, so the next hit ends it
            base = d.f.u32(run.syms["gDungeon"])
            info = d.f.u32(d.f.u32(base + game._dungeon_offsets(d.f)[0]) + 0x70)
            run.emu.write(info + 0xE, struct.pack("<h", 1))   # EntityInfo.HP
            weakened = True
        if game.print_state(d.f) in PRINT_WAITING:
            yield from d.press("A", 4, 8)
        else:
            yield from d.press("A", 4, 36)
    d.post("fainted")
    yield from ch2_story(d, saved)
    d.post("faint_saved")
    yield from d.idle(30)
    yield from d.reset_and_continue("faint_continued")
    yield from ch2_story(d, lambda f: game.in_dungeon(f))
    d.post("dungeon_2")
    yield from d.idle(60)


CH3_BOX_DELAY = 20    # frames a waiting box or menu stays up before the A press
CH3_IDLE_A = 200      # frames with no box (out of free roam) before A every 60
CH3_LIMIT = 20000     # frames one stretch of story may take before the driver gives up


def ch3_story(d, stop, free_frames=None, limit=CH3_LIMIT):
    """Chapter 3's story presses until stop(f), or (free_frames) until the
    game has been in free roam that many frames: A 20 frames into each
    waiting box and menu (the save prompts: Yes), A every 60 frames when
    nothing is up out of free roam. Returns the frame, or None on the limit
    (posts "ch3_stuck")."""
    game = d.game or d.run.game
    waiting, idle, free, start = None, 0, 0, d.n
    while d.n - start < limit:
        f = yield from d.step(0)
        if stop(f):
            return f
        free = free + 1 if game.ground_free(f) else 0
        if free_frames is not None and free >= free_frames:
            return f
        if game.print_state(f) in PRINT_WAITING or game.print_state(f) == 4:
            idle = 0
            if waiting is None:
                waiting = d.n
            if d.n - waiting >= CH3_BOX_DELAY:
                yield from d.press("A", 4, 4)
                waiting = None
            continue
        waiting = None
        idle += 1
        if idle > CH3_IDLE_A and idle % 60 == 0 and not free:
            yield from d.press("A", 4, 4)
    d.post("ch3_stuck", game.map_name(d.f))
    return None


def ch3_settle(d):
    """On after a map change or a scene, until free roam (20 frames)."""
    return (yield from ch3_story(d, lambda f: False, free_frames=45))


def ch3_goto(d, tx=None, ty=None, stop=None, limit=400, tol=0.3):
    """Walk the hero to (tx, ty) (tiles): x first, then y. False when
    stop(f) or when stuck."""
    game = d.run.game
    for axis, goal in ((0, tx), (1, ty)):
        if goal is None:
            continue
        for _ in range(limit):
            v = game.hero_tile(d.f)[axis]
            if abs(v - goal) <= tol:
                break
            if axis == 0:
                keys = "RIGHT" if goal > v else "LEFT"
            else:
                keys = "DOWN" if goal > v else "UP"
            f = yield from d.step(keys)
            if stop and stop(f):
                return False
        else:
            return False
    yield from d.idle(2)
    return True


def ch3_through(d, x=None, y=None):
    """Walk to (x, y) (x first) until the map changes, then settle."""
    game = d.run.game
    m0 = game.map_name(d.f)
    moved = lambda f: game.map_name(f) != m0  # noqa: E731
    if (yield from ch3_goto(d, x, None, stop=moved)):
        yield from ch3_goto(d, None, y, stop=moved)
    yield from ch3_settle(d)


def ch3_walk(d, keys, frames, stop):
    for _ in range(frames):
        f = yield from d.step(keys)
        if stop(f):
            return f
    return None


def ch3(run):
    """Chapter 3 from its start (DEBUG_BOOT_EVENT=SKY_CH3_START): the card,
    the morning and its save; reset and Continue (the crew room); the
    address, EVENT_M03_01B to Treasure Town; free roam: the detour (the
    square's east edge), the Kecleon brothers (their shop, then
    EVENT_M03_03), the square (EVENT_M03_04), the guild by the crossroads,
    Bidoof on B1F (EVENT_M03_05_06) into Mt. Bristle. Posts "ch3_first_map",
    "morning_free", "morning_continued" (run.data: the map), "b2f_free",
    "square_free", "detour_done", "west_free", "kecleon_shop" (the shop's
    first box), "kecleon_done", "vision_done", "guild_b1f", "bidoof_talk",
    "bristle_entered"; "ch3_stuck" when a stretch runs out of frames."""
    d = D(run)
    game = run.game
    not_free = lambda f: not game.ground_free(f)  # noqa: E731
    yield from d.mash_until(lambda f: (game.map_name(f) or "").startswith("MAP_SKY"))
    d.post("ch3_first_map")
    yield from ch3_story(d, lambda f: False, free_frames=30)
    d.post("morning_free")
    yield from d.idle(30)
    yield from d.reset_and_continue("morning_continued", lambda f: game.ground_free(f))
    yield from d.idle(20)
    # the crew room's exit: the address (c00a0101), B2F's triggers: EVENT_M03_01B
    yield from ch3_walk(d, "LEFT", 400, not_free)
    yield from ch3_settle(d)
    d.post("b2f_free")
    yield from ch3_walk(d, "UP", 200, not_free)
    yield from ch3_settle(d)
    d.post("square_free")
    # stand still a moment: the townsfolk's idle animations (ch3_npc_idle)
    yield from d.idle(30)
    d.post("square_idle")
    yield from d.idle(70)
    # the square's east edge: "The Kecleon Market isn't over this way."
    yield from ch3_walk(d, "RIGHT", 400, not_free)
    yield from ch3_settle(d)
    d.post("detour_done")
    # west to Kecleon Market: talk to the green brother (his shop), then B out
    yield from ch3_goto(d, None, 26.5)
    yield from ch3_through(d, -2, None)
    # Sharpedo Bluff and back (town west's left exit; ch3_sharpedo)
    yield from ch3_through(d, -2, None)
    d.post("sharpedo", game.map_name(d.f))
    yield from d.idle(30)
    yield from ch3_through(d, 64, None)
    d.post("sharpedo_back", game.map_name(d.f))
    yield from ch3_goto(d, None, 26.5)
    yield from ch3_goto(d, 41.5, None)
    yield from ch3_goto(d, None, 21.5)
    yield from d.hold("UP", 3)
    yield from d.press("A", 4, 30)
    for _ in range(60):
        if game.print_state(d.f) in (4, 7, 8, 9) or not game.ground_free(d.f):
            break
        yield from d.idle(10)
    d.post("kecleon_shop")
    for _ in range(6):
        yield from d.idle(60)
        yield from d.press("B", 4, 30)
    yield from ch3_settle(d)
    d.post("kecleon_done")
    # back to the square: EVENT_M03_04 (Drowzee, the vision)
    yield from ch3_goto(d, None, 26.5)
    yield from ch3_through(d, 70, None)
    yield from ch3_goto(d, None, 26.5)
    yield from ch3_goto(d, 40, None, stop=not_free)
    yield from ch3_settle(d)
    d.post("vision_done")
    # the crossroads, the guild's entrance, 1F, B1F
    yield from ch3_goto(d, None, 26.5)
    yield from ch3_through(d, 85, None)
    yield from ch3_through(d, 27, 0)
    yield from ch3_through(d, 30, 15)
    yield from ch3_through(d, 25.5, 18)
    d.post("guild_b1f", game.map_name(d.f))
    # Bidoof (m03a0501): "Yes" -> EVENT_M03_05_06 -> Mt. Bristle
    yield from ch3_goto(d, None, 25.5)
    yield from ch3_goto(d, 56.5, None)
    yield from d.hold("RIGHT", 3)
    yield from d.press("A", 4, 30)
    d.post("bidoof_talk")
    for _ in range(40):
        yield from d.press("A", 4, 26)
        if not game.ground_free(d.f) and game.print_state(d.f) not in (4, 7, 8, 9):
            break
    yield from ch3_story(d, lambda f: game.in_dungeon(f))
    d.post("bristle_entered")
    yield from d.idle(600)
    yield from _quicksave_and_resume(d)


def _quicksave(d):
    """Quicksave from the dungeon's menu: Rest (the sixth entry) > Quicksave >
    Yes, then on to the save's last message."""
    game = d.game
    yield from d.press("B", 4, 60)
    for _ in range(5):
        yield from d.press("DOWN", 4, 20)
    yield from d.press("A", 4, 50)          # Rest
    yield from d.press("A", 4, 90)          # Quicksave: the question
    yield from d.press("UP", 4, 20)         # (the cursor starts on No)
    yield from d.press("A", 4, 20)
    yield from d.mash_until(lambda f: not game.in_dungeon(f) and "has been saved" in (f.text or ""),
                            limit=3000)
    yield from d.idle(60)


def _quicksave_snapshot(d):
    """What a quicksave has to bring back, and the heap in use."""
    game, f = d.game, d.f
    mons = lambda wild: [(m["species"], m["level"], m["hp"], m["pos"])  # noqa: E731
                         for m in game.pokemon(f, wild=wild)]
    return dict(place=game.dungeon_location(f), team=mons(False), wild=mons(True),
                items=sorted(game.floor_items(f)),
                heap=f.u32(game.syms["sHeapUsedBytes"]))


def _quicksave_and_resume(d):
    """Quicksave on the floor, reset, resume it and quicksave again. Posts
    "quicksave_start" (run.data: the snapshot), "quicksaved",
    "quicksave_resumed" (the snapshot), "quicksaved_again"."""
    game = d.game
    playing = lambda f: game.in_dungeon(f) and game.input_waits(f) > 0  # noqa: E731
    yield from d.wait_control(nudge=60)
    d.post("quicksave_start", _quicksave_snapshot(d))
    yield from _quicksave(d)
    d.post("quicksaved")
    d.run.emu.reset()
    d.base = d.n
    yield from d.mash_until(playing)
    yield from d.wait_control(nudge=60)
    d.post("quicksave_resumed", _quicksave_snapshot(d))
    yield from _quicksave(d)
    d.post("quicksaved_again")
    yield from d.idle(30)


JUKEBOX_PER_PAGE = 6


def jukebox(run):
    """Top menu > Other > Sky Jukebox, then play every track for a moment.

    Stores [(track index, BGM song header, rms, peak)] in run.data["jukebox"]."""
    d = D(run)
    nav = dict(BOOT)  # A at 1800 skips the Shaymin opening, START at 2100 the title
    nav.update({2100: "START", 2550: "DOWN", 2600: "A", 2700: "DOWN", 2750: "A"})

    def keys(n):
        for s in range(HOLD):
            if n - s in nav:
                return keymask(nav[n - s])
        return 0
    jb = run.syms["sJukebox"]
    while True:
        f = yield from d.step(keys(d.n + 1))
        if 0x02000000 <= f.u32(jb) < 0x02040000:
            break
        if d.n > 4000:
            d.post("jukebox_missing")
            yield from d.idle(1)
            return
    yield from d.idle(60)
    d.post("jukebox_open")
    tracks = run.game.jukebox_tracks
    bgm = run.syms["gMPlayInfo_BGM"]
    out = []
    for page in range((len(tracks) + JUKEBOX_PER_PAGE - 1) // JUKEBOX_PER_PAGE):
        rows = min(JUKEBOX_PER_PAGE, len(tracks) - page * JUKEBOX_PER_PAGE)
        for row in range(rows):
            yield from d.press("A", 4, 16)
            run.emu.audio()
            yield from d.idle(50)
            _, rms, peak = run.emu.audio()
            hdr = d.f.u32(bgm)
            status = d.f.u32(bgm + 4)
            out.append((page * JUKEBOX_PER_PAGE + row, hdr, status, rms, peak))
            yield from d.press("DOWN", 4, 8)
        yield from d.press("RIGHT", 4, 10)
    d.post("jukebox_done", out)
    yield from d.idle(1)


def cg_gallery(run):
    """Top menu > Other > CG Gallery (src/sky_cg_gallery.c): the list, A (the
    first CG), RIGHT (the second), B (the list), B (out to the top menu).
    Posts gallery_menu (the Other window, before), gallery_open, gallery_view0,
    gallery_view1, gallery_list, gallery_closed; run.data has the frames
    (fb arrays) and sGallery->shown at each view."""
    d = D(run)
    nav = dict(BOOT)
    nav.update({2100: "START", 2550: "DOWN", 2600: "A"})

    def keys(n):
        for s in range(HOLD):
            if n - s in nav:
                return keymask(nav[n - s])
        return 0
    gal = run.syms["sGallery"]
    while d.n < 2690:
        yield from d.step(keys(d.n + 1))
    d.post("gallery_menu", d.f.fb.copy())
    # the Other window (no save): Adventure Log, Sky Jukebox, CG Gallery, Exit
    yield from d.press("DOWN", 4, 30)
    yield from d.press("DOWN", 4, 30)
    yield from d.press("A", 4, 1)
    for _ in range(200):
        yield from d.step(0)
        if 0x02000000 <= d.f.u32(gal) < 0x02040000:
            break
    else:
        d.post("gallery_missing")
        yield from d.idle(1)
        return
    yield from d.idle(30)
    d.post("gallery_open", d.f.fb.copy())
    shown = lambda: d.f.s8(d.f.u32(gal) + 2)   # sGallery->shown (struct SkyCgGallery's third byte)
    yield from d.press("A", 4, 40)
    d.post("gallery_view0", (shown(), d.f.fb.copy()))
    yield from d.press("RIGHT", 4, 40)
    d.post("gallery_view1", (shown(), d.f.fb.copy()))
    yield from d.press("B", 4, 30)
    d.post("gallery_list", d.f.fb.copy())
    yield from d.press("B", 4, 1)
    for _ in range(120):
        yield from d.step(0)
        if d.f.u32(gal) == 0:
            break
    yield from d.idle(40)
    d.post("gallery_closed", (d.f.u32(gal), d.f.fb.copy()))
    yield from d.idle(1)


# gSkyOpeningScene: the Shaymin scene (1), then the 13 GBA scenes (EoS's 13;
# of its logo scene only the field, events/sky/opening.cfg)
OPENING_SCENES = range(1, 15)
SCENE_BIDOOF = 6
SCENE_TITLE = 0xFE           # SKY_OPENING_SCENE_TITLE (include/sky_story.h)


def _opening_sample(run, d, log):
    """Every 30 frames: (frame, scene, BGM header, status, clock, rms, peak)."""
    if d.n % 30 == 0:
        _, rms, peak = run.emu.audio()
        bgm = run.syms["gMPlayInfo_BGM"]
        log.append((d.n, d.f.u8(run.syms["gSkyOpeningScene"]), d.f.u32(bgm), d.f.u32(bgm + 4),
                    d.f.u32(bgm + 12), rms, peak))


def opening(run):
    """EoS's whole opening with no input after the health warning (START at
    600), then START at the title. Posts "title" and "title_start"; stores
    the scenes in order (run.data["opening_scenes"]: (scene, first frame))
    and the music every 30 frames (run.data["opening_audio"])."""
    d = D(run)
    scene = run.syms["gSkyOpeningScene"]
    log, seq = [], []
    run.data["opening_audio"] = log
    run.data["opening_scenes"] = seq
    while True:
        f = yield from d.step("START" if 600 <= d.n + 1 < 606 else 0)
        _opening_sample(run, d, log)
        s = f.u8(scene)
        if not seq or seq[-1][0] != s:
            seq.append((s, d.n))
        if s == SCENE_TITLE:
            break
        if d.n > 9500:
            d.post("no_title")
            break
    d.post("title")
    for _ in range(150):
        yield from d.step(0)
        _opening_sample(run, d, log)
    d.post("title_start")
    yield from d.press("START", 6, 0)
    yield from d.idle(400)
    d.post("after_title")
    yield from d.idle(1)


def opening_skip(run):
    """START in the middle of the opening (Bidoof's scene), then START at the
    title. Posts "skip", "after_skip" and "skip_menu" (the top menu is up)."""
    d = D(run)
    scene = run.syms["gSkyOpeningScene"]
    frame = run.syms["gSkyOpeningFrame"]
    while True:
        f = yield from d.step("START" if 600 <= d.n + 1 < 606 else 0)
        if f.u8(scene) == SCENE_BIDOOF and f.u16(frame) >= 60:
            break
        if d.n > 6000:
            d.post("no_scene")
            yield from d.idle(1)
            return
    d.post("skip")
    yield from d.press("START", 6, 0)
    yield from d.idle(400)
    d.post("after_skip")
    # START at the title: the top menu
    yield from d.press("START", 6, 0)
    yield from d.idle(400)
    d.post("skip_menu")
    yield from d.idle(1)


# The debug menu's Scenes (src/sky_debug_scene.c): (EoS script, the scene's
# map, the next scene's map: the story goes on from there)
SCENE_JUMPS = [("m02a0111", "MAP_SKY_GUILD_CREW_ROOM", "MAP_SKY_GUILD_CREW_ROOM_NIGHT"),
               # chapters 6 and 7: scenes in lists that branch on the scenario (the
               # script jumps into the list at the scene)
               ("m06a0501", "MAP_SKY_GUILD_B2F_CH6", "MAP_SKY_GUILD_B2F_CH3"),
               ("m08a1101", "MAP_SKY_MT_HORN", "MAP_SKY_MT_HORN_CH3"),
               ("m03a1308", "MAP_SKY_TIME_FLOW", "MAP_SKY_STORM_CLOUDS")]


def scene_index(name):
    """the scene's place in the generated list (tools/make_sky_debug_scenes.py)"""
    import os
    import re
    from game import ROOT
    path = os.path.join(ROOT, "build", "pmd_red", "gen", "sky", "sky_debug_scenes.h")
    rows = [l for l in open(path, encoding="utf-8") if re.match(r'\s*\{ \d+, _\("', l)]
    return next(i for i, l in enumerate(rows) if f'_("{name} ' in l)


def debug_scenes(run):
    """From chapter 3's crew room: Start, Scenes, a scene; on with the story
    until the next scene's map (SCENE_JUMPS), then the next jump from the
    free roam the story reaches. Posts "scenes_free", "jump_<name>" (the
    choice made), "jump_<name>_done"; run.data["jump_<name>"]: the maps in order."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: (game.map_name(f) or "").startswith("MAP_SKY"))
    yield from ch3_story(d, lambda f: False, free_frames=30)
    d.post("scenes_free")
    for name, scene_map, next_map in SCENE_JUMPS:
        yield from d.idle(20)
        idx = scene_index(name)
        yield from d.press("START", 4, 40)               # the debug menu
        yield from d.press("A", 4, 30)                   # Scenes (its first entry)
        for _ in range(idx // 10):
            yield from d.press("RIGHT", 4, 12)           # the scene's page
        for _ in range(idx % 10):
            yield from d.press("DOWN", 4, 8)
        maps = []
        run.data[f"jump_{name}"] = maps
        d.post(f"jump_{name}")
        if name == SCENE_JUMPS[-1][0]:
            yield from d.press("R", 4, 30)               # the scene's details
            d.post(f"info_{name}")
            yield from d.idle(10)
            yield from d.press("B", 4, 30)               # back to the list
        yield from d.press("A", 4, 4)

        def seen(f, maps=maps, next_map=next_map):
            m = game.map_name(f)
            if m and (not maps or maps[-1] != m):
                maps.append(m)
            return next_map in maps and scene_map in maps
        yield from ch3_story(d, seen)
        d.post(f"jump_{name}_done")
        # to the next free roam for the next jump
        yield from ch3_story(d, lambda f: False, free_frames=30)
    d.post("scenes_done")
    yield from d.idle(30)


def sentry_perfect(run):
    """Loudred's sentry duty (DEBUG_BOOT_EVENT=SKY_SENTRY_DUTY_EVENT) answered
    right every round: the cursor steered to the right panel (gSkySentry's
    answer, offset 4; cursor 5) and A; the story presses otherwise. The
    perfect result's scene (c00a1701: the confetti, the rewards) follows."""
    d = D(run)
    game = run.game
    addr = game.syms["gSkySentry"]
    while True:
        f = yield from d.step(0)
        raw = f.read(addr, 8)
        answer, cursor = raw[4], raw[5]
        playing = f.read(addr + 13, 1)[0]   # showFoot: a round is on (A already counts)
        if playing:
            key = "RIGHT" if cursor < answer else "LEFT" if cursor > answer else "A"
            yield from d.press(key, 4, 8)
        else:
            yield from d.step(story_keys(d.n + 1 - d.base))


def ch4(run):
    """Chapter 4 from its start (DEBUG_BOOT_EVENT=SKY_CH4_START, scenario (5, 0)):
    the card, the morning and its save; reset and Continue (the crew room); out
    of the crew room: EVENT_M04_01 (Loudred, the gate's flashback, the tunnel,
    the sentry post), the sentry-duty mini-game (A every 60 frames: some
    answers right, some wrong, some out of time), Chatot's results, the night,
    the next morning (5, 5) in the crew room; off the bed and back on (its save
    prompt, "Don't save"). Posts "ch4_first_map", "ch4_morning_free",
    "ch4_morning_continued", "ch4_sentry_start", "ch4_day5_free", "ch4_bed_off",
    "ch4_bed_on"; "ch3_stuck" when a stretch runs out of frames."""
    d = D(run)
    game = run.game
    not_free = lambda f: not game.ground_free(f)  # noqa: E731
    yield from d.mash_until(lambda f: (game.map_name(f) or "").startswith("MAP_SKY"))
    d.post("ch4_first_map")
    yield from ch3_story(d, lambda f: False, free_frames=30)
    d.post("ch4_morning_free")
    yield from d.idle(30)
    yield from d.reset_and_continue("ch4_morning_continued", lambda f: game.ground_free(f))
    yield from d.idle(20)
    # the crew room's exit at (5, 0): EVENT_M04_01
    yield from ch3_walk(d, "LEFT", 400, not_free)
    d.post("ch4_sentry_start")
    f = yield from ch3_story(d, lambda f: game.scenario(f) == (5, 5) and game.ground_free(f),
                             free_frames=None, limit=40000)
    d.post("ch4_day5_free")
    yield from d.idle(60)
    # woken on the bed (entry 2): its save (EoS G01P07A enter04) is not asked at every step
    # on it, but on stepping off and back on (DEC-138); "Don't save"
    asked = lambda f: "save your adventure" in (f.text or "")  # noqa: E731
    seen = False
    for _ in range(50):
        yield from d.hold("LEFT", 1)
        seen = seen or asked(d.f)
    d.post("ch4_bed_off", (game.hero_tile(d.f), seen))
    for _ in range(80):
        yield from d.hold("RIGHT", 1)
        if asked(d.f):
            break
    yield from d.idle(40)
    d.post("ch4_bed_on", (game.hero_tile(d.f), asked(d.f)))
    yield from d.press("DOWN", 4, 20)
    yield from d.press("A", 4, 60)
    yield from d.idle(30)


def recycle(run):
    """Spinda's Café's Recycle Shop: Apples (6 in the toolbox, 2 in storage) traded for an Oran Berry,
    4 more picked for a Prize Ticket, redeemed on the spot: the draw, and out."""
    import os
    from PIL import Image
    d = D(run)
    game = run.game
    out = os.environ.get("RECYCLE_SHOTS")
    seen = []

    def shot(name):
        if out:
            Image.fromarray(d.f.fb).resize((480, 320), 0).save(os.path.join(out, name + ".png"))

    def text():
        t = game.textbox_text(d.f) or ""
        if t and (not seen or seen[-1] != t):
            seen.append(t)
        return t

    def reach(want, name, keys="A", limit=30):
        """Tap keys until a box holds want (each try after the text has printed)."""
        for _ in range(limit):
            yield from d.idle(50)
            if want in text().replace("~27", "'").replace("~2c", ",").replace("\n", " "):
                yield from d.idle(60)
                shot(name)
                d.post("recycle_" + name, text())
                return
            yield from d.press(keys, 4, 20)
        shot(name + "_missed")
        d.post("recycle_missed", name)

    yield from d.mash_until(lambda f: game.map_name(f) in CROSSROADS and game.ground_free(f))
    yield from ch3_settle(d)
    inv = d.f.u32(d.f.syms["gTeamInventoryRef"])
    for slot in range(6):                                # 82: Apple
        d.f.emu.write(inv + slot * 4, bytes((1, 1, 82, 0)))
    d.f.emu.write(inv + 0xC0 + 82, bytes((2,)))
    yield from ch3_goto(d, None, 24.5)
    yield from ch3_goto(d, 12.5, None)
    yield from ch3_goto(d, None, 28.5)
    yield from ch3_through(d, 18, None)
    yield from ch3_settle(d)
    yield from ch3_goto(d, None, 23.5)
    yield from ch3_goto(d, 54, None)                     # below Wynaut's side of the counter
    yield from d.hold("UP", 30)
    yield from d.press("UP+A", 4, 90)
    yield from reach("why not?", "welcome")
    yield from d.press("A", 4, 30)                       # Recycle
    yield from reach("Select the item you want", "select")
    yield from d.press("A", 4, 90)
    shot("list")
    yield from d.press("A", 4, 20)                       # the Oran Berry
    yield from reach("You want this", "want")
    yield from d.press("A", 4, 30)                       # Yes
    yield from reach("Here's your", "thanks")
    yield from reach("received", "received")
    yield from reach("recycle anything else", "again")   # (a bonus ticket's boxes pass with A / Redeem)
    yield from d.press("A", 4, 30)                       # Yes
    yield from reach("Select the item you want", "select2")
    yield from d.press("A", 4, 90)
    yield from d.press("DOWN", 4, 30)
    shot("list_ticket")
    yield from d.press("A", 4, 20)                       # the Prize Ticket
    yield from reach("You want this", "want_ticket")
    yield from d.press("A", 4, 30)
    yield from reach("select which items", "pick_ask")
    yield from d.press("A", 4, 90)
    shot("pick")
    for _ in range(3):
        yield from d.press("A", 4, 20)
    yield from d.idle(30)
    shot("picked3")
    yield from d.press("A", 4, 40)                       # the fourth: confirm
    yield from reach("Will you recycle these", "confirm")
    yield from d.press("A", 4, 30)
    yield from reach("redeem that", "redeem")
    yield from d.press("A", 4, 30)                       # Redeem
    yield from reach("color card", "cards")
    yield from d.press("A", 4, 30)                       # Red
    yield from reach("Right! Red!", "red")
    yield from reach("received", "prize", limit=60)
    yield from reach("anything else", "after_draw")
    d.post("recycle_bag", game.bag_items(d.f))
    d.post("recycle_storage", game.storage_items(d.f))
    d.post("recycle_texts", " | ".join(seen))
    for _ in range(12):
        yield from d.press("B", 4, 60)
        text()
        if game.ground_free(d.f):
            break
    shot("left")
    d.post("recycle_left", game.ground_free(d.f))

    # A second visit: 100 trades done (every Offer unlocked, one drawn) and a Silver Ticket in the bag.
    cafe = d.f.syms["gSpindaCafeData"]                   # u16 trades, u8, u8, u8 offer, u16 day at 6
    d.f.emu.write(cafe, bytes((100, 0)))
    d.f.emu.write(cafe + 6, bytes((0xFF, 0xFF)))
    d.f.emu.write(inv + 47 * 4, bytes((1, 0, 241, 0)))
    yield from d.idle(30)
    yield from d.hold("UP", 10)
    yield from d.press("A", 4, 90)
    yield from reach("why not?", "welcome2")
    yield from d.press("A", 4, 30)                       # Recycle
    yield from reach("new Offer", "offer_news")
    yield from d.press("A", 4, 30)                       # Offer
    yield from reach("Select the item you want", "offer_select")
    yield from d.press("A", 4, 90)
    shot("offer_list")
    for i in range(4):
        yield from d.idle(7)
        shot(f"offer_list{i}")
    yield from d.press("B", 4, 30)
    yield from reach("trade with?", "offer_back", keys="B")
    yield from d.press("B", 4, 30)                       # out of the trade menu
    yield from reach("anything else?", "main_again", keys="B")
    yield from d.press("DOWN", 4, 20)                    # Prize Ticket
    yield from d.press("A", 4, 30)
    yield from reach("Big Treasure", "draw_ask")
    yield from d.press("A", 4, 30)                       # Yes
    yield from reach("Select which Ticket", "ticket_menu")
    yield from d.press("A", 4, 30)                       # the Silver Ticket
    yield from reach("Draw a Silver Ticket?", "draw_silver")
    yield from d.press("A", 4, 30)
    yield from reach("color card", "cards2")
    yield from d.press("DOWN", 4, 20)
    yield from d.press("A", 4, 30)                       # Blue
    yield from reach("Right! Blue!", "blue")
    yield from reach("received", "prize2", limit=60)
    yield from reach("anything else", "after_draw2")
    d.post("recycle_bag2", game.bag_items(d.f))
    for _ in range(12):
        yield from d.press("B", 4, 60)
        text()
        if game.ground_free(d.f):
            break
    d.post("recycle_end", game.ground_free(d.f))
    yield from d.idle(30)


def farther(run):
    """The crossroads' list once chapter 12 is done (DEBUG_BOOT_EVENT=
    SKY_FREE_ROAM_DEBUG_EVENT DEBUG_BOOT_SCENARIO=16,4): east, "Farther
    places..." (the second page, UP twice), then Mt. Horn (the second). Posts
    "farther_list" (the submenu's text) and "farther_dungeon"."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: game.map_name(f) in CROSSROADS and game.ground_free(f))
    yield from ch3_settle(d)
    yield from ch3_goto(d, None, 24.5)
    yield from ch3_goto(d, 43, None)
    for _ in range(12):
        yield from d.hold("RIGHT", 40)
        if "Where would" in (d.f.text or ""):
            break
    yield from d.idle(30)
    for k in ("RIGHT", "UP", "UP", "A"):   # the second page
        yield from d.press(k, 4, 30)
    yield from d.idle(60)
    d.post("farther_list")
    yield from d.press("DOWN", 4, 30)
    yield from d.press("A", 4, 30)
    yield from d.mash_until(lambda f: game.in_dungeon(f))
    yield from d.idle(30)
    d.post("farther_dungeon")
    yield from d.idle(60)


# Shaymin's Delivery Service and Spinda's replies (include/sky_delivery.h)
ITEM_SKY_GIFT = 504
GIFT_SENT_OFF, GIFT_ARRIVED_OFF = 236, 238     # SKY_GIFT_SENT / _ARRIVED in gScriptVarBuffer


def _gift_var(d, off, value=None):
    addr = d.run.syms["gScriptVarBuffer"] + off
    if value is None:
        return d.f.u16(addr)
    d.run.emu.write(addr, value.to_bytes(2, "little"))


def delivery_send(run):
    """Sky Peak's village free roam (29, 11), the scenario then poked to
    (29, 31) (the service open): a Sky Gift in the bag, talk to Shaymin at the
    desk, Send it to Diglett. Posts "delivery_sent" (the texts, the sent bits,
    the bag)."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: (game.map_name(f) or "").startswith("MAP_SKY"))
    yield from ch3_story(d, _peak_roam_at(game, "MAP_SKY_SHAYMIN_VILLAGE"), free_frames=None, limit=120000)
    game.scenario(d.f)
    vid = game._var_ids["SCENARIO_MAIN"]
    info = d.f.read(run.syms["gScriptVarInfo"] + 16 * vid, 8)
    off = int.from_bytes(info[4:6], "little")
    run.emu.write(run.syms["gScriptVarBuffer"] + off, bytes([29]))
    run.emu.write(run.syms["gScriptVarBuffer"] + off + (2 if int.from_bytes(info[:2], "little") >= 4 else 1),
                  bytes([31]))
    # the first bag slot: an existing Sky Gift
    inv = d.f.u32(run.syms["gTeamInventoryRef"])
    run.emu.write(inv, bytes([1, 0]) + ITEM_SKY_GIFT.to_bytes(2, "little"))
    # the hero placed just south of Shaymin's desk (the village's paths wind
    # round; the walk there is not what this checks)
    base = d.f.u32(run.syms["gGroundLives"])
    x, y = game.hero_tile(d.f)
    pos = d.f.read(base + 0x144, 16)
    moved = b"".join(struct.pack("<i", v + round(((27.5, 41.0)[k % 2] - (x, y)[k % 2]) * 8 * 256))
                     for k, v in enumerate(struct.unpack("<4i", pos)))
    run.emu.write(base + 0x144, moved)
    yield from d.idle(30)
    yield from d.hold("UP", 30)
    yield from d.press("UP+A", 4, 60)
    said = []

    def upto(needle, limit=3000):
        for _ in range(limit):
            text = game.textbox_text(d.f)
            if text and (not said or said[-1] != text):
                said.append(text)
            if needle in text.replace("\n", " "):
                return True
            yield from d.press("A", 4, 20)
        return False

    steps = [("Send a", ()), ("Who will you send", ("A",)), ("Is it OK", ("DOWN", "DOWN", "A")),
             ("Anything else", ("A",))]
    for needle, keys in steps:
        for k in keys:
            yield from d.press(k, 4, 20)
        found = yield from upto(needle, 40)
        if not found:
            break
        yield from d.idle(60)
    yield from d.press("DOWN", 4, 20)
    yield from d.press("A", 4, 60)
    for _ in range(10):
        if game.ground_free(d.f):
            break
        yield from d.press("A", 4, 30)
    d.post("delivery_sent", (said, _gift_var(d, GIFT_SENT_OFF), game.bag_items(d.f), game.ground_free(d.f)))
    yield from d.idle(60)


def delivery_reply(run):
    """Spinda's Café with Diglett's reply waiting (the arrived bit poked):
    talking to Spinda hands it over. Posts "delivery_reply"."""
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: game.map_name(f) in CROSSROADS and game.ground_free(f))
    yield from ch3_settle(d)
    yield from ch3_goto(d, None, 24.5)
    yield from ch3_goto(d, 12.5, None)
    yield from ch3_goto(d, None, 28.5)
    yield from ch3_through(d, 18, None)
    yield from ch3_settle(d)
    yield from ch3_goto(d, None, 23.5)
    yield from ch3_goto(d, 32, None)
    _gift_var(d, GIFT_SENT_OFF, 1 << 2)
    _gift_var(d, GIFT_ARRIVED_OFF, 1 << 2)
    before = game.bag_items(d.f)
    yield from d.hold("UP", 30)
    yield from d.press("UP+A", 4, 60)
    said = []
    for _ in range(60):
        text = game.textbox_text(d.f)
        if text and (not said or said[-1] != text):
            said.append(text)
        if "Juice Bar" in text:
            break
        yield from d.press("A", 4, 40)
    d.post("delivery_reply", (said, _gift_var(d, GIFT_SENT_OFF), _gift_var(d, GIFT_ARRIVED_OFF),
                              before, game.bag_items(d.f)))
    yield from d.idle(60)


def icearc(run):
    """The ice arc (DEBUG_BOOT_EVENT=SKY_ICE_START DEBUG_BOOT_SCENARIO=29,31):
    Mr. Mime's tale, "Set out for Blizzard Island?" (Yes), Blizzard Island (20
    floors), Crevice Cave, Lower Crevice Cave and Froslass in the pit, walked
    with the team kept full, and back at the crossroads at (29, 39). Posts
    "ice_done": the dungeons entered, the lines of the scenes heard, the fight
    and where it ended."""
    d = D(run)
    game = run.game
    heard, entered = set(), []
    marks = ("Scizor", "Froslass", "Set out for Blizzard Island")

    def track(f):
        if f.text:
            heard.update(m for m in marks if m in f.text)
        return False

    def inside(dungeon):
        return lambda f: (game.in_dungeon(f) and game.dungeon_location(f)[0] == dungeon
                          and game.input_waits(f) > 0)

    def reach(cond):
        return (yield from ch3_story(d, lambda f: track(f) or cond(f), free_frames=None, limit=150000))

    fight = None
    yield from d.mash_until(lambda f: (game.map_name(f) or "").startswith("MAP_SKY"))
    ok = True
    for dungeon in (47, 48, 60):   # Blizzard Island, Crevice Cave, Lower Crevice Cave
        if dungeon == 60:   # the rest stop between (D79P21A): on to the north
            if (yield from reach(_peak_roam_at(game, "MAP_SKY_CREVICE_REST"))) is None:
                ok = False
                break
            d.post("ice_rest", (game.map_name(d.f), game.scenario(d.f)))
            yield from ch3_goto(d, 25, 33, limit=2500)   # round the statue
            yield from ch3_goto(d, 25, 18, limit=2500)
            yield from _peak_walk_exit(d, game, 28, 13)
        if (yield from reach(inside(dungeon))) is None:
            ok = False
            break
        entered.append(dungeon)
        top = (yield from _peak_climb(d, f"ice{dungeon}_"))[1]
        d.post(f"ice_floors_{dungeon}", top)
    if ok and (yield from reach(inside(22))) is not None:   # the pit
        entered.append(22)
        yield from d.idle(200)
        fight = yield from _beat_room(d)
        ok = (yield from reach(lambda f: game.map_name(f) == "MAP_SKY_CROSSROADS_PEAK"
                               and game.scenario(f) == (29, 39) and game.ground_free(f))) is not None
    d.post("ice_done", (ok, entered, sorted(heard), fight, (game.scenario(d.f), game.map_name(d.f))))
    yield from d.idle(30)


def seaarc(run):
    """The Miracle Sea arc's first day (DEBUG_BOOT_EVENT=SKY_SEA_MORNING_EVENT
    DEBUG_BOOT_SCENARIO=29,40): Sunflora, the world map, "Set out for the
    Surrounded Sea?" (Yes), its 19 floors, the Egg, back in town."""
    d = D(run)
    game = run.game
    entered = []
    yield from d.mash_until(lambda f: (game.map_name(f) or "").startswith("MAP_SKY"))
    inside = lambda f: (game.in_dungeon(f) and game.input_waits(f) > 0)  # noqa: E731
    ok = (yield from ch3_story(d, inside, free_frames=None, limit=150000)) is not None
    if ok:
        entered.append(game.dungeon_location(d.f)[0])
        d.post("sea_floors", (yield from _peak_climb(d, "sea_"))[1])
        ok = (yield from ch3_story(d, lambda f: game.map_name(f) == "MAP_SKY_TREASURE_TOWN_SQUARE"
                                   and game.ground_free(f), free_frames=None, limit=150000)) is not None
    d.post("sea_done", (ok, entered, (game.scenario(d.f), game.map_name(d.f))))
    yield from d.idle(30)


def seamiracle(run):
    """Manaphy falls ill to the end (SCENARIO 29,48): the scenes, the Miracle
    Sea, the rest stop, the Deep Miracle Sea, Gyarados and the farewell."""
    d = D(run)
    game = run.game
    entered = []
    yield from d.mash_until(lambda f: (game.map_name(f) or "").startswith("MAP_SKY"))
    inside = lambda f: (game.in_dungeon(f) and game.input_waits(f) > 0)  # noqa: E731

    def reach(cond):
        return (yield from ch3_story(d, cond, free_frames=None, limit=150000))

    ok = True
    for part in ("miracle", "deep", "seabed"):
        if part == "deep":
            ok = (yield from reach(_peak_roam_at(game, "MAP_SKY_MIRACLE_REST"))) is not None
            if not ok:
                break
            d.post("sea_rest", game.map_name(d.f))
            yield from ch3_goto(d, 25, 33, limit=2500)
            yield from ch3_goto(d, 25, 18, limit=2500)
            yield from _peak_walk_exit(d, game, 28, 13)
        if (yield from reach(inside)) is None:
            ok = False
            break
        entered.append((part, game.dungeon_location(d.f)[0]))
        d.post("sea_enter", (part, d.n, game.scenario(d.f)))
        if part == "seabed":
            yield from d.idle(200)
            d.post("sea_fight", (yield from _beat_room(d)))
        else:
            d.post(f"sea_floors_{part}", (yield from _peak_climb(d, f"sea{part}_"))[1])
    if ok:
        ok = (yield from reach(lambda f: game.map_name(f) == "MAP_SKY_TREASURE_TOWN_SQUARE"
                               and game.ground_free(f) and game.scenario(f) == (29, 52))) is not None
    d.post("sea_end", (ok, entered, (game.scenario(d.f), game.map_name(d.f))))
    yield from d.idle(30)


def aegis(run):
    """The Aegis Cave arc (DEBUG_BOOT_EVENT=SKY_AEGIS_START
    DEBUG_BOOT_SCENARIO=29,54): Team Charm's news, "Set out for Aegis
    Cave?" (Yes); at each of the three stops on through its cave and back, the
    stone marker (the first also with an empty bag), the hidden stairway and
    the Regi; then the pit, Regigigas and home."""
    import struct
    d = D(run)
    game, emu = run.game, run.emu
    inside = lambda f: (game.in_dungeon(f) and game.input_waits(f) > 0)  # noqa: E731
    at = lambda name: _peak_roam_at(game, name)  # noqa: E731
    result = {}

    def reach(cond):
        return (yield from ch3_story(d, cond, free_frames=None, limit=150000))

    def marker():
        yield from ch3_goto(d, 28, None, limit=2500)
        yield from ch3_goto(d, None, 34, limit=600)     # (stops at the marker)
        yield from d.press("UP", 4, 12)
        yield from d.press("A", 4, 30)

    def stones(f):
        base = run.syms["gTeamInventory"]
        return sum(1 for k in range(INVENTORY_SIZE)
                   if f.u32(base + 4 * k) & 1 and 545 <= f.u32(base + 4 * k) >> 16 <= 572)

    def fill(letters):
        emu.write(run.syms["gTeamInventory"],
                  b"".join(struct.pack("<BBH", 1, 1, 545 + ord(c) - ord("A")) for c in letters))

    def north(stop):
        # round the marker, then up the passage to the way on
        for x, y in ((25, None), (None, 27), (28, None)):
            yield from ch3_goto(d, x, y, limit=2500)
        yield from ch3_goto(d, None, 13, stop=lambda f: not game.ground_free(f), limit=2500)
        if (yield from reach(inside)) is None:
            return False
        result[f"{stop}_floors"] = (yield from _peak_climb(d, f"aegis{stop}_"))[1]
        return (yield from reach(at(f"MAP_SKY_AEGIS_REST{stop}"))) is not None

    def door(stop, letters):
        fill(letters)
        yield from marker()
        rest = at(f"MAP_SKY_AEGIS_REST{stop}")
        if (yield from reach(lambda f: rest(f) and game.hero_tile(f)[0] > 60)) is None:
            return False
        result[f"{stop}_open"] = stones(d.f)
        yield from ch3_goto(d, 82, None, limit=2500)
        yield from _peak_walk_exit(d, game, 82, 30)
        return True

    def room(key):
        if (yield from reach(inside)) is None:
            return False
        yield from d.idle(200)
        result[key] = yield from _beat_room(d)
        return True

    def play():
        for stop, letters in ((1, "ICE"), (2, "ROCK"), (3, "STEEL")):
            if (yield from reach(at(f"MAP_SKY_AEGIS_REST{stop}"))) is None:
                return
            result[f"{stop}_in"] = game.scenario(d.f)
            if not (yield from north(stop)):
                return
            result[f"{stop}_back"] = game.scenario(d.f)
            if stop == 1:   # an empty bag opens nothing
                yield from marker()
                if (yield from reach(at("MAP_SKY_AEGIS_REST1"))) is None:
                    return
                result["empty"] = game.hero_tile(d.f)[0]
            if not (yield from door(stop, letters)):
                return
            if not (yield from room(f"{stop}_fight")):
                return
        # the pit (scenes on the way out of Registeel's chamber), Regigigas, home
        if (yield from reach(inside)) is None:
            return
        result["pit_floors"] = (yield from _peak_climb(d, "aegispit_"))[1]
        if not (yield from room("regigigas")):
            return
        if (yield from reach(at("MAP_SKY_TREASURE_TOWN_SQUARE"))) is None:
            return
        result["home"] = game.scenario(d.f)

    yield from d.mash_until(lambda f: (game.map_name(f) or "").startswith("MAP_SKY"))
    yield from play()
    d.post("aegis_done", (result, (game.scenario(d.f), game.map_name(d.f))))
    yield from d.idle(30)


def seamornings(run):
    """One morning's scenes (SCENARIO 29,42..47) end in the crew room a step
    further on."""
    d = D(run)
    game = run.game
    start = None
    yield from d.mash_until(lambda f: (game.map_name(f) or "").startswith("MAP_SKY"))
    start = game.scenario(d.f)
    ok = (yield from ch3_story(d, lambda f: game.ground_free(f) and game.scenario(f) != start
                               and (game.map_name(f) or "").startswith("MAP_SKY_GUILD_CREW"),
                               free_frames=None, limit=120000)) is not None
    d.post("sea_morning", (ok, start, game.scenario(d.f), game.map_name(d.f)))
    yield from d.idle(30)


def seadayend(target):
    """A day's end (SKY_DAY_END) steps the post-game on to SCENARIO 29,target."""
    def drive(run):
        d = D(run)
        game = run.game
        ok = (yield from d.mash_until(lambda f: (game.map_name(f) or "").startswith("MAP_SKY")
                                      and game.scenario(f) == (29, target), limit=60000)) is not None
        d.post("sea_day", (ok, game.scenario(d.f), game.map_name(d.f)))
        yield from d.idle(30)
    return drive


def sceneskip(run):
    """START skips a scene (DEBUG_BOOT_EVENT=SKY_CH6_START): the story presses
    until chapter 6's morning has its first box, then START and no other
    press. Posts "skip_start" and "skip_done" (the save question, or a time
    out), with the frames it took."""
    d = D(run)
    yield from d.mash_until(lambda f: bool(f.text) and "next morning" in f.text)
    start = d.n
    d.post("skip_start")
    yield from d.press("START", 4, 0)
    for _ in range(3000):
        yield from d.step(0)
        if d.f.text and "save your adventure" in d.f.text:
            break
    run.data["skip_frames"] = d.n - start
    run.data["skip_text"] = d.f.text
    d.post("skip_done")
    # "Save", then the hand back: once the hero is free the picture must hold
    # still (a cut of the camera reads as the hero teleporting)
    game = run.game
    for _ in range(3000):
        yield from d.press("A", 4, 4)
        if game.ground_free(d.f):
            break
    last, worst = d.f.emu.fb().astype(int), 0.0
    for _ in range(40):
        yield from d.step(0)
        now = d.f.emu.fb().astype(int)
        worst = max(worst, float(abs(now - last).mean()))
        last = now
    run.data["skip_jump"] = worst
    d.post("skip_handover")
    yield from d.idle(10)


def movestars(run):
    """Gen 4 moves' info screens in Drenched Bluff: the leader is given Close
    Combat, Dark Pulse and Aqua Ring, then each one's "Info" is opened from the
    moves menu. run.data["stars"] gets, for each, the number of white pixels on
    the "Power" line right of the label; posts "movestars_done"."""
    import struct
    d = D(run)
    game = run.game
    yield from d.mash_until(lambda f: game.in_dungeon(f) and game.input_waits(f) > 0)
    yield from d.wait_control(10, nudge=90)
    team = game._dungeon_offsets(d.f)[0]
    info = d.f.u32(d.f.u32(d.f.u32(game.syms["gDungeon"]) + team) + 0x70)
    for i, move in enumerate((0x1B8, 0x1B4, 0x1B2)):
        slot = info + game.INFO_MOVES + 8 * i
        run.emu.write(slot, bytes([1, 0]) + struct.pack("<H", move) + bytes([10, 0, 0, 0]))
    stars, shots = [], []
    yield from d.press("B", 4, 30)
    yield from d.press("A", 4, 30)
    for _ in range(3):
        yield from d.press("A", 4, 30)
        yield from d.press("DOWN", 4, 12)
        yield from d.press("DOWN", 4, 12)
        yield from d.press("A", 4, 40)
        fb = d.f.emu.fb().copy()
        shots.append(fb)
        stars.append(int((fb[126:136, 62:225].min(axis=2) > 200).sum()))
        yield from d.press("B", 4, 30)
        yield from d.press("DOWN", 4, 20)
    run.data["stars"], run.data["shots"] = stars, shots
    d.post("movestars_done")
    yield from d.idle(10)
