"""EoS's top-screen world map at the end of a scene on another map
(m10a1213, m13a0701: worldmap_SetMode .. back2_SetMode(0), "The clouds
lifted / parted over ..."): the station tools move it into a group of its
own on the world map (SELECT_MAP would otherwise show the scene's actors over
the world map), which the event script plays after the scene.

    s = world_map_tail.split(s, group=11, new_group=16, select_map="SKY_WORLD_MAP_2")

The new group shows the world map at its camera mark (EoS sets the camera
after the level change; the GBA's view is there from the start), fades in,
plays the level change (the clouds part: eos_import.py's worldmap_ChangeLevel)
and the message, then fades out (EoS's screen2_FadeOut).
"""
import re


def split(s: str, group: int, new_group: int, select_map: str, to_end: bool = False) -> str:
    """to_end: the new group also takes what follows the world map up to the
    scene's end (m10a1213: the Federation's message and the save, on black)."""
    a = s.index(f"script g{group}_s0_station ")
    b = s.index("\nend\n", a)
    st = s[a:b].split("\n")
    i = next(k for k, ln in enumerate(st) if ln.startswith("    # eos: worldmap_SetMode("))
    j = next(k for k, ln in enumerate(st) if k > i and ln.startswith("    # eos: back2_SetMode(0)"))
    if to_end:
        j = max(k for k, ln in enumerate(st) if ln == "    RET") - 1
    tail = st[i:j + 1]
    st = st[:i] + st[j + 1:]
    s = s[:a] + "\n".join(st) + s[b:]

    level = [ln for ln in tail if ln.startswith("    SKY_CHANGE_GROUND") and "worldmap_SetLevel" in ln
             and not ln.startswith(f"    SKY_CHANGE_GROUND map={select_map} ")]
    camera = [ln for ln in tail if ln.startswith("    SKY_CAMERA_SET")][:1]
    change = next((k for k, ln in enumerate(tail) if "worldmap_ChangeLevel" in ln), None)
    rest = [ln for ln in tail[change or 0:] if ln not in camera and not ln.startswith("    # eos: worldmap_SetCamera")
            and not (change is None and ln.startswith("    SKY_CHANGE_GROUND"))]
    body = [f"script g{new_group}_s0_station control=EVENT_CONTROL type=SCRIPT_TYPE_07   "
            f"# EoS's top screen at group {group}'s end: the world map (tools/event_editor/world_map_tail.py)",
            "    DEBUGINFO", "    SET_PLACE_MODE 1", "    FADE_OUT wait=TRUE frames=0",
            f"    SELECT_MAP {select_map}", *level, *camera,
            "    SET_PLACE_MODE 4", "    FADE_IN wait=TRUE frames=30", "    WAIT 30"]
    for ln in rest:
        body.append(ln)
        if ln.startswith("    SKY_CHANGE_GROUND"):
            body += camera   # the new panel's map load resets the view
        if ln.startswith("    # eos: back2_SetMode(0)"):
            body.append("    FADE_OUT wait=TRUE frames=15   # EoS screen2_FadeOut(1, 15): the world map goes")
    body += ["    RET", "end", ""]
    header = ["# " + "-" * 72, f"# group {new_group}: the world map at group {group}'s end (EoS's top screen)",
              "# " + "-" * 72, ""]
    anchor = s.index("\nstations\n")
    s = s[:anchor] + "\n" + "\n".join(header + body) + s[anchor:]
    sa = s.index("\nstations\n")
    sb = s.index("\nend\n", sa)
    index = s[sa:sb].count("\n    g")
    s = s[:sb] + f"\n    g{new_group}_s0_station" + s[sb:]
    ga = s.index("\ngroups\n")
    s = s[:ga] + f"\nsectors g{new_group}\n    sector station={index}\nend\n" + s[ga:]
    ga = s.index("\ngroups\n")
    gb = s.index("\nend", ga + 1)
    s = s[:gb] + f"\n    g{new_group}" + s[gb:]
    return s
