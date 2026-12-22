#ifndef GUARD_SKY_TREASURE_H
#define GUARD_SKY_TREASURE_H

/* Explorers of Sky's treasure boxes and Eggs (sky build only,
 * documentation/Features/SkyTreasure.md):
 *   src/sky_treasure.c   box contents, the Egg in Chansey's care, job rewards
 *   src/sky_appraisal.c  Xatu Appraisal (SPECIAL_TEXT_SKY_APPRAISAL)
 *   src/sky_day_care.c   Chansey Day Care (SPECIAL_TEXT_SKY_DAY_CARE) */

#include "structs/str_mission_rewards.h"
#include "structs/str_wonder_mail.h"

/* WonderMail.rewardType (4 bits in saves): past Red's END_REWARDS. itemReward
 * holds the box kind (0 .. NUM_SKY_BOXES - 1) or the Egg's index (sSkyEggSpecies). */
#define SKY_REWARD_TYPE_BOX 11
#define SKY_REWARD_TYPE_EGG 12

/* MissionRewards.rewardType (in memory, after sub_803C21C): past Red's 0-5. */
#define SKY_MISSION_REWARD_BOX 6
#define SKY_MISSION_REWARD_EGG 7

/* Xatu's fee (EoS: 150 Poké) and the days an Egg takes to hatch */
#define SKY_APPRAISAL_FEE 150
#define SKY_EGG_HATCH_DAYS 3

bool8 SkyTreasure_IsBox(ItemId id);
ItemId SkyTreasure_BoxItem(u8 kind);
ItemId SkyTreasure_OpenBox(ItemId box);
s32 SkyTreasure_BoxesInBag(void);

s32 SkyTreasure_EggSpeciesCount(void);
s16 SkyTreasure_EggSpecies(u8 index);
s16 SkyTreasure_HeldEgg(void);
s32 SkyTreasure_EggDaysLeft(void);
bool8 SkyTreasure_ReceiveEgg(u8 index);
void SkyTreasure_ClearEgg(void);
void SkyTreasure_NewDay(void);
#ifdef DEBUG_SKY_TREASURE
void SkyTreasure_DebugSetup(void);
#endif

bool8 SkyTreasure_IsValidMailReward(u8 rewardType, u8 itemReward);
void SkyTreasure_RollJobReward(WonderMail *mail);
ItemId SkyTreasure_RewardItem(const MissionRewards *rewards, s32 index);

bool8 CreateSkyAppraisal(void);
void DestroySkyAppraisal(void);
u32 SkyAppraisalCallback(void);

bool8 CreateSkyDayCare(void);
void DestroySkyDayCare(void);
u32 SkyDayCareCallback(void);

#endif // GUARD_SKY_TREASURE_H
