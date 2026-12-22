"""CG Gallery (top menu > Other > CG Gallery, src/sky_cg_gallery.c): the
story's CGs (events/sky/cutaways.cfg, their `gallery` names). drivers.cg_gallery
opens it, views the first CG, RIGHT to the second, then B twice back out."""

import numpy as np

from harness import check, expect


def _diff(a, b):
    """The share of pixels that differ between two frames."""
    return float(np.mean(np.any(a != b, axis=2)))


@check("gallery", "The CG Gallery opens from the Other window, A shows the first CG full screen, RIGHT the "
                  "next, and B, B puts the top menu's own background back")
def cg_gallery(t):
    yield from t.wait(lambda f: "gallery_closed" in t.events or "gallery_missing" in t.events, "the gallery run")
    f = yield
    expect("gallery_missing" not in t.events, "the CG Gallery did not open (Other window navigation)")
    d = t.run.data
    menu, opened, listed = d["gallery_menu"], d["gallery_open"], d["gallery_list"]
    (s0, v0), (s1, v1) = d["gallery_view0"], d["gallery_view1"]
    ptr, closed = d["gallery_closed"]
    expect((s0, s1) == (0, 1), f"shown entries {s0}, {s1} (expected 0, then 1)")
    colours0 = len(np.unique(v0.reshape(-1, 3), axis=0))
    expect(colours0 > 40, f"the first CG has {colours0} colours on screen (not a picture?)")
    expect(_diff(v0, opened) > 0.5, "A did not change the screen to the CG")
    expect(_diff(v1, v0) > 0.3, "RIGHT did not change the CG")
    expect(_diff(listed, v1) > 0.05, "B did not bring the list back over the CG")
    expect(ptr == 0, f"sGallery {ptr:#x} after B, B: the gallery did not close")
    # the top menu's background back where the windows are not
    bg = (slice(0, 160), slice(200, 240))
    back = _diff(closed[bg], menu[bg])
    if back > 0.02:
        t.snap(f, "closed")
    expect(back <= 0.02, f"{back:.0%} of the right edge differs from the top menu before the gallery")
    return f"CGs 0, 1 shown ({colours0} colours); the menu's background back ({back:.1%} differs)"
