#ifndef GUARD_CONSTANTS_PERSONALITY_TEST_H
#define GUARD_CONSTANTS_PERSONALITY_TEST_H

enum NaturePersonalities
{
    HARDY,
    DOCILE,
    BRAVE,
    JOLLY,
    IMPISH,
    NAIVE,
    TIMID,
    HASTY,
    SASSY,
    CALM,
    RELAXED,
    LONELY,
    QUIRKY,
    MISC,
};

#ifdef SKY_STORY
/* Explorers of Sky's partner and hero choices (src/data/personality_test2.h) */
#define NUM_PARTNERS 21
#define NUM_STARTERS 19
#else
#define NUM_PARTNERS 10
#define NUM_STARTERS 16
#endif
/* Explorers casting extras (Vulpix, Meowth, Phanpy); Meowth overlaps vanilla */
#ifdef SKY_STORY
/* Explorers of Sky starters: Vulpix, Meowth, Phanpy + Turtwig, Chimchar,
 * Piplup, Munchlax, Riolu. */
#define NUM_PMD2_CASTING_STARTERS 8
#else
#define NUM_PMD2_CASTING_STARTERS 3
#endif
#define NUM_STARTERS_MAX (NUM_STARTERS + NUM_PMD2_CASTING_STARTERS)
#define NUM_QUIZ_QUESTIONS 55
#define MAX_ASKED_QUESTIONS 8
#define NUM_CUSTOM_STORY_QUESTIONS 8
#define NUM_PERSONALITIES MISC
#define NUM_PERSONALITY_TEST_EFFECTS (NUM_PERSONALITIES + 3)

#define BRAVE_2B_TRIGGER 99

/* Menu actions for starter_choice_prompt */
#define STARTER_CHOICE_PICK 0
#define STARTER_CHOICE_QUIZ 1

#endif // GUARD_CONSTANTS_PERSONALITY_TEST_H