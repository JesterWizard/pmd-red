#ifndef GUARD_CHAPTER_TITLES_H
#define GUARD_CHAPTER_TITLES_H

/*
 * PMD2-style chapter title cards for the main story (runtime toggle
 * `chapter_titles`). Chapters follow the game's own story episodes
 * (EVENT_M01E01A … EVENT_M01E10A): each starts on the first morning of its
 * SCENARIO_MAIN major, when EVENT_DIVIDE moves it from (major, 0) to
 * (major, 1). The card is queued there and shown before the next ground map
 * loads: background art fades in, then "Chapter N" and the title.
 */

#ifdef SKY_STORY
/* EoS's chapter 11 and 12 cards ("Grovyle the Thief", "The Only Option", "Dusknoir's Secret", "Into the Future") too */
#define CHAPTER_TITLE_COUNT 19
/* (the last card is a place's name alone: EoS back_SetDungeonBanner) */
#define SKY_PLACE_CARD_CLEARING 19
#else
#define CHAPTER_TITLE_COUNT 10
#endif

#ifdef SKY_STORY
/* Explorers of Sky look: black card with the title in the EoS banner font
 * (graphics/custom/chapter_cards, tools/make_sky_chapter_cards.py). */
typedef struct ChapterCardAssets
{
    const u8 *at4px;
    const u8 *pal;
} ChapterCardAssets;

extern const ChapterCardAssets gChapterCards[CHAPTER_TITLE_COUNT];

/* SKY_CHAPTER_CARD(n) (EoS back_SetBanner2): queue chapter n (1-based) for
 * the next map load. */
void ChapterTitles_QueueCard(s32 chapter);
#endif

/* Called by ScenarioCalc for SCENARIO_MAIN changes. */
void ChapterTitles_NotifyScenarioMain(s32 oldMain, s32 oldSub, s32 newMain, s32 newSub);

/* Shows the queued chapter card, if any (no-op when the toggle is off). */
void ShowPendingChapterTitle_Async(void);
#ifdef SKY_STORY
bool8 ChapterTitles_IsPending(void);
#endif

#endif /* GUARD_CHAPTER_TITLES_H */
