#include "global.h"
#include "globaldata.h"
#include "monster_files_table.h"
#include "monster_gfx.h"
#include "decompress_sir.h"
#ifdef SKY_STORY
/* The sprites the story cannot show open the Decoy doll (tools/sky_sprite_keep.py,
 * documentation/ROM_LAYOUT.md); their names stay. */
#define SKY_SPRITE_KEEP_REMAP
#include "sky_sprite_keep.h"
#endif

const File gMonsterFiles[MONSTER_FILES_COUNT] = {
#ifdef SKY_STORY
    [MONSTER_BULBASAUR - 1] = { "ax001", &gAxBulbasaursky,}, /* Red sprite + EoS ground groups */
#else
    [MONSTER_BULBASAUR - 1] = { "ax001", &gAxBulbasaur,},
#endif
    [MONSTER_IVYSAUR - 1] = { "ax002", &gAxIvysaur,},
    [MONSTER_VENUSAUR - 1] = { "ax003", &gAxVenusaur,},
#ifdef SKY_STORY
    [MONSTER_CHARMANDER - 1] = { "ax004", &gAxCharmandersky,}, /* Red sprite + EoS ground groups */
#else
    [MONSTER_CHARMANDER - 1] = { "ax004", &gAxCharmander,},
#endif
    [MONSTER_CHARMELEON - 1] = { "ax005", &gAxCharmeleon,},
    [MONSTER_CHARIZARD - 1] = { "ax006", &gAxCharizard,},
#ifdef SKY_STORY
    [MONSTER_SQUIRTLE - 1] = { "ax007", &gAxSquirtlesky,}, /* Red sprite + EoS ground groups */
#else
    [MONSTER_SQUIRTLE - 1] = { "ax007", &gAxSquirtle,},
#endif
    [MONSTER_WARTORTLE - 1] = { "ax008", &gAxWartortle,},
    [MONSTER_BLASTOISE - 1] = { "ax009", &gAxBlastoise,},
    [MONSTER_CATERPIE - 1] = { "ax010", &gAxCaterpie,},
    [MONSTER_METAPOD - 1] = { "ax011", &gAxMetapod,},
    [MONSTER_BUTTERFREE - 1] = { "ax012", &gAxButterfree,},
    [MONSTER_WEEDLE - 1] = { "ax013", &gAxWeedle,},
    [MONSTER_KAKUNA - 1] = { "ax014", &gAxKakuna,},
    [MONSTER_BEEDRILL - 1] = { "ax015", &gAxBeedrill,},
#ifdef SKY_STORY
    [MONSTER_PIDGEY - 1] = { "ax016", &gAxPidgeysky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_PIDGEY - 1] = { "ax016", &gAxPidgey,},
#endif
    [MONSTER_PIDGEOTTO - 1] = { "ax017", &gAxPidgeotto,},
    [MONSTER_PIDGEOT - 1] = { "ax018", &gAxPidgeot,},
    [MONSTER_RATTATA - 1] = { "ax019", &gAxRattata,},
    [MONSTER_RATICATE - 1] = { "ax020", &gAxRaticate,},
    [MONSTER_SPEAROW - 1] = { "ax021", &gAxSpearow,},
    [MONSTER_FEAROW - 1] = { "ax022", &gAxFearow,},
    [MONSTER_EKANS - 1] = { "ax023", &gAxEkans,},
#ifdef SKY_STORY
    [MONSTER_ARBOK - 1] = { "ax024", &gAxArboksky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_ARBOK - 1] = { "ax024", &gAxArbok,},
#endif
#ifdef SKY_STORY
    [MONSTER_PIKACHU - 1] = { "ax025", &gAxPikachusky,}, /* Red sprite + EoS ground groups */
#else
    [MONSTER_PIKACHU - 1] = { "ax025", &gAxPikachu,},
#endif
    [MONSTER_RAICHU - 1] = { "ax026", &gAxRaichu,},
    [MONSTER_SANDSHREW - 1] = { "ax027", &gAxSandshrew,},
#ifdef SKY_STORY
    [MONSTER_SANDSLASH - 1] = { "ax028", &gAxSandslashsky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_SANDSLASH - 1] = { "ax028", &gAxSandslash,},
#endif
    [MONSTER_NIDORAN_F - 1] = { "ax029", &gAxNidoranF,},
    [MONSTER_NIDORINA - 1] = { "ax030", &gAxNidorina,},
    [MONSTER_NIDOQUEEN - 1] = { "ax031", &gAxNidoqueen,},
    [MONSTER_NIDORAN_M - 1] = { "ax032", &gAxNidoranM,},
    [MONSTER_NIDORINO - 1] = { "ax033", &gAxNidorino,},
    [MONSTER_NIDOKING - 1] = { "ax034", &gAxNidoking,},
    [MONSTER_CLEFAIRY - 1] = { "ax035", &gAxClefairy,},
    [MONSTER_CLEFABLE - 1] = { "ax036", &gAxClefable,},
#ifdef SKY_STORY
    [MONSTER_VULPIX - 1] = { "ax037", &gAxVulpixsky,}, /* Red sprite + EoS ground groups */
#else
    [MONSTER_VULPIX - 1] = { "ax037", &gAxVulpix,},
#endif
    [MONSTER_NINETALES - 1] = { "ax038", &gAxNinetales,},
    [MONSTER_JIGGLYPUFF - 1] = { "ax039", &gAxJigglypuff,},
#ifdef SKY_STORY
    [MONSTER_WIGGLYTUFF - 1] = { "ax040", &gAxWigglytuffsky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_WIGGLYTUFF - 1] = { "ax040", &gAxWigglytuff,},
#endif
#ifdef SKY_STORY
    [MONSTER_ZUBAT - 1] = { "ax041", &gAxZubatsky,}, /* EoS sprite + nod / "beaten" poses (groups 13, 15) */
#else
    [MONSTER_ZUBAT - 1] = { "ax041", &gAxZubat,},
#endif
    [MONSTER_GOLBAT - 1] = { "ax042", &gAxGolbat,},
    [MONSTER_ODDISH - 1] = { "ax043", &gAxOddish,},
    [MONSTER_GLOOM - 1] = { "ax044", &gAxGloom,},
    [MONSTER_VILEPLUME - 1] = { "ax045", &gAxVileplume,},
    [MONSTER_PARAS - 1] = { "ax046", &gAxParas,},
    [MONSTER_PARASECT - 1] = { "ax047", &gAxParasect,},
    [MONSTER_VENONAT - 1] = { "ax048", &gAxVenonat,},
    [MONSTER_VENOMOTH - 1] = { "ax049", &gAxVenomoth,},
#ifdef SKY_STORY
    [MONSTER_DIGLETT - 1] = { "ax050", &gAxDiglettsky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_DIGLETT - 1] = { "ax050", &gAxDiglett,},
#endif
#ifdef SKY_STORY
    [MONSTER_DUGTRIO - 1] = { "ax051", &gAxDugtriosky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_DUGTRIO - 1] = { "ax051", &gAxDugtrio,},
#endif
#ifdef SKY_STORY
    [MONSTER_MEOWTH - 1] = { "ax052", &gAxMeowthsky,}, /* Red sprite + EoS ground groups */
#else
    [MONSTER_MEOWTH - 1] = { "ax052", &gAxMeowth,},
#endif
    [MONSTER_PERSIAN - 1] = { "ax053", &gAxPersian,},
    [MONSTER_PSYDUCK - 1] = { "ax054", &gAxPsyduck,},
    [MONSTER_GOLDUCK - 1] = { "ax055", &gAxGolduck,},
#ifdef SKY_STORY
    [MONSTER_MANKEY - 1] = { "ax056", &gAxMankeysky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_MANKEY - 1] = { "ax056", &gAxMankey,},
#endif
#ifdef SKY_STORY
    [MONSTER_PRIMEAPE - 1] = { "ax057", &gAxPrimeapesky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_PRIMEAPE - 1] = { "ax057", &gAxPrimeape,},
#endif
    [MONSTER_GROWLITHE - 1] = { "ax058", &gAxGrowlithe,},
    [MONSTER_ARCANINE - 1] = { "ax059", &gAxArcanine,},
    [MONSTER_POLIWAG - 1] = { "ax060", &gAxPoliwag,},
    [MONSTER_POLIWHIRL - 1] = { "ax061", &gAxPoliwhirl,},
    [MONSTER_POLIWRATH - 1] = { "ax062", &gAxPoliwrath,},
    [MONSTER_ABRA - 1] = { "ax063", &gAxAbra,},
    [MONSTER_KADABRA - 1] = { "ax064", &gAxKadabra,},
    [MONSTER_ALAKAZAM - 1] = { "ax065", &gAxAlakazam,},
    [MONSTER_MACHOP - 1] = { "ax066", &gAxMachop,},
    [MONSTER_MACHOKE - 1] = { "ax067", &gAxMachoke,},
    [MONSTER_MACHAMP - 1] = { "ax068", &gAxMachamp,},
#ifdef SKY_STORY
    [MONSTER_BELLSPROUT - 1] = { "ax069", &gAxBellsproutsky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_BELLSPROUT - 1] = { "ax069", &gAxBellsprout,},
#endif
    [MONSTER_WEEPINBELL - 1] = { "ax070", &gAxWeepinbell,},
    [MONSTER_VICTREEBEL - 1] = { "ax071", &gAxVictreebel,},
    [MONSTER_TENTACOOL - 1] = { "ax072", &gAxTentacool,},
    [MONSTER_TENTACRUEL - 1] = { "ax073", &gAxTentacruel,},
    [MONSTER_GEODUDE - 1] = { "ax074", &gAxGeodude,},
    [MONSTER_GRAVELER - 1] = { "ax075", &gAxGraveler,},
    [MONSTER_GOLEM - 1] = { "ax076", &gAxGolem,},
#ifdef SKY_STORY
    [MONSTER_PONYTA - 1] = { "ax077", &gAxPonytasky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_PONYTA - 1] = { "ax077", &gAxPonyta,},
#endif
    [MONSTER_RAPIDASH - 1] = { "ax078", &gAxRapidash,},
#ifdef SKY_STORY
    [MONSTER_SLOWPOKE - 1] = { "ax079", &gAxSlowpokesky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_SLOWPOKE - 1] = { "ax079", &gAxSlowpoke,},
#endif
    [MONSTER_SLOWBRO - 1] = { "ax080", &gAxSlowbro,},
#ifdef SKY_STORY
    [MONSTER_MAGNEMITE - 1] = { "ax081", &gAxMagnemitesky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_MAGNEMITE - 1] = { "ax081", &gAxMagnemite,},
#endif
    [MONSTER_MAGNETON - 1] = { "ax082", &gAxMagneton,},
    [MONSTER_FARFETCHD - 1] = { "ax083", &gAxFarfetchd,},
    [MONSTER_DODUO - 1] = { "ax084", &gAxDoduo,},
    [MONSTER_DODRIO - 1] = { "ax085", &gAxDodrio,},
    [MONSTER_SEEL - 1] = { "ax086", &gAxSeel,},
    [MONSTER_DEWGONG - 1] = { "ax087", &gAxDewgong,},
    [MONSTER_GRIMER - 1] = { "ax088", &gAxGrimer,},
    [MONSTER_MUK - 1] = { "ax089", &gAxMuk,},
    [MONSTER_SHELLDER - 1] = { "ax090", &gAxShellder,},
    [MONSTER_CLOYSTER - 1] = { "ax091", &gAxCloyster,},
    [MONSTER_GASTLY - 1] = { "ax092", &gAxGastly,},
    [MONSTER_HAUNTER - 1] = { "ax093", &gAxHaunter,},
    [MONSTER_GENGAR - 1] = { "ax094", &gAxGengar,},
    [MONSTER_ONIX - 1] = { "ax095", &gAxOnix,},
#ifdef SKY_STORY
    [MONSTER_DROWZEE - 1] = { "ax096", &gAxDrowzeesky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_DROWZEE - 1] = { "ax096", &gAxDrowzee,},
#endif
    [MONSTER_HYPNO - 1] = { "ax097", &gAxHypno,},
    [MONSTER_KRABBY - 1] = { "ax098", &gAxKrabby,},
    [MONSTER_KINGLER - 1] = { "ax099", &gAxKingler,},
    [MONSTER_VOLTORB - 1] = { "ax100", &gAxVoltorb,},
    [MONSTER_ELECTRODE - 1] = { "ax101", &gAxElectrode,},
    [MONSTER_EXEGGCUTE - 1] = { "ax102", &gAxExeggcute,},
    [MONSTER_EXEGGUTOR - 1] = { "ax103", &gAxExeggutor,},
    [MONSTER_CUBONE - 1] = { "ax104", &gAxCubone,},
#ifdef SKY_STORY
    [MONSTER_MAROWAK - 1] = { "ax105", &gAxMarowaksky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_MAROWAK - 1] = { "ax105", &gAxMarowak,},
#endif
    [MONSTER_HITMONLEE - 1] = { "ax106", &gAxHitmonlee,},
    [MONSTER_HITMONCHAN - 1] = { "ax107", &gAxHitmonchan,},
    [MONSTER_LICKITUNG - 1] = { "ax108", &gAxLickitung,},
#ifdef SKY_STORY
    [MONSTER_KOFFING - 1] = { "ax109", &gAxKoffingsky,}, /* EoS sprite + nod / "beaten" poses (groups 13, 15) */
#else
    [MONSTER_KOFFING - 1] = { "ax109", &gAxKoffing,},
#endif
    [MONSTER_WEEZING - 1] = { "ax110", &gAxWeezing,},
    [MONSTER_RHYHORN - 1] = { "ax111", &gAxRhyhorn,},
    [MONSTER_RHYDON - 1] = { "ax112", &gAxRhydon,},
    [MONSTER_CHANSEY - 1] = { "ax113", &gAxChansey,},
    [MONSTER_TANGELA - 1] = { "ax114", &gAxTangela,},
#ifdef SKY_STORY
    [MONSTER_KANGASKHAN - 1] = { "ax115", &gAxKangaskhansky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_KANGASKHAN - 1] = { "ax115", &gAxKangaskhan,},
#endif
    [MONSTER_HORSEA - 1] = { "ax116", &gAxHorsea,},
    [MONSTER_SEADRA - 1] = { "ax117", &gAxSeadra,},
    [MONSTER_GOLDEEN - 1] = { "ax118", &gAxGoldeen,},
    [MONSTER_SEAKING - 1] = { "ax119", &gAxSeaking,},
    [MONSTER_STARYU - 1] = { "ax120", &gAxStaryu,},
    [MONSTER_STARMIE - 1] = { "ax121", &gAxStarmie,},
#ifdef SKY_STORY
    [MONSTER_MR_MIME - 1] = { "ax122", &gAxMrmimesky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_MR_MIME - 1] = { "ax122", &gAxMrMime,},
#endif
#ifdef SKY_STORY
    [MONSTER_SCYTHER - 1] = { "ax123", &gAxScythersky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_SCYTHER - 1] = { "ax123", &gAxScyther,},
#endif
    [MONSTER_JYNX - 1] = { "ax124", &gAxJynx,},
    [MONSTER_ELECTABUZZ - 1] = { "ax125", &gAxElectabuzz,},
    [MONSTER_MAGMAR - 1] = { "ax126", &gAxMagmar,},
    [MONSTER_PINSIR - 1] = { "ax127", &gAxPinsir,},
    [MONSTER_TAUROS - 1] = { "ax128", &gAxTauros,},
    [MONSTER_MAGIKARP - 1] = { "ax129", &gAxMagikarp,},
    [MONSTER_GYARADOS - 1] = { "ax130", &gAxGyarados,},
    [MONSTER_LAPRAS - 1] = { "ax131", &gAxLapras,},
    [MONSTER_DITTO - 1] = { "ax132", &gAxDitto,},
#ifdef SKY_STORY
    [MONSTER_EEVEE - 1] = { "ax133", &gAxEeveesky,}, /* Red sprite + EoS ground groups */
#else
    [MONSTER_EEVEE - 1] = { "ax133", &gAxEevee,},
#endif
    [MONSTER_VAPOREON - 1] = { "ax134", &gAxVaporeon,},
    [MONSTER_JOLTEON - 1] = { "ax135", &gAxJolteon,},
    [MONSTER_FLAREON - 1] = { "ax136", &gAxFlareon,},
    [MONSTER_PORYGON - 1] = { "ax137", &gAxPorygon,},
    [MONSTER_OMANYTE - 1] = { "ax138", &gAxOmanyte,},
    [MONSTER_OMASTAR - 1] = { "ax139", &gAxOmastar,},
    [MONSTER_KABUTO - 1] = { "ax140", &gAxKabuto,},
    [MONSTER_KABUTOPS - 1] = { "ax141", &gAxKabutops,},
    [MONSTER_AERODACTYL - 1] = { "ax142", &gAxAerodactyl,},
    [MONSTER_SNORLAX - 1] = { "ax143", &gAxSnorlax,},
    [MONSTER_ARTICUNO - 1] = { "ax144", &gAxArticuno,},
    [MONSTER_ZAPDOS - 1] = { "ax145", &gAxZapdos,},
    [MONSTER_MOLTRES - 1] = { "ax146", &gAxMoltres,},
    [MONSTER_DRATINI - 1] = { "ax147", &gAxDratini,},
    [MONSTER_DRAGONAIR - 1] = { "ax148", &gAxDragonair,},
    [MONSTER_DRAGONITE - 1] = { "ax149", &gAxDragonite,},
    [MONSTER_MEWTWO - 1] = { "ax150", &gAxMewtwo,},
    [MONSTER_MEW - 1] = { "ax151", &gAxMew,},
#ifdef SKY_STORY
    [MONSTER_CHIKORITA - 1] = { "ax152", &gAxChikoritasky,}, /* Red sprite + EoS ground groups */
#else
    [MONSTER_CHIKORITA - 1] = { "ax152", &gAxChikorita,},
#endif
    [MONSTER_BAYLEEF - 1] = { "ax153", &gAxBayleef,},
    [MONSTER_MEGANIUM - 1] = { "ax154", &gAxMeganium,},
#ifdef SKY_STORY
    [MONSTER_CYNDAQUIL - 1] = { "ax155", &gAxCyndaquilsky,}, /* Red sprite + EoS ground groups */
#else
    [MONSTER_CYNDAQUIL - 1] = { "ax155", &gAxCyndaquil,},
#endif
    [MONSTER_QUILAVA - 1] = { "ax156", &gAxQuilava,},
    [MONSTER_TYPHLOSION - 1] = { "ax157", &gAxTyphlosion,},
#ifdef SKY_STORY
    [MONSTER_TOTODILE - 1] = { "ax158", &gAxTotodilesky,}, /* Red sprite + EoS ground groups */
#else
    [MONSTER_TOTODILE - 1] = { "ax158", &gAxTotodile,},
#endif
    [MONSTER_CROCONAW - 1] = { "ax159", &gAxCroconaw,},
    [MONSTER_FERALIGATR - 1] = { "ax160", &gAxFeraligatr,},
    [MONSTER_SENTRET - 1] = { "ax161", &gAxSentret,},
    [MONSTER_FURRET - 1] = { "ax162", &gAxFurret,},
    [MONSTER_HOOTHOOT - 1] = { "ax163", &gAxHoothoot,},
    [MONSTER_NOCTOWL - 1] = { "ax164", &gAxNoctowl,},
#ifdef SKY_STORY
    [MONSTER_LEDYBA - 1] = { "ax165", &gAxLedybasky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_LEDYBA - 1] = { "ax165", &gAxLedyba,},
#endif
    [MONSTER_LEDIAN - 1] = { "ax166", &gAxLedian,},
    [MONSTER_SPINARAK - 1] = { "ax167", &gAxSpinarak,},
    [MONSTER_ARIADOS - 1] = { "ax168", &gAxAriados,},
    [MONSTER_CROBAT - 1] = { "ax169", &gAxCrobat,},
    [MONSTER_CHINCHOU - 1] = { "ax170", &gAxChinchou,},
    [MONSTER_LANTURN - 1] = { "ax171", &gAxLanturn,},
    [MONSTER_PICHU - 1] = { "ax172", &gAxPichu,},
    [MONSTER_CLEFFA - 1] = { "ax173", &gAxCleffa,},
    [MONSTER_IGGLYBUFF - 1] = { "ax174", &gAxIgglybuff,},
#ifdef SKY_STORY
    [MONSTER_TOGEPI - 1] = { "ax175", &gAxTogepisky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_TOGEPI - 1] = { "ax175", &gAxTogepi,},
#endif
    [MONSTER_TOGETIC - 1] = { "ax176", &gAxTogetic,},
    [MONSTER_NATU - 1] = { "ax177", &gAxNatu,},
    [MONSTER_XATU - 1] = { "ax178", &gAxXatu,},
    [MONSTER_MAREEP - 1] = { "ax179", &gAxMareep,},
    [MONSTER_FLAAFFY - 1] = { "ax180", &gAxFlaaffy,},
    [MONSTER_AMPHAROS - 1] = { "ax181", &gAxAmpharos,},
#ifdef SKY_STORY
    [MONSTER_BELLOSSOM - 1] = { "ax182", &gAxBellossomsky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_BELLOSSOM - 1] = { "ax182", &gAxBellossom,},
#endif
#ifdef SKY_STORY
    [MONSTER_MARILL - 1] = { "ax183", &gAxMarillsky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_MARILL - 1] = { "ax183", &gAxMarill,},
#endif
    [MONSTER_AZUMARILL - 1] = { "ax184", &gAxAzumarill,},
    [MONSTER_SUDOWOODO - 1] = { "ax185", &gAxSudowoodo,},
#ifdef SKY_STORY
    [MONSTER_POLITOED - 1] = { "ax186", &gAxPolitoedsky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_POLITOED - 1] = { "ax186", &gAxPolitoed,},
#endif
    [MONSTER_HOPPIP - 1] = { "ax187", &gAxHoppip,},
    [MONSTER_SKIPLOOM - 1] = { "ax188", &gAxSkiploom,},
    [MONSTER_JUMPLUFF - 1] = { "ax189", &gAxJumpluff,},
    [MONSTER_AIPOM - 1] = { "ax190", &gAxAipom,},
    [MONSTER_SUNKERN - 1] = { "ax191", &gAxSunkern,},
#ifdef SKY_STORY
    [MONSTER_SUNFLORA - 1] = { "ax192", &gAxSunflorasky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_SUNFLORA - 1] = { "ax192", &gAxSunflora,},
#endif
    [MONSTER_YANMA - 1] = { "ax193", &gAxYanma,},
    [MONSTER_WOOPER - 1] = { "ax194", &gAxWooper,},
    [MONSTER_QUAGSIRE - 1] = { "ax195", &gAxQuagsire,},
    [MONSTER_ESPEON - 1] = { "ax196", &gAxEspeon,},
    [MONSTER_UMBREON - 1] = { "ax197", &gAxUmbreon,},
#ifdef SKY_STORY
    [MONSTER_MURKROW - 1] = { "ax198", &gAxMurkrowsky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_MURKROW - 1] = { "ax198", &gAxMurkrow,},
#endif
    [MONSTER_SLOWKING - 1] = { "ax199", &gAxSlowking,},
    [MONSTER_MISDREAVUS - 1] = { "ax200", &gAxMisdreavus,},
    [MONSTER_UNOWN_A - 1] = { "ax201", &gAxUnownA,},
    [MONSTER_UNOWN_B - 1] = { "ax202", &gAxUnownB,},
    [MONSTER_UNOWN_C - 1] = { "ax203", &gAxUnownC,},
    [MONSTER_UNOWN_D - 1] = { "ax204", &gAxUnownD,},
    [MONSTER_UNOWN_E - 1] = { "ax205", &gAxUnownE,},
    [MONSTER_UNOWN_F - 1] = { "ax206", &gAxUnownF,},
    [MONSTER_UNOWN_G - 1] = { "ax207", &gAxUnownG,},
    [MONSTER_UNOWN_H - 1] = { "ax208", &gAxUnownH,},
    [MONSTER_UNOWN_I - 1] = { "ax209", &gAxUnownI,},
    [MONSTER_UNOWN_J - 1] = { "ax210", &gAxUnownJ,},
    [MONSTER_UNOWN_K - 1] = { "ax211", &gAxUnownK,},
    [MONSTER_UNOWN_L - 1] = { "ax212", &gAxUnownL,},
    [MONSTER_UNOWN_M - 1] = { "ax213", &gAxUnownM,},
    [MONSTER_UNOWN_N - 1] = { "ax214", &gAxUnownN,},
    [MONSTER_UNOWN_O - 1] = { "ax215", &gAxUnownO,},
    [MONSTER_UNOWN_P - 1] = { "ax216", &gAxUnownP,},
    [MONSTER_UNOWN_Q - 1] = { "ax217", &gAxUnownQ,},
    [MONSTER_UNOWN_R - 1] = { "ax218", &gAxUnownR,},
    [MONSTER_UNOWN_S - 1] = { "ax219", &gAxUnownS,},
    [MONSTER_UNOWN_T - 1] = { "ax220", &gAxUnownT,},
    [MONSTER_UNOWN_U - 1] = { "ax221", &gAxUnownU,},
    [MONSTER_UNOWN_V - 1] = { "ax222", &gAxUnownV,},
    [MONSTER_UNOWN_W - 1] = { "ax223", &gAxUnownW,},
    [MONSTER_UNOWN_X - 1] = { "ax224", &gAxUnownX,},
    [MONSTER_UNOWN_Y - 1] = { "ax225", &gAxUnownY,},
    [MONSTER_UNOWN_Z - 1] = { "ax226", &gAxUnownZ,},
#ifdef SKY_STORY
    [MONSTER_WOBBUFFET - 1] = { "ax227", &gAxWobbuffetsky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_WOBBUFFET - 1] = { "ax227", &gAxWobbuffet,},
#endif
    [MONSTER_GIRAFARIG - 1] = { "ax228", &gAxGirafarig,},
    [MONSTER_PINECO - 1] = { "ax229", &gAxPineco,},
    [MONSTER_FORRETRESS - 1] = { "ax230", &gAxForretress,},
    [MONSTER_DUNSPARCE - 1] = { "ax231", &gAxDunsparce,},
    [MONSTER_GLIGAR - 1] = { "ax232", &gAxGligar,},
    [MONSTER_STEELIX - 1] = { "ax233", &gAxSteelix,},
    [MONSTER_SNUBBULL - 1] = { "ax234", &gAxSnubbull,},
    [MONSTER_GRANBULL - 1] = { "ax235", &gAxGranbull,},
    [MONSTER_QWILFISH - 1] = { "ax236", &gAxQwilfish,},
    [MONSTER_SCIZOR - 1] = { "ax237", &gAxScizor,},
    [MONSTER_SHUCKLE - 1] = { "ax238", &gAxShuckle,},
#ifdef SKY_STORY
    [MONSTER_HERACROSS - 1] = { "ax239", &gAxHeracrosssky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_HERACROSS - 1] = { "ax239", &gAxHeracross,},
#endif
    [MONSTER_SNEASEL - 1] = { "ax240", &gAxSneasel,},
#ifdef SKY_STORY
    [MONSTER_TEDDIURSA - 1] = { "ax241", &gAxTeddiursasky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_TEDDIURSA - 1] = { "ax241", &gAxTeddiursa,},
#endif
#ifdef SKY_STORY
    [MONSTER_URSARING - 1] = { "ax242", &gAxUrsaringsky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_URSARING - 1] = { "ax242", &gAxUrsaring,},
#endif
    [MONSTER_SLUGMA - 1] = { "ax243", &gAxSlugma,},
    [MONSTER_MAGCARGO - 1] = { "ax244", &gAxMagcargo,},
    [MONSTER_SWINUB - 1] = { "ax245", &gAxSwinub,},
    [MONSTER_PILOSWINE - 1] = { "ax246", &gAxPiloswine,},
    [MONSTER_CORSOLA - 1] = { "ax247", &gAxCorsola,},
    [MONSTER_REMORAID - 1] = { "ax248", &gAxRemoraid,},
#ifdef SKY_STORY
    [MONSTER_OCTILLERY - 1] = { "ax249", &gAxOctillerysky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_OCTILLERY - 1] = { "ax249", &gAxOctillery,},
#endif
    [MONSTER_DELIBIRD - 1] = { "ax250", &gAxDelibird,},
    [MONSTER_MANTINE - 1] = { "ax251", &gAxMantine,},
    [MONSTER_SKARMORY - 1] = { "ax252", &gAxSkarmory,},
    [MONSTER_HOUNDOUR - 1] = { "ax253", &gAxHoundour,},
    [MONSTER_HOUNDOOM - 1] = { "ax254", &gAxHoundoom,},
    [MONSTER_KINGDRA - 1] = { "ax255", &gAxKingdra,},
#ifdef SKY_STORY
    [MONSTER_PHANPY - 1] = { "ax256", &gAxPhanpysky,}, /* Red sprite + EoS ground groups */
#else
    [MONSTER_PHANPY - 1] = { "ax256", &gAxPhanpy,},
#endif
    [MONSTER_DONPHAN - 1] = { "ax257", &gAxDonphan,},
    [MONSTER_PORYGON2 - 1] = { "ax258", &gAxPorygon2,},
    [MONSTER_STANTLER - 1] = { "ax259", &gAxStantler,},
    [MONSTER_SMEARGLE - 1] = { "ax260", &gAxSmeargle,},
    [MONSTER_TYROGUE - 1] = { "ax261", &gAxTyrogue,},
    [MONSTER_HITMONTOP - 1] = { "ax262", &gAxHitmontop,},
    [MONSTER_SMOOCHUM - 1] = { "ax263", &gAxSmoochum,},
    [MONSTER_ELEKID - 1] = { "ax264", &gAxElekid,},
    [MONSTER_MAGBY - 1] = { "ax265", &gAxMagby,},
    [MONSTER_MILTANK - 1] = { "ax266", &gAxMiltank,},
    [MONSTER_BLISSEY - 1] = { "ax267", &gAxBlissey,},
    [MONSTER_RAIKOU - 1] = { "ax268", &gAxRaikou,},
    [MONSTER_ENTEI - 1] = { "ax269", &gAxEntei,},
    [MONSTER_SUICUNE - 1] = { "ax270", &gAxSuicune,},
    [MONSTER_LARVITAR - 1] = { "ax271", &gAxLarvitar,},
    [MONSTER_PUPITAR - 1] = { "ax272", &gAxPupitar,},
    [MONSTER_TYRANITAR - 1] = { "ax273", &gAxTyranitar,},
    [MONSTER_LUGIA - 1] = { "ax274", &gAxLugia,},
    [MONSTER_HO_OH - 1] = { "ax275", &gAxHoOh,},
#ifdef SKY_STORY
    [MONSTER_CELEBI - 1] = { "ax276", &gAxCelebisky,}, /* EoS's pink Celebi (chapter 15) */
#else
    [MONSTER_CELEBI - 1] = { "ax276", &gAxCelebi,},
#endif
#ifdef SKY_STORY
    [MONSTER_TREECKO - 1] = { "ax277", &gAxTreeckosky,}, /* Red sprite + EoS ground groups */
#else
    [MONSTER_TREECKO - 1] = { "ax277", &gAxTreecko,},
#endif
#ifdef SKY_STORY
    [MONSTER_GROVYLE - 1] = { "ax278", &gAxGrovylesky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_GROVYLE - 1] = { "ax278", &gAxGrovyle,},
#endif
    [MONSTER_SCEPTILE - 1] = { "ax279", &gAxSceptile,},
#ifdef SKY_STORY
    [MONSTER_TORCHIC - 1] = { "ax280", &gAxTorchicsky,}, /* Red sprite + EoS ground groups */
#else
    [MONSTER_TORCHIC - 1] = { "ax280", &gAxTorchic,},
#endif
    [MONSTER_COMBUSKEN - 1] = { "ax281", &gAxCombusken,},
    [MONSTER_BLAZIKEN - 1] = { "ax282", &gAxBlaziken,},
#ifdef SKY_STORY
    [MONSTER_MUDKIP - 1] = { "ax283", &gAxMudkipsky,}, /* Red sprite + EoS ground groups */
#else
    [MONSTER_MUDKIP - 1] = { "ax283", &gAxMudkip,},
#endif
    [MONSTER_MARSHTOMP - 1] = { "ax284", &gAxMarshtomp,},
    [MONSTER_SWAMPERT - 1] = { "ax285", &gAxSwampert,},
#ifdef SKY_STORY
    [MONSTER_POOCHYENA - 1] = { "ax286", &gAxPoochyenasky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_POOCHYENA - 1] = { "ax286", &gAxPoochyena,},
#endif
    [MONSTER_MIGHTYENA - 1] = { "ax287", &gAxMightyena,},
#ifdef SKY_STORY
    [MONSTER_ZIGZAGOON - 1] = { "ax288", &gAxZigzagoonsky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_ZIGZAGOON - 1] = { "ax288", &gAxZigzagoon,},
#endif
    [MONSTER_LINOONE - 1] = { "ax289", &gAxLinoone,},
#ifdef SKY_STORY
    [MONSTER_WURMPLE - 1] = { "ax290", &gAxWurmplesky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_WURMPLE - 1] = { "ax290", &gAxWurmple,},
#endif
    [MONSTER_SILCOON - 1] = { "ax291", &gAxSilcoon,},
    [MONSTER_BEAUTIFLY - 1] = { "ax292", &gAxBeautifly,},
    [MONSTER_CASCOON - 1] = { "ax293", &gAxCascoon,},
    [MONSTER_DUSTOX - 1] = { "ax294", &gAxDustox,},
    [MONSTER_LOTAD - 1] = { "ax295", &gAxLotad,},
    [MONSTER_LOMBRE - 1] = { "ax296", &gAxLombre,},
#ifdef SKY_STORY
    [MONSTER_LUDICOLO - 1] = { "ax297", &gAxLudicolosky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_LUDICOLO - 1] = { "ax297", &gAxLudicolo,},
#endif
#ifdef SKY_STORY
    [MONSTER_SEEDOT - 1] = { "ax298", &gAxSeedotsky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_SEEDOT - 1] = { "ax298", &gAxSeedot,},
#endif
    [MONSTER_NUZLEAF - 1] = { "ax299", &gAxNuzleaf,},
    [MONSTER_SHIFTRY - 1] = { "ax300", &gAxShiftry,},
    [MONSTER_TAILLOW - 1] = { "ax301", &gAxTaillow,},
#ifdef SKY_STORY
    [MONSTER_SWELLOW - 1] = { "ax302", &gAxSwellowsky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_SWELLOW - 1] = { "ax302", &gAxSwellow,},
#endif
    [MONSTER_WINGULL - 1] = { "ax303", &gAxWingull,},
    [MONSTER_PELIPPER - 1] = { "ax304", &gAxPelipper,},
    [MONSTER_RALTS - 1] = { "ax305", &gAxRalts,},
    [MONSTER_KIRLIA - 1] = { "ax306", &gAxKirlia,},
    [MONSTER_GARDEVOIR - 1] = { "ax307", &gAxGardevoir,},
    [MONSTER_SURSKIT - 1] = { "ax308", &gAxSurskit,},
    [MONSTER_MASQUERAIN - 1] = { "ax309", &gAxMasquerain,},
    [MONSTER_SHROOMISH - 1] = { "ax310", &gAxShroomish,},
    [MONSTER_BRELOOM - 1] = { "ax311", &gAxBreloom,},
#ifdef SKY_STORY
    [MONSTER_SLAKOTH - 1] = { "ax312", &gAxSlakothsky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_SLAKOTH - 1] = { "ax312", &gAxSlakoth,},
#endif
#ifdef SKY_STORY
    [MONSTER_VIGOROTH - 1] = { "ax313", &gAxVigorothsky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_VIGOROTH - 1] = { "ax313", &gAxVigoroth,},
#endif
    [MONSTER_SLAKING - 1] = { "ax314", &gAxSlaking,},
    [MONSTER_NINCADA - 1] = { "ax315", &gAxNincada,},
    [MONSTER_NINJASK - 1] = { "ax316", &gAxNinjask,},
    [MONSTER_SHEDINJA - 1] = { "ax317", &gAxShedinja,},
    [MONSTER_WHISMUR - 1] = { "ax318", &gAxWhismur,},
#ifdef SKY_STORY
    [MONSTER_LOUDRED - 1] = { "ax319", &gAxLoudredsky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_LOUDRED - 1] = { "ax319", &gAxLoudred,},
#endif
    [MONSTER_EXPLOUD - 1] = { "ax320", &gAxExploud,},
    [MONSTER_MAKUHITA - 1] = { "ax321", &gAxMakuhita,},
    [MONSTER_HARIYAMA - 1] = { "ax322", &gAxHariyama,},
#ifdef SKY_STORY
    [MONSTER_AZURILL - 1] = { "ax323", &gAxAzurillsky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_AZURILL - 1] = { "ax323", &gAxAzurill,},
#endif
    [MONSTER_NOSEPASS - 1] = { "ax324", &gAxNosepass,},
#ifdef SKY_STORY
    [MONSTER_SKITTY - 1] = { "ax325", &gAxSkittysky,}, /* Red sprite + EoS ground groups */
#else
    [MONSTER_SKITTY - 1] = { "ax325", &gAxSkitty,},
#endif
    [MONSTER_DELCATTY - 1] = { "ax326", &gAxDelcatty,},
#ifdef SKY_STORY
    [MONSTER_SABLEYE - 1] = { "ax327", &gAxSableyesky,}, /* Red sprite + EoS ground groups */
#else
    [MONSTER_SABLEYE - 1] = { "ax327", &gAxSableye,},
#endif
    [MONSTER_MAWILE - 1] = { "ax328", &gAxMawile,},
    [MONSTER_ARON - 1] = { "ax329", &gAxAron,},
    [MONSTER_LAIRON - 1] = { "ax330", &gAxLairon,},
    [MONSTER_AGGRON - 1] = { "ax331", &gAxAggron,},
    [MONSTER_MEDITITE - 1] = { "ax332", &gAxMeditite,},
    [MONSTER_MEDICHAM - 1] = { "ax333", &gAxMedicham,},
    [MONSTER_ELECTRIKE - 1] = { "ax334", &gAxElectrike,},
    [MONSTER_MANECTRIC - 1] = { "ax335", &gAxManectric,},
    [MONSTER_PLUSLE - 1] = { "ax336", &gAxPlusle,},
    [MONSTER_MINUN - 1] = { "ax337", &gAxMinun,},
    [MONSTER_VOLBEAT - 1] = { "ax338", &gAxVolbeat,},
    [MONSTER_ILLUMISE - 1] = { "ax339", &gAxIllumise,},
    [MONSTER_ROSELIA - 1] = { "ax340", &gAxRoselia,},
    [MONSTER_GULPIN - 1] = { "ax341", &gAxGulpin,},
    [MONSTER_SWALOT - 1] = { "ax342", &gAxSwalot,},
    [MONSTER_CARVANHA - 1] = { "ax343", &gAxCarvanha,},
    [MONSTER_SHARPEDO - 1] = { "ax344", &gAxSharpedo,},
    [MONSTER_WAILMER - 1] = { "ax345", &gAxWailmer,},
    [MONSTER_WAILORD - 1] = { "ax346", &gAxWailord,},
    [MONSTER_NUMEL - 1] = { "ax347", &gAxNumel,},
#ifdef SKY_STORY
    [MONSTER_CAMERUPT - 1] = { "ax348", &gAxCameruptsky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_CAMERUPT - 1] = { "ax348", &gAxCamerupt,},
#endif
#ifdef SKY_STORY
    [MONSTER_TORKOAL - 1] = { "ax349", &gAxTorkoalsky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_TORKOAL - 1] = { "ax349", &gAxTorkoal,},
#endif
#ifdef SKY_STORY
    [MONSTER_SPOINK - 1] = { "ax350", &gAxSpoinksky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_SPOINK - 1] = { "ax350", &gAxSpoink,},
#endif
    [MONSTER_GRUMPIG - 1] = { "ax351", &gAxGrumpig,},
#ifdef SKY_STORY
    [MONSTER_SPINDA - 1] = { "ax352", &gAxSpindasky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_SPINDA - 1] = { "ax352", &gAxSpinda,},
#endif
    [MONSTER_TRAPINCH - 1] = { "ax353", &gAxTrapinch,},
    [MONSTER_VIBRAVA - 1] = { "ax354", &gAxVibrava,},
    [MONSTER_FLYGON - 1] = { "ax355", &gAxFlygon,},
    [MONSTER_CACNEA - 1] = { "ax356", &gAxCacnea,},
    [MONSTER_CACTURNE - 1] = { "ax357", &gAxCacturne,},
    [MONSTER_SWABLU - 1] = { "ax358", &gAxSwablu,},
    [MONSTER_ALTARIA - 1] = { "ax359", &gAxAltaria,},
#ifdef SKY_STORY
    [MONSTER_ZANGOOSE - 1] = { "ax360", &gAxZangoosesky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_ZANGOOSE - 1] = { "ax360", &gAxZangoose,},
#endif
    [MONSTER_SEVIPER - 1] = { "ax361", &gAxSeviper,},
    [MONSTER_LUNATONE - 1] = { "ax362", &gAxLunatone,},
    [MONSTER_SOLROCK - 1] = { "ax363", &gAxSolrock,},
    [MONSTER_BARBOACH - 1] = { "ax364", &gAxBarboach,},
    [MONSTER_WHISCASH - 1] = { "ax365", &gAxWhiscash,},
#ifdef SKY_STORY
    [MONSTER_CORPHISH - 1] = { "ax366", &gAxCorphishsky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_CORPHISH - 1] = { "ax366", &gAxCorphish,},
#endif
    [MONSTER_CRAWDAUNT - 1] = { "ax367", &gAxCrawdaunt,},
    [MONSTER_BALTOY - 1] = { "ax368", &gAxBaltoy,},
    [MONSTER_CLAYDOL - 1] = { "ax369", &gAxClaydol,},
    [MONSTER_LILEEP - 1] = { "ax370", &gAxLileep,},
    [MONSTER_CRADILY - 1] = { "ax371", &gAxCradily,},
    [MONSTER_ANORITH - 1] = { "ax372", &gAxAnorith,},
    [MONSTER_ARMALDO - 1] = { "ax373", &gAxArmaldo,},
    [MONSTER_FEEBAS - 1] = { "ax374", &gAxFeebas,},
    [MONSTER_MILOTIC - 1] = { "ax375", &gAxMilotic,},
    [MONSTER_CASTFORM - 1] = { "ax376", &gAxCastform,},
    [MONSTER_CASTFORM_SNOWY - 1] = { "ax377", &gAxCastformSnowy,},
    [MONSTER_CASTFORM_SUNNY - 1] = { "ax378", &gAxCastformSunny,},
    [MONSTER_CASTFORM_RAINY - 1] = { "ax379", &gAxCastformRainy,},
#ifdef SKY_STORY
    [MONSTER_KECLEON - 1] = { "ax380", &gAxKecleonsky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_KECLEON - 1] = { "ax380", &gAxKecleon,},
#endif
#ifdef SKY_STORY
    [MONSTER_SHUPPET - 1] = { "ax381", &gAxShuppetsky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_SHUPPET - 1] = { "ax381", &gAxShuppet,},
#endif
    [MONSTER_BANETTE - 1] = { "ax382", &gAxBanette,},
#ifdef SKY_STORY
    [MONSTER_DUSKULL - 1] = { "ax383", &gAxDuskullsky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_DUSKULL - 1] = { "ax383", &gAxDuskull,},
#endif
    [MONSTER_DUSCLOPS - 1] = { "ax384", &gAxDusclops,},
    [MONSTER_TROPIUS - 1] = { "ax385", &gAxTropius,},
#ifdef SKY_STORY
    [MONSTER_CHIMECHO - 1] = { "ax386", &gAxChimechosky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_CHIMECHO - 1] = { "ax386", &gAxChimecho,},
#endif
    [MONSTER_ABSOL - 1] = { "ax387", &gAxAbsol,},
#ifdef SKY_STORY
    [MONSTER_WYNAUT - 1] = { "ax388", &gAxWynautsky,}, /* EoS sprite + ground groups */
#else
    [MONSTER_WYNAUT - 1] = { "ax388", &gAxWynaut,},
#endif
    [MONSTER_SNORUNT - 1] = { "ax389", &gAxSnorunt,},
    [MONSTER_GLALIE - 1] = { "ax390", &gAxGlalie,},
    [MONSTER_SPHEAL - 1] = { "ax391", &gAxSpheal,},
    [MONSTER_SEALEO - 1] = { "ax392", &gAxSealeo,},
    [MONSTER_WALREIN - 1] = { "ax393", &gAxWalrein,},
    [MONSTER_CLAMPERL - 1] = { "ax394", &gAxClamperl,},
    [MONSTER_HUNTAIL - 1] = { "ax395", &gAxHuntail,},
    [MONSTER_GOREBYSS - 1] = { "ax396", &gAxGorebyss,},
    [MONSTER_RELICANTH - 1] = { "ax397", &gAxRelicanth,},
    [MONSTER_LUVDISC - 1] = { "ax398", &gAxLuvdisc,},
    [MONSTER_BAGON - 1] = { "ax399", &gAxBagon,},
    [MONSTER_SHELGON - 1] = { "ax400", &gAxShelgon,},
    [MONSTER_SALAMENCE - 1] = { "ax401", &gAxSalamence,},
    [MONSTER_BELDUM - 1] = { "ax402", &gAxBeldum,},
    [MONSTER_METANG - 1] = { "ax403", &gAxMetang,},
    [MONSTER_METAGROSS - 1] = { "ax404", &gAxMetagross,},
    [MONSTER_REGIROCK - 1] = { "ax405", &gAxRegirock,},
    [MONSTER_REGICE - 1] = { "ax406", &gAxRegice,},
    [MONSTER_REGISTEEL - 1] = { "ax407", &gAxRegisteel,},
    [MONSTER_LATIAS - 1] = { "ax408", &gAxLatias,},
    [MONSTER_LATIOS - 1] = { "ax409", &gAxLatios,},
    [MONSTER_KYOGRE - 1] = { "ax410", &gAxKyogre,},
#ifdef SKY_STORY
    [MONSTER_GROUDON - 1] = { "ax411", &gAxGroudonsky,}, /* Red sprite + EoS ground groups (the illusion's flicker) */
#else
    [MONSTER_GROUDON - 1] = { "ax411", &gAxGroudon,},
#endif
    [MONSTER_RAYQUAZA - 1] = { "ax412", &gAxRayquaza,},
    [MONSTER_JIRACHI - 1] = { "ax413", &gAxJirachi,},
    [MONSTER_DEOXYS_NORMAL - 1] = { "ax414", &gAxDeoxysNormal,},
    [MONSTER_UNOWN_EMARK - 1] = { "ax415", &gAxUnownEmark,},
    [MONSTER_UNOWN_QMARK - 1] = { "ax416", &gAxUnownQmark,},
    [MONSTER_DEOXYS_ATTACK - 1] = { "ax417", &gAxDeoxysAttack,},
    [MONSTER_DEOXYS_DEFENSE - 1] = { "ax418", &gAxDeoxysDefense,},
    [MONSTER_DEOXYS_SPEED - 1] = { "ax419", &gAxDeoxysSpeed,},
#ifdef SKY_STORY
    [MONSTER_MUNCHLAX - 1] = { "ax420", &gAxMunchlaxsky,}, /* EoS sprite */
#else
    [MONSTER_MUNCHLAX - 1] = { "ax420", &gAxMunchlax,},
#endif
    [MONSTER_DECOY - 1] = { "ax421", &gAxDecoy,},
    [MONSTER_STATUE - 1] = { "ax422", &gAxStatue,},
    [MONSTER_RAYQUAZA_CUTSCENE - 1] = { "ax423", &gAxRayquazaCutscene,},
#ifdef SKY_STORY
    /* Explorers of Sky demake: Gen 4 sprites (tools/convert_eos_wan_to_ax.py). */
    [MONSTER_TURTWIG - 1] = { "ax424", &gAxTurtwig,},
    [MONSTER_GROTLE - 1] = { "ax425", &gAxGrotle,},
    [MONSTER_TORTERRA - 1] = { "ax426", &gAxTorterra,},
    [MONSTER_CHIMCHAR - 1] = { "ax427", &gAxChimchar,},
    [MONSTER_MONFERNO - 1] = { "ax428", &gAxMonferno,},
    [MONSTER_INFERNAPE - 1] = { "ax429", &gAxInfernape,},
    [MONSTER_PIPLUP - 1] = { "ax430", &gAxPiplup,},
    [MONSTER_PRINPLUP - 1] = { "ax431", &gAxPrinplup,},
    [MONSTER_EMPOLEON - 1] = { "ax432", &gAxEmpoleon,},
    [MONSTER_STARLY - 1] = { "ax433", &gAxStarly,},
    [MONSTER_STARAVIA - 1] = { "ax434", &gAxStaravia,},
    [MONSTER_STARAPTOR - 1] = { "ax435", &gAxStaraptor,},
    [MONSTER_BIDOOF - 1] = { "ax436", &gAxBidoof,},
    [MONSTER_BIBAREL - 1] = { "ax437", &gAxBibarel,},
    [MONSTER_KRICKETOT - 1] = { "ax438", &gAxKricketot,},
    [MONSTER_KRICKETUNE - 1] = { "ax439", &gAxKricketune,},
    [MONSTER_SHINX - 1] = { "ax440", &gAxShinx,},
    [MONSTER_LUXIO - 1] = { "ax441", &gAxLuxio,},
    [MONSTER_LUXRAY - 1] = { "ax442", &gAxLuxray,},
    [MONSTER_BUDEW - 1] = { "ax443", &gAxBudew,},
    [MONSTER_ROSERADE - 1] = { "ax444", &gAxRoserade,},
    [MONSTER_CRANIDOS - 1] = { "ax445", &gAxCranidos,},
    [MONSTER_RAMPARDOS - 1] = { "ax446", &gAxRampardos,},
    [MONSTER_SHIELDON - 1] = { "ax447", &gAxShieldon,},
    [MONSTER_BASTIODON - 1] = { "ax448", &gAxBastiodon,},
    [MONSTER_BURMY - 1] = { "ax449", &gAxBurmy,},
    [MONSTER_WORMADAM - 1] = { "ax450", &gAxWormadam,},
    [MONSTER_MOTHIM - 1] = { "ax451", &gAxMothim,},
    [MONSTER_COMBEE - 1] = { "ax452", &gAxCombee,},
    [MONSTER_VESPIQUEN - 1] = { "ax453", &gAxVespiquen,},
    [MONSTER_PACHIRISU - 1] = { "ax454", &gAxPachirisu,},
    [MONSTER_BUIZEL - 1] = { "ax455", &gAxBuizel,},
    [MONSTER_FLOATZEL - 1] = { "ax456", &gAxFloatzel,},
    [MONSTER_CHERUBI - 1] = { "ax457", &gAxCherubi,},
    [MONSTER_CHERRIM - 1] = { "ax458", &gAxCherrim,},
    [MONSTER_SHELLOS - 1] = { "ax459", &gAxShellos,},
    [MONSTER_GASTRODON - 1] = { "ax460", &gAxGastrodon,},
    [MONSTER_AMBIPOM - 1] = { "ax461", &gAxAmbipom,},
    [MONSTER_DRIFLOON - 1] = { "ax462", &gAxDrifloon,},
    [MONSTER_DRIFBLIM - 1] = { "ax463", &gAxDrifblim,},
    [MONSTER_BUNEARY - 1] = { "ax464", &gAxBuneary,},
    [MONSTER_LOPUNNY - 1] = { "ax465", &gAxLopunny,},
    [MONSTER_MISMAGIUS - 1] = { "ax466", &gAxMismagius,},
    [MONSTER_HONCHKROW - 1] = { "ax467", &gAxHonchkrow,},
    [MONSTER_GLAMEOW - 1] = { "ax468", &gAxGlameow,},
    [MONSTER_PURUGLY - 1] = { "ax469", &gAxPurugly,},
    [MONSTER_CHINGLING - 1] = { "ax470", &gAxChingling,},
    [MONSTER_STUNKY - 1] = { "ax471", &gAxStunky,},
    [MONSTER_SKUNTANK - 1] = { "ax472", &gAxSkuntank,},
    [MONSTER_BRONZOR - 1] = { "ax473", &gAxBronzor,},
    [MONSTER_BRONZONG - 1] = { "ax474", &gAxBronzong,},
    [MONSTER_BONSLY - 1] = { "ax475", &gAxBonsly,},
    [MONSTER_MIME_JR - 1] = { "ax476", &gAxMimeJr,},
    [MONSTER_HAPPINY - 1] = { "ax477", &gAxHappiny,},
    [MONSTER_CHATOT - 1] = { "ax478", &gAxChatot,},
    [MONSTER_SPIRITOMB - 1] = { "ax479", &gAxSpiritomb,},
    [MONSTER_GIBLE - 1] = { "ax480", &gAxGible,},
    [MONSTER_GABITE - 1] = { "ax481", &gAxGabite,},
    [MONSTER_GARCHOMP - 1] = { "ax482", &gAxGarchomp,},
    [MONSTER_RIOLU - 1] = { "ax483", &gAxRiolu,},
    [MONSTER_LUCARIO - 1] = { "ax484", &gAxLucario,},
    [MONSTER_HIPPOPOTAS - 1] = { "ax485", &gAxHippopotas,},
    [MONSTER_HIPPOWDON - 1] = { "ax486", &gAxHippowdon,},
    [MONSTER_SKORUPI - 1] = { "ax487", &gAxSkorupi,},
    [MONSTER_DRAPION - 1] = { "ax488", &gAxDrapion,},
    [MONSTER_CROAGUNK - 1] = { "ax489", &gAxCroagunk,},
    [MONSTER_TOXICROAK - 1] = { "ax490", &gAxToxicroak,},
    [MONSTER_CARNIVINE - 1] = { "ax491", &gAxCarnivine,},
    [MONSTER_FINNEON - 1] = { "ax492", &gAxFinneon,},
    [MONSTER_LUMINEON - 1] = { "ax493", &gAxLumineon,},
    [MONSTER_MANTYKE - 1] = { "ax494", &gAxMantyke,},
    [MONSTER_SNOVER - 1] = { "ax495", &gAxSnover,},
    [MONSTER_ABOMASNOW - 1] = { "ax496", &gAxAbomasnow,},
    [MONSTER_WEAVILE - 1] = { "ax497", &gAxWeavile,},
    [MONSTER_MAGNEZONE - 1] = { "ax498", &gAxMagnezone,},
    [MONSTER_LICKILICKY - 1] = { "ax499", &gAxLickilicky,},
    [MONSTER_RHYPERIOR - 1] = { "ax500", &gAxRhyperior,},
    [MONSTER_TANGROWTH - 1] = { "ax501", &gAxTangrowth,},
    [MONSTER_ELECTIVIRE - 1] = { "ax502", &gAxElectivire,},
    [MONSTER_MAGMORTAR - 1] = { "ax503", &gAxMagmortar,},
    [MONSTER_TOGEKISS - 1] = { "ax504", &gAxTogekiss,},
    [MONSTER_YANMEGA - 1] = { "ax505", &gAxYanmega,},
    [MONSTER_LEAFEON - 1] = { "ax506", &gAxLeafeon,},
    [MONSTER_GLACEON - 1] = { "ax507", &gAxGlaceon,},
    [MONSTER_GLISCOR - 1] = { "ax508", &gAxGliscor,},
    [MONSTER_MAMOSWINE - 1] = { "ax509", &gAxMamoswine,},
    [MONSTER_PORYGON_Z - 1] = { "ax510", &gAxPorygonZ,},
    [MONSTER_GALLADE - 1] = { "ax511", &gAxGallade,},
    [MONSTER_PROBOPASS - 1] = { "ax512", &gAxProbopass,},
    [MONSTER_DUSKNOIR - 1] = { "ax513", &gAxDusknoir,},
    [MONSTER_FROSLASS - 1] = { "ax514", &gAxFroslass,},
    [MONSTER_ROTOM - 1] = { "ax515", &gAxRotom,},
    [MONSTER_UXIE - 1] = { "ax516", &gAxUxie,},
    [MONSTER_MESPRIT - 1] = { "ax517", &gAxMesprit,},
    [MONSTER_AZELF - 1] = { "ax518", &gAxAzelf,},
    [MONSTER_DIALGA - 1] = { "ax519", &gAxDialga,},
    [MONSTER_PALKIA - 1] = { "ax520", &gAxPalkia,},
    [MONSTER_HEATRAN - 1] = { "ax521", &gAxHeatran,},
    [MONSTER_REGIGIGAS - 1] = { "ax522", &gAxRegigigas,},
    [MONSTER_GIRATINA - 1] = { "ax523", &gAxGiratina,},
    [MONSTER_CRESSELIA - 1] = { "ax524", &gAxCresselia,},
    [MONSTER_PHIONE - 1] = { "ax525", &gAxPhione,},
    [MONSTER_MANAPHY - 1] = { "ax526", &gAxManaphy,},
    [MONSTER_DARKRAI - 1] = { "ax527", &gAxDarkrai,},
    [MONSTER_SHAYMIN - 1] = { "ax528", &gAxShaymin,},
    /* extra sprite files (sorted after "ax528", before "kao"): the angry
     * Wigglytuff (EoS NPC_DARK_PUKURIN), opened by its actor kind */
    [MONSTER_SHAYMIN] = { "axw40", &gAxWigglytuffangrysky,},
    /* Shaymin's Sky Forme (EoS NPC_SHEIMI_FC), opened by its actor kind */
    [MONSTER_SHAYMIN + 1] = { "axw52", &gAxShayminsky,},
#endif
    [423 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao001", gKaoBulbasaur,},
    [424 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao004", gKaoCharmander,},
    [425 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao006", gKaoCharizard,},
    [426 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao007", gKaoSquirtle,},
    [427 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao009", gKaoBlastoise,},
    [428 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao010", gKaoCaterpie,},
    [429 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao011", gKaoMetapod,},
    [430 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao012", gKaoButterfree,},
    [431 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao023", gKaoEkans,},
    [432 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao025", gKaoPikachu,},
    [433 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao038", gKaoNinetales,},
    [434 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao040", gKaoWigglytuff,},
    [435 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao050", gKaoDiglett,},
    [436 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao051", gKaoDugtrio,},
    [437 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao052", gKaoMeowth,},
    [438 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao053", gKaoPersian,},
    [439 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao054", gKaoPsyduck,},
    [440 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao056", gKaoMankey,},
    [441 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao065", gKaoAlakazam,},
    [442 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao066", gKaoMachop,},
    [443 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao069", gKaoBellsprout,},
    [444 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao076", gKaoGolem,},
    [445 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao081", gKaoMagnemite,},
    [446 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao094", gKaoGengar,},
    [447 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao104", gKaoCubone,},
    [448 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao115", gKaoKangaskhan,},
    [449 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao133", gKaoEevee,},
    [450 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao144", gKaoArticuno,},
    [451 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao145", gKaoZapdos,},
    [452 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao146", gKaoMoltres,},
    [453 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao150", gKaoMewtwo,},
    [454 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao152", gKaoChikorita,},
    [455 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao155", gKaoCyndaquil,},
    [456 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao158", gKaoTotodile,},
    [457 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao178", gKaoXatu,},
    [458 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao189", gKaoJumpluff,},
    [459 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao227", gKaoWobbuffet,},
    [460 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao234", gKaoSnubbull,},
    [461 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao235", gKaoGranbull,},
    [462 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao249", gKaoOctillery,},
    [463 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao252", gKaoSkarmory,},
    [464 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao260", gKaoSmeargle,},
    [465 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao268", gKaoRaikou,},
    [466 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao269", gKaoEntei,},
    [467 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao270", gKaoSuicune,},
    [468 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao273", gKaoTyranitar,},
    [469 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao274", gKaoLugia,},
    [470 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao275", gKaoHoOh,},
    [471 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao277", gKaoTreecko,},
    [472 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao280", gKaoTorchic,},
    [473 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao283", gKaoMudkip,},
    [474 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao296", gKaoLombre,},
    [475 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao300", gKaoShiftry,},
    [476 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao304", gKaoPelipper,},
    [477 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao307", gKaoGardevoir,},
    [478 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao321", gKaoMakuhita,},
    [479 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao325", gKaoSkitty,},
    [480 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao333", gKaoMedicham,},
    [481 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao341", gKaoGulpin,},
    [482 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao352", gKaoSpinda,},
    [483 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao365", gKaoWhiscash,},
    [484 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao380", gKaoKecleon,},
    [485 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao387", gKaoAbsol,},
    [486 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao388", gKaoWynaut,},
    [487 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao408", gKaoLatias,},
    [488 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao409", gKaoLatios,},
    [489 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao410", gKaoKyogre,},
    [490 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao411", gKaoGroudon,},
    [491 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao412", gKaoRayquaza,},
    [492 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao413", gKaoJirachi,},
    [493 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao414", gKaoDeoxysNormal,},
    [494 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao420", gKaoMunchlax,},
    [495 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "kao423", gKaoRayquazaCutscene,},
    [496 + SKY_GEN4_AX_COUNT + SKY_EXTRA_AX_COUNT] = { "palet", gAxMonsPalette,},
};
