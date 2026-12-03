#ifdef SKY_STORY
/* Explorers of Sky's partner choices (overlay 13's partner list, read from
 * the EoS ROM with skytemple-files: PERSONALITY_TEST_STARTERS), in its order.
 * Red-only partners (Psyduck, Machop, Cubone) are not offered: EoS has no
 * full portrait set for them (e.g. Psyduck's "Determined" face is a smile). */
const s16 gPartners[NUM_PARTNERS] =
{
    MONSTER_BULBASAUR,
    MONSTER_CHARMANDER,
    MONSTER_SQUIRTLE,
    MONSTER_PIKACHU,
    MONSTER_CHIKORITA,
    MONSTER_CYNDAQUIL,
    MONSTER_TOTODILE,
    MONSTER_TREECKO,
    MONSTER_TORCHIC,
    MONSTER_MUDKIP,
    MONSTER_TURTWIG,
    MONSTER_CHIMCHAR,
    MONSTER_PIPLUP,
    MONSTER_EEVEE,
    MONSTER_SHINX,
    MONSTER_RIOLU,
    MONSTER_PHANPY,
    MONSTER_VULPIX,
    MONSTER_SKITTY,
    MONSTER_MEOWTH,
    MONSTER_MUNCHLAX,
};

/* Explorers of Sky's hero choices: every species the EoS quiz can give
 * (overlay 13's hero list; Meowth and Munchlax are partners only). */
const s16 gStarterSelectionList[NUM_STARTERS] =
{
    MONSTER_BULBASAUR,
    MONSTER_CHARMANDER,
    MONSTER_SQUIRTLE,
    MONSTER_PIKACHU,
    MONSTER_CHIKORITA,
    MONSTER_CYNDAQUIL,
    MONSTER_TOTODILE,
    MONSTER_TREECKO,
    MONSTER_TORCHIC,
    MONSTER_MUDKIP,
    MONSTER_TURTWIG,
    MONSTER_CHIMCHAR,
    MONSTER_PIPLUP,
    MONSTER_EEVEE,
    MONSTER_SHINX,
    MONSTER_RIOLU,
    MONSTER_PHANPY,
    MONSTER_VULPIX,
    MONSTER_SKITTY,
};
#else
const s16 gPartners[NUM_PARTNERS] =
{
    MONSTER_CHARMANDER,
    MONSTER_BULBASAUR,
    MONSTER_SQUIRTLE,
    MONSTER_PIKACHU,
    MONSTER_CHIKORITA,
    MONSTER_TOTODILE,
    MONSTER_CYNDAQUIL,
    MONSTER_TORCHIC,
    MONSTER_TREECKO,
    MONSTER_MUDKIP
};

/* All unique personality-test starters (same set as GroundLives sStarterMons). */
const s16 gStarterSelectionList[NUM_STARTERS] =
{
    MONSTER_BULBASAUR,
    MONSTER_CHARMANDER,
    MONSTER_SQUIRTLE,
    MONSTER_PIKACHU,
    MONSTER_MEOWTH,
    MONSTER_PSYDUCK,
    MONSTER_MACHOP,
    MONSTER_CUBONE,
    MONSTER_EEVEE,
    MONSTER_CHIKORITA,
    MONSTER_CYNDAQUIL,
    MONSTER_TOTODILE,
    MONSTER_TREECKO,
    MONSTER_TORCHIC,
    MONSTER_MUDKIP,
    MONSTER_SKITTY,
};

#endif

/* Explorers casting extras for pmd2_casting_starters (Meowth already in vanilla list). */
const s16 gPmd2CastingStarters[NUM_PMD2_CASTING_STARTERS] =
{
    MONSTER_VULPIX,
    MONSTER_MEOWTH,
    MONSTER_PHANPY,
#ifdef SKY_STORY
    MONSTER_TURTWIG,
    MONSTER_CHIMCHAR,
    MONSTER_PIPLUP,
    MONSTER_MUNCHLAX,
    MONSTER_RIOLU,
#endif
};

const WindowTemplate gUnknown_80F4278 =
{
    0,
    0x03,
    0x00, 0x00,
    0x00, 0x00,
    0x00, 0x00,
    NULL
};

const WindowTemplate gUnknown_80F4290 =
{
    0,
    0x06,
    0x02, 0x02,
    0x09, 0x0B,
    0x0D, 0x00,
    NULL
};

const WindowTemplate gUnknown_80F42A8 =
{
    0,
    0x05,
    0x0E, 0x04,
    0x05, 0x05,
    0x05, 0x00,
    NULL
};

const char gPartnerSelectionHeaderText[] = _("Pokémon");
