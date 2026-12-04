#ifndef GUARD_DEBUG_BOOT_H
#define GUARD_DEBUG_BOOT_H

/*
 * Runtime test-boot configuration (make DEBUG_BOOT_RUNTIME=1).
 *
 * The regression suite's test ROMs used to be rebuilt once per DEBUG_BOOT_*
 * define (70 ROM builds per suite run). A DEBUG_BOOT_RUNTIME build instead
 * reads the event, floor, seed, level and scenario from gDebugBootConfig,
 * which the harness writes into EWRAM before the title menu's New Game. Only
 * the few ROMs that change code (DEBUG_SKY_TREASURE / DEBUG_EOS_ITEMS) still
 * need a build of their own.
 *
 * The compile-time hooks keep working unchanged.
 */

#if defined(SKY_STORY) && defined(DEBUG_BOOT_RUNTIME)

#include "global.h"

#define DEBUG_BOOT_MAGIC 0x534B5944 /* "SKYD" */

typedef struct DebugBootConfig
{
    /* 0x00 */ u32 magic;
    /* 0x04 */ u32 event;          // ScriptID, 0 = no debug boot
    /* 0x08 */ u32 floor;          // 0 = the dungeon's own floor
    /* 0x0C */ u32 seed;           // 0 = the floor's random seed
    /* 0x10 */ u32 level;          // 0 = the event's own team level
    /* 0x14 */ s32 scenarioMajor;  // -1 = keep the event's scenario
    /* 0x18 */ s32 scenarioNum;
    /* 0x1C */ u32 reserved;
} DebugBootConfig;

extern EWRAM_DATA DebugBootConfig gDebugBootConfig;

bool8 DebugBoot_HasEvent(void);
u32 DebugBoot_Event(void);
u32 DebugBoot_Floor(void);
u32 DebugBoot_Seed(void);
u32 DebugBoot_Level(void);
bool8 DebugBoot_HasScenario(void);
s32 DebugBoot_ScenarioMajor(void);
s32 DebugBoot_ScenarioNum(void);

#endif /* SKY_STORY && DEBUG_BOOT_RUNTIME */

#if defined(SKY_STORY) && defined(DEBUG_BOOT_RUNTIME)
#define DEBUG_BOOT_IS_ON()              DebugBoot_HasEvent()
#define DEBUG_BOOT_GET_EVENT()          DebugBoot_Event()
#define DEBUG_BOOT_GET_FLOOR()          DebugBoot_Floor()
#define DEBUG_BOOT_GET_SEED()           DebugBoot_Seed()
#define DEBUG_BOOT_GET_LEVEL()          DebugBoot_Level()
#define DEBUG_BOOT_GET_SCENARIO()       DebugBoot_HasScenario()
#define DEBUG_BOOT_GET_SCENARIO_MAJOR() DebugBoot_ScenarioMajor()
#define DEBUG_BOOT_GET_SCENARIO_NUM()   DebugBoot_ScenarioNum()
#elif defined(SKY_STORY) && defined(DEBUG_BOOT_EVENT)
#define DEBUG_BOOT_IS_ON()              1
#define DEBUG_BOOT_GET_EVENT()          DEBUG_BOOT_EVENT
#ifdef DEBUG_BOOT_FLOOR
#define DEBUG_BOOT_GET_FLOOR()          DEBUG_BOOT_FLOOR
#endif
#ifdef DEBUG_BOOT_SEED
#define DEBUG_BOOT_GET_SEED()           DEBUG_BOOT_SEED
#endif
#ifdef DEBUG_BOOT_LEVEL
#define DEBUG_BOOT_GET_LEVEL()          DEBUG_BOOT_LEVEL
#endif
#endif

#endif /* GUARD_DEBUG_BOOT_H */
