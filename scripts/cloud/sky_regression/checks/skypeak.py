"""Sky Peak (EoS's S31 scripts: documentation/Features/SkyPeak.md)."""

from harness import check, expect


@check("skypeak", "Sky Peak's scenes play through to the demo end")
def peak_scenes(t):
    yield from t.wait_event("peak_done")
    done, maps, where = t.run.data["peak_done"]
    need = {"MAP_SKY_SHAYMIN_VILLAGE", "MAP_SKY_PEAK_STATION_1", "MAP_SKY_PEAK_STATION_8",
            "MAP_SKY_PEAK_SUMMIT_SLUDGE", "MAP_SKY_SHAYMIN_PEAK_SKY"}
    expect(done, f"stuck or reset on {where}; saw {maps}")
    expect(need <= set(maps), f"not shown: {sorted(need - set(maps))}")
    return f"{len(maps)} maps, ended on {where}"
