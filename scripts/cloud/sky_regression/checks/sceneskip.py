"""START skips a scene (src/sky_scene_skip.c)."""

from harness import check, expect


@check("sceneskip", "START skips a scene: chapter 6's morning plays itself out, with no other press, "
               "and stops at the save question")
def scene_skip(t):
    f = yield from t.wait_event("skip_done")
    text = t.run.data.get("skip_text") or ""
    frames = t.run.data.get("skip_frames")
    expect("save your adventure" in text, f"no save question after {frames} frames: {text!r}")
    t.snap(f, "scene_skip")
    return f"the morning skipped in {frames} frames"
