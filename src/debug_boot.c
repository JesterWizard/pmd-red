#include "global.h"

#ifdef DEBUG_BOOT_RUNTIME

#include "debug_boot.h"

/* The harness writes this struct before New Game; the magic keeps a build
 * that was booted without a config from taking a debug path. */
EWRAM_DATA DebugBootConfig gDebugBootConfig = {0};

bool8 DebugBoot_HasEvent(void)
{
    return gDebugBootConfig.magic == DEBUG_BOOT_MAGIC && gDebugBootConfig.event != 0;
}

u32 DebugBoot_Event(void)
{
    return gDebugBootConfig.event;
}

u32 DebugBoot_Floor(void)
{
    return gDebugBootConfig.floor;
}

u32 DebugBoot_Seed(void)
{
    return gDebugBootConfig.seed;
}

u32 DebugBoot_Level(void)
{
    return gDebugBootConfig.level;
}

bool8 DebugBoot_HasScenario(void)
{
    return gDebugBootConfig.scenarioMajor >= 0;
}

s32 DebugBoot_ScenarioMajor(void)
{
    return gDebugBootConfig.scenarioMajor;
}

s32 DebugBoot_ScenarioNum(void)
{
    return gDebugBootConfig.scenarioNum;
}

#endif /* DEBUG_BOOT_RUNTIME */
