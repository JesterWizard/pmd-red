#include "global.h"
#include "globaldata.h"
#include "map_files_table.h"

const struct MapFilesStruct gMapFilesTable[MAP_FILE_ID_COUNT] = {
    [MAP_FILE_ID_SQUARE] = {
        .bplFileName = "T00P01",
        .bpcFileName = "T00P01c",
        .bmaFileName = "T00P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_POKEMON_SQUARE] = {
        .bplFileName = "T01P01",
        .bpcFileName = "T01P01c",
        .bmaFileName = "T01P01m",
        .bpaFileNames = {"T01P011", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_WHISCASH_POND] = {
        .bplFileName = "T01P02A",
        .bpcFileName = "T01P02c",
        .bmaFileName = "T01P02Am",
        .bpaFileNames = {"T01P021", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_WHISCASH_POND_OPEN] = {
        .bplFileName = "T01P02B",
        .bpcFileName = "T01P02c",
        .bmaFileName = "T01P02Bm",
        .bpaFileNames = {"T01P021", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_PELIPPER_POST_OFFICE] = {
        .bplFileName = "T01P03",
        .bpcFileName = "T01P03c",
        .bmaFileName = "T01P03m",
        .bpaFileNames = {"T01P031", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_PELIPPER_POST_OFFICE_INSIDE] = {
        .bplFileName = "T01P04",
        .bpcFileName = "T01P04c",
        .bmaFileName = "T01P04m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_MAKUHITA_DOJO] = {
        .bplFileName = "T01P05",
        .bpcFileName = "T01P05c",
        .bmaFileName = "T01P05m",
        .bpaFileNames = {"T01P051", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_MAKUHITA_DOJO_INSIDE] = {
        .bplFileName = "T01P06",
        .bpcFileName = "T01P06c",
        .bmaFileName = "T01P06m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_LUMINOUS_CAVE] = {
        .bplFileName = "T01P07",
        .bpcFileName = "T01P07c",
        .bmaFileName = "T01P07m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_UNK_9] = {
        .bplFileName = "T01P07W",
        .bpcFileName = "T01P07Wc",
        .bmaFileName = "T01P07Wm",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_PIKACHU_BASIC] = {
        .bplFileName = "B01P01A",
        .bpcFileName = "B01P01Ac",
        .bmaFileName = "B01P01Am",
        .bpaFileNames = {"B01P01A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_PIKACHU_CONSTRUCTION] = {
        .bplFileName = "B01P01B",
        .bpcFileName = "B01P01Bc",
        .bmaFileName = "B01P01Bm",
        .bpaFileNames = {"B01P01B1", NULL, "B01P01B3", NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_PIKACHU_FINAL] = {
        .bplFileName = "B01P01C",
        .bpcFileName = "B01P01Cc",
        .bmaFileName = "B01P01Cm",
        .bpaFileNames = {"B01P01C1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_PIKACHU_BASIC] = {
        .bplFileName = "B01P02A",
        .bpcFileName = "B01P02c",
        .bmaFileName = "B01P02Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_PIKACHU_CONSTRUCTION] = {
        .bplFileName = "B01P02B",
        .bpcFileName = "B01P02c",
        .bmaFileName = "B01P02Bm",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_PIKACHU_FINAL] = {
        .bplFileName = "B01P02C",
        .bpcFileName = "B01P02Cc",
        .bmaFileName = "B01P02Cm",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_MEOWTH_BASIC] = {
        .bplFileName = "B02P01A",
        .bpcFileName = "B01P01Ac",
        .bmaFileName = "B01P01Am",
        .bpaFileNames = {"B01P01A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_MEOWTH_CONSTRUCTION] = {
        .bplFileName = "B02P01B",
        .bpcFileName = "B01P01Bc",
        .bmaFileName = "B01P01Bm",
        .bpaFileNames = {"B01P01B1", NULL, "B02P01B3", NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_MEOWTH_FINAL] = {
        .bplFileName = "B02P01C",
        .bpcFileName = "B02P01Cc",
        .bmaFileName = "B02P01Cm",
        .bpaFileNames = {"B02P01C1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_MEOWTH_BASIC] = {
        .bplFileName = "B02P02A",
        .bpcFileName = "B01P02c",
        .bmaFileName = "B01P02Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_MEOWTH_CONSTRUCTION] = {
        .bplFileName = "B02P02B",
        .bpcFileName = "B01P02c",
        .bmaFileName = "B01P02Bm",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_MEOWTH_FINAL] = {
        .bplFileName = "B02P02C",
        .bpcFileName = "B01P02Cc",
        .bmaFileName = "B01P02Cm",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_EEVEE_BASIC] = {
        .bplFileName = "B03P01A",
        .bpcFileName = "B01P01Ac",
        .bmaFileName = "B01P01Am",
        .bpaFileNames = {"B01P01A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_EEVEE_CONSTRUCTION] = {
        .bplFileName = "B03P01B",
        .bpcFileName = "B01P01Bc",
        .bmaFileName = "B01P01Bm",
        .bpaFileNames = {"B01P01B1", NULL, "B03P01B3", NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_EEVEE_FINAL] = {
        .bplFileName = "B03P01C",
        .bpcFileName = "B03P01Cc",
        .bmaFileName = "B03P01Cm",
        .bpaFileNames = {"B03P01C1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_EEVEE_BASIC] = {
        .bplFileName = "B03P02A",
        .bpcFileName = "B01P02c",
        .bmaFileName = "B01P02Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_EEVEE_CONSTRUCTION] = {
        .bplFileName = "B03P02B",
        .bpcFileName = "B01P02c",
        .bmaFileName = "B01P02Bm",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_EEVEE_FINAL] = {
        .bplFileName = "B03P02C",
        .bpcFileName = "B01P02Cc",
        .bmaFileName = "B01P02Cm",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_SKITTY_BASIC] = {
        .bplFileName = "B04P01A",
        .bpcFileName = "B01P01Ac",
        .bmaFileName = "B01P01Am",
        .bpaFileNames = {"B01P01A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_SKITTY_CONSTRUCTION] = {
        .bplFileName = "B04P01B",
        .bpcFileName = "B01P01Bc",
        .bmaFileName = "B01P01Bm",
        .bpaFileNames = {"B01P01B1", NULL, "B04P01B3", NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_SKITTY_FINAL] = {
        .bplFileName = "B04P01C",
        .bpcFileName = "B04P01Cc",
        .bmaFileName = "B04P01Cm",
        .bpaFileNames = {"B04P01C1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_SKITTY_BASIC] = {
        .bplFileName = "B04P02A",
        .bpcFileName = "B01P02c",
        .bmaFileName = "B01P02Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_SKITTY_CONSTRUCTION] = {
        .bplFileName = "B04P02B",
        .bpcFileName = "B01P02c",
        .bmaFileName = "B01P02Bm",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_SKITTY_FINAL] = {
        .bplFileName = "B04P02C",
        .bpcFileName = "B01P02Cc",
        .bmaFileName = "B01P02Cm",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_SQUIRTLE_BASIC] = {
        .bplFileName = "B05P01A",
        .bpcFileName = "B05P01Ac",
        .bmaFileName = "B05P01Am",
        .bpaFileNames = {"B05P01A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_SQUIRTLE_CONSTRUCTION] = {
        .bplFileName = "B05P01B",
        .bpcFileName = "B05P01Bc",
        .bmaFileName = "B05P01Bm",
        .bpaFileNames = {"B05P01B1", NULL, "B05P01B3", NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_SQUIRTLE_FINAL] = {
        .bplFileName = "B05P01C",
        .bpcFileName = "B05P01Cc",
        .bmaFileName = "B05P01Cm",
        .bpaFileNames = {"B05P01C1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_SQUIRTLE_BASIC] = {
        .bplFileName = "B05P02A",
        .bpcFileName = "B05P02c",
        .bmaFileName = "B05P02Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_SQUIRTLE_CONSTRUCTION] = {
        .bplFileName = "B05P02B",
        .bpcFileName = "B05P02c",
        .bmaFileName = "B05P02Bm",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_SQUIRTLE_FINAL] = {
        .bplFileName = "B05P02C",
        .bpcFileName = "B05P02Cc",
        .bmaFileName = "B05P02Cm",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_TOTODILE_BASIC] = {
        .bplFileName = "B06P01A",
        .bpcFileName = "B05P01Ac",
        .bmaFileName = "B05P01Am",
        .bpaFileNames = {"B05P01A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_TOTODILE_CONSTRUCTION] = {
        .bplFileName = "B06P01B",
        .bpcFileName = "B05P01Bc",
        .bmaFileName = "B05P01Bm",
        .bpaFileNames = {"B05P01B1", NULL, "B06P01B3", NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_TOTODILE_FINAL] = {
        .bplFileName = "B06P01C",
        .bpcFileName = "B06P01Cc",
        .bmaFileName = "B06P01Cm",
        .bpaFileNames = {"B06P01C1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_TOTODILE_BASIC] = {
        .bplFileName = "B06P02A",
        .bpcFileName = "B05P02c",
        .bmaFileName = "B05P02Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_TOTODILE_CONSTRUCTION] = {
        .bplFileName = "B06P02B",
        .bpcFileName = "B05P02c",
        .bmaFileName = "B05P02Bm",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_TOTODILE_FINAL] = {
        .bplFileName = "B06P02C",
        .bpcFileName = "B05P02Cc",
        .bmaFileName = "B05P02Cm",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_MUDKIP_BASIC] = {
        .bplFileName = "B07P01A",
        .bpcFileName = "B05P01Ac",
        .bmaFileName = "B05P01Am",
        .bpaFileNames = {"B05P01A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_MUDKIP_CONSTRUCTION] = {
        .bplFileName = "B07P01B",
        .bpcFileName = "B05P01Bc",
        .bmaFileName = "B05P01Bm",
        .bpaFileNames = {"B05P01B1", NULL, "B07P01B3", NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_MUDKIP_FINAL] = {
        .bplFileName = "B07P01C",
        .bpcFileName = "B07P01Cc",
        .bmaFileName = "B07P01Cm",
        .bpaFileNames = {"B07P01C1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_MUDKIP_BASIC] = {
        .bplFileName = "B07P02A",
        .bpcFileName = "B05P02c",
        .bmaFileName = "B05P02Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_MUDKIP_CONSTRUCTION] = {
        .bplFileName = "B07P02B",
        .bpcFileName = "B05P02c",
        .bmaFileName = "B05P02Bm",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_MUDKIP_FINAL] = {
        .bplFileName = "B07P02C",
        .bpcFileName = "B05P02Cc",
        .bmaFileName = "B05P02Cm",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_PSYDUCK_BASIC] = {
        .bplFileName = "B08P01A",
        .bpcFileName = "B05P01Ac",
        .bmaFileName = "B05P01Am",
        .bpaFileNames = {"B05P01A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_PSYDUCK_CONSTRUCTION] = {
        .bplFileName = "B08P01B",
        .bpcFileName = "B05P01Bc",
        .bmaFileName = "B05P01Bm",
        .bpaFileNames = {"B05P01B1", NULL, "B08P01B3", NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_PSYDUCK_FINAL] = {
        .bplFileName = "B08P01C",
        .bpcFileName = "B08P01Cc",
        .bmaFileName = "B08P01Cm",
        .bpaFileNames = {"B08P01C1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_PSYDUCK_BASIC] = {
        .bplFileName = "B08P02A",
        .bpcFileName = "B05P02c",
        .bmaFileName = "B05P02Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_PSYDUCK_CONSTRUCTION] = {
        .bplFileName = "B08P02B",
        .bpcFileName = "B05P02c",
        .bmaFileName = "B05P02Bm",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_PSYDUCK_FINAL] = {
        .bplFileName = "B08P02C",
        .bpcFileName = "B05P02Cc",
        .bmaFileName = "B05P02Cm",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_CHARMANDER_BASIC] = {
        .bplFileName = "B09P01A",
        .bpcFileName = "B09P01Ac",
        .bmaFileName = "B09P01Am",
        .bpaFileNames = {"B09P01A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_CHARMANDER_CONSTRUCTION] = {
        .bplFileName = "B09P01B",
        .bpcFileName = "B09P01Bc",
        .bmaFileName = "B09P01Bm",
        .bpaFileNames = {"B09P01B1", NULL, "B09P01B3", NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_CHARMANDER_FINAL] = {
        .bplFileName = "B09P01C",
        .bpcFileName = "B09P01Cc",
        .bmaFileName = "B09P01Cm",
        .bpaFileNames = {"B09P01C1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_CHARMANDER_BASIC] = {
        .bplFileName = "B09P02A",
        .bpcFileName = "B09P02c",
        .bmaFileName = "B09P02Am",
        .bpaFileNames = {"B09P021", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_CHARMANDER_CONSTRUCTION] = {
        .bplFileName = "B09P02B",
        .bpcFileName = "B09P02c",
        .bmaFileName = "B09P02Bm",
        .bpaFileNames = {"B09P021", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_CHARMANDER_FINAL] = {
        .bplFileName = "B09P02C",
        .bpcFileName = "B09P02Cc",
        .bmaFileName = "B09P02Cm",
        .bpaFileNames = {"B09P02C1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_TORCHIC_BASIC] = {
        .bplFileName = "B10P01A",
        .bpcFileName = "B09P01Ac",
        .bmaFileName = "B09P01Am",
        .bpaFileNames = {"B09P01A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_TORCHIC_CONSTRUCTION] = {
        .bplFileName = "B10P01B",
        .bpcFileName = "B09P01Bc",
        .bmaFileName = "B09P01Bm",
        .bpaFileNames = {"B09P01B1", NULL, "B10P01B3", NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_TORCHIC_FINAL] = {
        .bplFileName = "B10P01C",
        .bpcFileName = "B10P01Cc",
        .bmaFileName = "B10P01Cm",
        .bpaFileNames = {"B10P01C1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_TORCHIC_BASIC] = {
        .bplFileName = "B10P02A",
        .bpcFileName = "B09P02c",
        .bmaFileName = "B09P02Am",
        .bpaFileNames = {"B09P021", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_TORCHIC_CONSTRUCTION] = {
        .bplFileName = "B10P02B",
        .bpcFileName = "B09P02c",
        .bmaFileName = "B09P02Bm",
        .bpaFileNames = {"B09P021", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_TORCHIC_FINAL] = {
        .bplFileName = "B10P02C",
        .bpcFileName = "B09P02Cc",
        .bmaFileName = "B09P02Cm",
        .bpaFileNames = {"B09P02C1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_CYNDAQUIL_BASIC] = {
        .bplFileName = "B11P01A",
        .bpcFileName = "B09P01Ac",
        .bmaFileName = "B09P01Am",
        .bpaFileNames = {"B09P01A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_CYNDAQUIL_CONSTRUCTION] = {
        .bplFileName = "B11P01B",
        .bpcFileName = "B09P01Bc",
        .bmaFileName = "B09P01Bm",
        .bpaFileNames = {"B09P01B1", NULL, "B11P01B3", NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_CYNDAQUIL_FINAL] = {
        .bplFileName = "B11P01C",
        .bpcFileName = "B11P01Cc",
        .bmaFileName = "B11P01Cm",
        .bpaFileNames = {"B11P01C1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_CYNDAQUIL_BASIC] = {
        .bplFileName = "B11P02A",
        .bpcFileName = "B09P02c",
        .bmaFileName = "B09P02Am",
        .bpaFileNames = {"B09P021", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_CYNDAQUIL_CONSTRUCTION] = {
        .bplFileName = "B11P02B",
        .bpcFileName = "B09P02c",
        .bmaFileName = "B09P02Bm",
        .bpaFileNames = {"B09P021", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_CYNDAQUIL_FINAL] = {
        .bplFileName = "B11P02C",
        .bpcFileName = "B09P02Cc",
        .bmaFileName = "B09P02Cm",
        .bpaFileNames = {"B09P02C1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_CUBONE_BASIC] = {
        .bplFileName = "B12P01A",
        .bpcFileName = "B12P01Ac",
        .bmaFileName = "B12P01Am",
        .bpaFileNames = {"B12P01A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_CUBONE_CONSTRUCTION] = {
        .bplFileName = "B12P01B",
        .bpcFileName = "B12P01Bc",
        .bmaFileName = "B12P01Bm",
        .bpaFileNames = {"B12P01B1", NULL, "B12P01B3", NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_CUBONE_FINAL] = {
        .bplFileName = "B12P01C",
        .bpcFileName = "B12P01Cc",
        .bmaFileName = "B12P01Cm",
        .bpaFileNames = {"B12P01C1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_CUBONE_BASIC] = {
        .bplFileName = "B12P02A",
        .bpcFileName = "B12P02c",
        .bmaFileName = "B12P02Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_CUBONE_CONSTRUCTION] = {
        .bplFileName = "B12P02B",
        .bpcFileName = "B12P02c",
        .bmaFileName = "B12P02Bm",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_CUBONE_FINAL] = {
        .bplFileName = "B12P02C",
        .bpcFileName = "B12P02Cc",
        .bmaFileName = "B12P02Cm",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_MACHOP_BASIC] = {
        .bplFileName = "B13P01A",
        .bpcFileName = "B12P01Ac",
        .bmaFileName = "B12P01Am",
        .bpaFileNames = {"B12P01A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_MACHOP_CONSTRUCTION] = {
        .bplFileName = "B13P01B",
        .bpcFileName = "B12P01Bc",
        .bmaFileName = "B12P01Bm",
        .bpaFileNames = {"B12P01B1", NULL, "B13P01B3", NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_MACHOP_FINAL] = {
        .bplFileName = "B13P01C",
        .bpcFileName = "B13P01Cc",
        .bmaFileName = "B13P01Cm",
        .bpaFileNames = {"B13P01C1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_MACHOP_BASIC] = {
        .bplFileName = "B13P02A",
        .bpcFileName = "B12P02c",
        .bmaFileName = "B12P02Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_MACHOP_CONSTRUCTION] = {
        .bplFileName = "B13P02B",
        .bpcFileName = "B12P02c",
        .bmaFileName = "B12P02Bm",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_MACHOP_FINAL] = {
        .bplFileName = "B13P02C",
        .bpcFileName = "B12P02Cc",
        .bmaFileName = "B12P02Cm",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_BULBASAUR_BASIC] = {
        .bplFileName = "B14P01A",
        .bpcFileName = "B14P01Ac",
        .bmaFileName = "B14P01Am",
        .bpaFileNames = {"B14P01A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_BULBASAUR_CONSTRUCTION] = {
        .bplFileName = "B14P01B",
        .bpcFileName = "B14P01Bc",
        .bmaFileName = "B14P01Bm",
        .bpaFileNames = {"B14P01B1", NULL, "B14P01B3", NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_BULBASAUR_FINAL] = {
        .bplFileName = "B14P01C",
        .bpcFileName = "B14P01Cc",
        .bmaFileName = "B14P01Cm",
        .bpaFileNames = {"B14P01C1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_BULBASAUR_BASIC] = {
        .bplFileName = "B14P02A",
        .bpcFileName = "B14P02c",
        .bmaFileName = "B14P02Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_BULBASAUR_CONSTRUCTION] = {
        .bplFileName = "B14P02B",
        .bpcFileName = "B14P02c",
        .bmaFileName = "B14P02Bm",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_BULBASAUR_FINAL] = {
        .bplFileName = "B14P02C",
        .bpcFileName = "B14P02Cc",
        .bmaFileName = "B14P02Cm",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_CHIKORITA_BASIC] = {
        .bplFileName = "B15P01A",
        .bpcFileName = "B14P01Ac",
        .bmaFileName = "B14P01Am",
        .bpaFileNames = {"B14P01A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_CHIKORITA_CONSTRUCTION] = {
        .bplFileName = "B15P01B",
        .bpcFileName = "B14P01Bc",
        .bmaFileName = "B14P01Bm",
        .bpaFileNames = {"B14P01B1", NULL, "B15P01B3", NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_CHIKORITA_FINAL] = {
        .bplFileName = "B15P01C",
        .bpcFileName = "B15P01Cc",
        .bmaFileName = "B15P01Cm",
        .bpaFileNames = {"B15P01C1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_CHIKORITA_BASIC] = {
        .bplFileName = "B15P02A",
        .bpcFileName = "B14P02c",
        .bmaFileName = "B14P02Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_CHIKORITA_CONSTRUCTION] = {
        .bplFileName = "B15P02B",
        .bpcFileName = "B14P02c",
        .bmaFileName = "B14P02Bm",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_CHIKORITA_FINAL] = {
        .bplFileName = "B15P02C",
        .bpcFileName = "B14P02Cc",
        .bmaFileName = "B14P02Cm",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_TREECKO_BASIC] = {
        .bplFileName = "B16P01A",
        .bpcFileName = "B14P01Ac",
        .bmaFileName = "B14P01Am",
        .bpaFileNames = {"B14P01A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_TREECKO_CONSTRUCTION] = {
        .bplFileName = "B16P01B",
        .bpcFileName = "B14P01Bc",
        .bmaFileName = "B14P01Bm",
        .bpaFileNames = {"B14P01B1", NULL, "B16P01B3", NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_TREECKO_FINAL] = {
        .bplFileName = "B16P01C",
        .bpcFileName = "B16P01Cc",
        .bmaFileName = "B16P01Cm",
        .bpaFileNames = {"B16P01C1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_TREECKO_BASIC] = {
        .bplFileName = "B16P02A",
        .bpcFileName = "B14P02c",
        .bmaFileName = "B14P02Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_TREECKO_CONSTRUCTION] = {
        .bplFileName = "B16P02B",
        .bpcFileName = "B14P02c",
        .bmaFileName = "B14P02Bm",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_INSIDE_TREECKO_FINAL] = {
        .bplFileName = "B16P02C",
        .bpcFileName = "B14P02Cc",
        .bmaFileName = "B14P02Cm",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_BOUNTIFUL_SEA] = {
        .bplFileName = "H01P01",
        .bpcFileName = "H01P01c",
        .bmaFileName = "H01P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_UNK_107] = {
        .bplFileName = "H01P01W",
        .bpcFileName = "H01P01Wc",
        .bmaFileName = "H01P01Wm",
        .bpaFileNames = {"H01P01W1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_TREASURE_SEA] = {
        .bplFileName = "H01P02",
        .bpcFileName = "H01P02c",
        .bmaFileName = "H01P02m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_SERENE_SEA] = {
        .bplFileName = "H01P03",
        .bpcFileName = "H01P03c",
        .bmaFileName = "H01P03m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_DEEP_SEA_FLOOR] = {
        .bplFileName = "H02P01",
        .bpcFileName = "H02P01c",
        .bmaFileName = "H02P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_UNK_111] = {
        .bplFileName = "H02P01W",
        .bpcFileName = "H02P01Wc",
        .bmaFileName = "H02P01Wm",
        .bpaFileNames = {"H02P01W1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_DEEP_SEA_CURRENT] = {
        .bplFileName = "H02P02",
        .bpcFileName = "H02P02c",
        .bmaFileName = "H02P02m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_UNK_113] = {
        .bplFileName = "H02P02W",
        .bpcFileName = "H02P02Wc",
        .bmaFileName = "H02P02Wm",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_SEAFLOOR_CAVE] = {
        .bplFileName = "H02P03",
        .bpcFileName = "H02P03c",
        .bmaFileName = "H02P03m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_UNK_115] = {
        .bplFileName = "H02P03W",
        .bpcFileName = "H02P03Wc",
        .bmaFileName = "H02P03Wm",
        .bpaFileNames = {"H02P03W1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_SHALLOW_BEACH] = {
        .bplFileName = "H03P01",
        .bpcFileName = "H03P01c",
        .bmaFileName = "H03P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_MT_DEEPGREEN] = {
        .bplFileName = "H04P01",
        .bpcFileName = "H04P01c",
        .bmaFileName = "H04P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_MT_CLEFT] = {
        .bplFileName = "H04P02",
        .bpcFileName = "H04P02c",
        .bmaFileName = "H04P02m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_MT_MOONVIEW] = {
        .bplFileName = "H05P01",
        .bpcFileName = "H05P01c",
        .bmaFileName = "H05P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_RAINBOW_PEAK] = {
        .bplFileName = "H05P02",
        .bpcFileName = "H05P02c",
        .bmaFileName = "H05P02m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_WILD_PLAINS] = {
        .bplFileName = "H06P01",
        .bpcFileName = "H06P01c",
        .bmaFileName = "H06P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_BEAU_PLAINS] = {
        .bplFileName = "H06P02",
        .bpcFileName = "H06P02c",
        .bmaFileName = "H06P02m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_SKY_BLUE_PLAINS] = {
        .bplFileName = "H06P03",
        .bpcFileName = "H06P03c",
        .bmaFileName = "H06P03m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_SAFARI] = {
        .bplFileName = "H06P04",
        .bpcFileName = "H06P04c",
        .bmaFileName = "H06P04m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_SCORCHED_PLAINS] = {
        .bplFileName = "H06P05",
        .bpcFileName = "H06P05c",
        .bmaFileName = "H06P05m",
        .bpaFileNames = {"H06P051", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_SACRED_FIELD] = {
        .bplFileName = "H06P06",
        .bpcFileName = "H06P06c",
        .bmaFileName = "H06P06m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_MIST_RISE_FOREST] = {
        .bplFileName = "H07P01",
        .bpcFileName = "H07P01c",
        .bmaFileName = "H07P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_FLYAWAY_FOREST] = {
        .bplFileName = "H07P02",
        .bpcFileName = "H07P02c",
        .bmaFileName = "H07P02m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_OVERGROWN_FOREST] = {
        .bplFileName = "H07P03",
        .bpcFileName = "H07P03c",
        .bmaFileName = "H07P03m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_ENERGETIC_FOREST] = {
        .bplFileName = "H07P04",
        .bpcFileName = "H07P04c",
        .bmaFileName = "H07P04m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_UNK_131] = {
        .bplFileName = "H07P04W",
        .bpcFileName = "H07P04Wc",
        .bmaFileName = "H07P04Wm",
        .bpaFileNames = {"H07P04W1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_MUSHROOM_FOREST] = {
        .bplFileName = "H07P05",
        .bpcFileName = "H07P05c",
        .bmaFileName = "H07P05m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_HEALING_FOREST] = {
        .bplFileName = "H07P06",
        .bpcFileName = "H07P06c",
        .bmaFileName = "H07P06m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_TRANSFORM_FOREST] = {
        .bplFileName = "H07P07",
        .bpcFileName = "H07P07c",
        .bmaFileName = "H07P07m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_SECRETIVE_FOREST] = {
        .bplFileName = "H07P08",
        .bpcFileName = "H07P08c",
        .bmaFileName = "H07P08m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_RUB_A_DUB_RIVER] = {
        .bplFileName = "H08P01",
        .bpcFileName = "H08P01c",
        .bmaFileName = "H08P01m",
        .bpaFileNames = {"H08P011", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_TADPOLE_POND] = {
        .bplFileName = "H09P01",
        .bpcFileName = "H09P01c",
        .bmaFileName = "H09P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_TURTLESHELL_POND] = {
        .bplFileName = "H09P02",
        .bpcFileName = "H09P02c",
        .bmaFileName = "H09P02m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_MYSTIC_LAKE] = {
        .bplFileName = "H10P01",
        .bpcFileName = "H10P01c",
        .bmaFileName = "H10P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_WATERFALL_LAKE] = {
        .bplFileName = "H10P02",
        .bpcFileName = "H10P02c",
        .bmaFileName = "H10P02m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_PEANUT_SWAMP] = {
        .bplFileName = "H11P01",
        .bpcFileName = "H11P01c",
        .bmaFileName = "H11P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_POISON_SWAMP] = {
        .bplFileName = "H12P01",
        .bpcFileName = "H12P01c",
        .bmaFileName = "H12P01m",
        .bpaFileNames = {"H12P011", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_ECHO_CAVE] = {
        .bplFileName = "H13P01",
        .bpcFileName = "H13P01c",
        .bmaFileName = "H13P01m",
        .bpaFileNames = {"H13P011", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_CRYPTIC_CAVE] = {
        .bplFileName = "H13P02",
        .bpcFileName = "H13P02c",
        .bmaFileName = "H13P02m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_DRAGON_CAVE] = {
        .bplFileName = "H13P03",
        .bpcFileName = "H13P03c",
        .bmaFileName = "H13P03m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_BOULDER_CAVE] = {
        .bplFileName = "H13P04",
        .bpcFileName = "H13P04c",
        .bmaFileName = "H13P04m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_JUNGLE] = {
        .bplFileName = "H14P01",
        .bpcFileName = "H14P01c",
        .bmaFileName = "H14P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_DECREPIT_LAB] = {
        .bplFileName = "H15P01",
        .bpcFileName = "H15P01c",
        .bmaFileName = "H15P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_MT_DISCIPLINE] = {
        .bplFileName = "H16P01",
        .bpcFileName = "H16P01c",
        .bmaFileName = "H16P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_THUNDER_MEADOW] = {
        .bplFileName = "H17P01",
        .bpcFileName = "H17P01c",
        .bmaFileName = "H17P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_UNK_151] = {
        .bplFileName = "H17P01W",
        .bpcFileName = "H17P01Wc",
        .bmaFileName = "H17P01Wm",
        .bpaFileNames = {"H17P01W1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_POWER_PLANT] = {
        .bplFileName = "H18P01",
        .bpcFileName = "H18P01c",
        .bmaFileName = "H18P01m",
        .bpaFileNames = {"H18P011", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_CRATER] = {
        .bplFileName = "H19P01",
        .bpcFileName = "H19P01c",
        .bmaFileName = "H19P01m",
        .bpaFileNames = {"H19P011", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_UNK_154] = {
        .bplFileName = "H19P01W",
        .bpcFileName = "H19P01Wc",
        .bmaFileName = "H19P01Wm",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_FURNACE_DESERT] = {
        .bplFileName = "H20P01",
        .bpcFileName = "H20P01c",
        .bmaFileName = "H20P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_AGED_CHAMBER_AN] = {
        .bplFileName = "H21P01",
        .bpcFileName = "H21c",
        .bmaFileName = "H21P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_AGED_CHAMBER_O_EXCLAIM] = {
        .bplFileName = "H21P02",
        .bpcFileName = "H21c",
        .bmaFileName = "H21P02m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_ANCIENT_RELIC] = {
        .bplFileName = "H22P01",
        .bpcFileName = "H22P01c",
        .bmaFileName = "H22P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_DARKNESS_RIDGE] = {
        .bplFileName = "H23P01",
        .bpcFileName = "H23P01c",
        .bmaFileName = "H23P01m",
        .bpaFileNames = {"H23P011", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_FRIGID_CAVERN] = {
        .bplFileName = "H24P01",
        .bpcFileName = "H24P01c",
        .bmaFileName = "H24P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_ICE_FLOE_BEACH] = {
        .bplFileName = "H25P01",
        .bpcFileName = "H25P01c",
        .bmaFileName = "H25P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_VOLCANIC_PIT] = {
        .bplFileName = "H26P01",
        .bpcFileName = "H26P01c",
        .bmaFileName = "H26P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_STRATOS_LOOKOUT] = {
        .bplFileName = "H27P01",
        .bpcFileName = "H27P01c",
        .bmaFileName = "H27P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_RAVAGED_FIELD] = {
        .bplFileName = "H28P01",
        .bpcFileName = "H28P01c",
        .bmaFileName = "H28P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_MAGNETIC_QUARRY] = {
        .bplFileName = "H28P02",
        .bpcFileName = "H28P02c",
        .bmaFileName = "H28P02m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_LEGENDARY_ISLAND] = {
        .bplFileName = "H29P01",
        .bpcFileName = "H29P01c",
        .bmaFileName = "H29P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_SOUTHERN_ISLAND] = {
        .bplFileName = "H29P02",
        .bpcFileName = "H29P02c",
        .bmaFileName = "H29P02m",
        .bpaFileNames = {"H29P021", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_ENCLOSED_ISLAND] = {
        .bplFileName = "H29P03",
        .bpcFileName = "H29P03c",
        .bmaFileName = "H29P03m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_UNK_169] = {
        .bplFileName = "H29P03W",
        .bpcFileName = "H29P03Wc",
        .bmaFileName = "H29P03Wm",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FRIEND_AREA_FINAL_ISLAND] = {
        .bplFileName = "H29P04",
        .bpcFileName = "H29P04c",
        .bmaFileName = "H29P04m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_PERSONALITY_TEST_CYAN] = {
        .bplFileName = "A01P01",
        .bpcFileName = "A01P01c",
        .bmaFileName = "A01P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_PERSONALITY_TEST_PURPLE] = {
        .bplFileName = "A01P02",
        .bpcFileName = "A01P01c",
        .bmaFileName = "A01P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FUGITIVES_FISSURE] = {
        .bplFileName = "A02P01",
        .bpcFileName = "A02P01c",
        .bmaFileName = "A02P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FUGITIVES_FIRE] = {
        .bplFileName = "A02P02",
        .bpcFileName = "A02P02c",
        .bmaFileName = "A02P02m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FUGITIVES_LAPIS_CAVE] = {
        .bplFileName = "A02P03",
        .bpcFileName = "A02P03c",
        .bmaFileName = "A02P03m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FUGITIVES_VOLCANO] = {
        .bplFileName = "A02P04",
        .bpcFileName = "A02P04c",
        .bmaFileName = "A02P04m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FUGITIVES_SNOW_ROAD] = {
        .bplFileName = "A03P01",
        .bpcFileName = "A03P01c",
        .bmaFileName = "A03P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FUGITIVES_SNOW_FOREST] = {
        .bplFileName = "A03P02",
        .bpcFileName = "D10P01c",
        .bmaFileName = "D10P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FUGITIVES_BLIZZARD_ROAD] = {
        .bplFileName = "A03P03",
        .bpcFileName = "A03P03c",
        .bmaFileName = "A03P03m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SUMMIT_SUNSET] = {
        .bplFileName = "A04P01",
        .bpcFileName = "A04P01c",
        .bmaFileName = "A04P01m",
        .bpaFileNames = {"A04P011", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_TOWER] = {
        .bplFileName = "A04P02",
        .bpcFileName = "A04P02c",
        .bmaFileName = "A04P02m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_COMET] = {
        .bplFileName = "A04P03",
        .bpcFileName = "A04P03c",
        .bmaFileName = "A04P03m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_NIGHTMARE] = {
        .bplFileName = "A04P04",
        .bpcFileName = "A04P04c",
        .bmaFileName = "A04P04m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_NIGHT_SKY_1] = {
        .bplFileName = "A05P01",
        .bpcFileName = "A05P01c",
        .bmaFileName = "A05P01m",
        .bpaFileNames = {"A05P011", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_NIGHT_SKY_2] = {
        .bplFileName = "A05P02",
        .bpcFileName = "A05P02c",
        .bmaFileName = "A05P02m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_THE_END] = {
        .bplFileName = "A05P03",
        .bpcFileName = "A05P03c",
        .bmaFileName = "A05P03m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TINY_WOODS_ENTRY] = {
        .bplFileName = "D01P01",
        .bpcFileName = "D01P01c",
        .bmaFileName = "D01P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TINY_WOODS_END] = {
        .bplFileName = "D01P02",
        .bpcFileName = "D01P02c",
        .bmaFileName = "D01P02m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_THUNDERWAVE_CAVE_ENTRY] = {
        .bplFileName = "D02P01",
        .bpcFileName = "D02P01c",
        .bmaFileName = "D02P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_THUNDERWAVE_CAVE_END] = {
        .bplFileName = "D02P02",
        .bpcFileName = "D02P02c",
        .bmaFileName = "D02P02m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_MT_STEEL_ENTRY] = {
        .bplFileName = "D03P01",
        .bpcFileName = "D03P01c",
        .bmaFileName = "D03P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_MT_STEEL_END] = {
        .bplFileName = "D03P02",
        .bpcFileName = "D03P02c",
        .bmaFileName = "D03P02m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SINISTER_WOODS_ENTRY] = {
        .bplFileName = "D04P01",
        .bpcFileName = "D04P01c",
        .bmaFileName = "D04P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SINISTER_WOODS_END] = {
        .bplFileName = "D04P02",
        .bpcFileName = "D04P02c",
        .bmaFileName = "D04P02m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SILENT_CHASM_ENTRY] = {
        .bplFileName = "D05P01",
        .bpcFileName = "D05P01c",
        .bmaFileName = "D05P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SILENT_CHASM_END] = {
        .bplFileName = "D05P02",
        .bpcFileName = "D05P02c",
        .bmaFileName = "D05P02m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_MT_THUNDER_ENTRY] = {
        .bplFileName = "D06P01",
        .bpcFileName = "D06P01c",
        .bmaFileName = "D06P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_MT_THUNDER_MID] = {
        .bplFileName = "D06P02",
        .bpcFileName = "D06P02c",
        .bmaFileName = "D06P02m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_MT_THUNDER_END] = {
        .bplFileName = "D06P03",
        .bpcFileName = "D06P03c",
        .bmaFileName = "D06P03m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_GREAT_CANYON_ENTRY] = {
        .bplFileName = "D07P01",
        .bpcFileName = "D07P01c",
        .bmaFileName = "D07P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_HILL_OF_THE_ANCIENTS] = {
        .bplFileName = "D07P02",
        .bpcFileName = "A04P01c",
        .bmaFileName = "A04P01m",
        .bpaFileNames = {"A04P011", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_LAPIS_CAVE_ENTRY] = {
        .bplFileName = "D08P01",
        .bpcFileName = "D08P01c",
        .bmaFileName = "D08P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_LAPIS_CAVE_END] = {
        .bplFileName = "D08P02",
        .bpcFileName = "D08P02c",
        .bmaFileName = "D08P02m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_MT_BLAZE_ENTRY] = {
        .bplFileName = "D09P01",
        .bpcFileName = "D09P01c",
        .bmaFileName = "D09P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_MT_BLAZE_MID] = {
        .bplFileName = "D09P02",
        .bpcFileName = "D09P02c",
        .bmaFileName = "D09P02m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_MT_BLAZE_END] = {
        .bplFileName = "D09P03",
        .bpcFileName = "D09P03c",
        .bmaFileName = "D09P03m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FROSTY_FOREST_ENTRY] = {
        .bplFileName = "D10P01",
        .bpcFileName = "D10P01c",
        .bmaFileName = "D10P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FROSTY_FOREST_MID] = {
        .bplFileName = "D10P02",
        .bpcFileName = "D10P02c",
        .bmaFileName = "D10P02m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_FROSTY_FOREST_END] = {
        .bplFileName = "D10P03",
        .bpcFileName = "D10P03c",
        .bmaFileName = "D10P03m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_MT_FREEZE_ENTRY] = {
        .bplFileName = "D11P01",
        .bpcFileName = "D11P01c",
        .bmaFileName = "D11P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_MT_FREEZE_MID] = {
        .bplFileName = "D11P02",
        .bpcFileName = "D11P02c",
        .bmaFileName = "D11P02m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_MT_FREEZE_END] = {
        .bplFileName = "D11P03",
        .bpcFileName = "D11P03c",
        .bmaFileName = "D11P03m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_MAGMA_CAVERN_ENTRY] = {
        .bplFileName = "D12P01",
        .bpcFileName = "D12P01c",
        .bmaFileName = "D12P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_MAGMA_CAVERN_MID] = {
        .bplFileName = "D12P02",
        .bpcFileName = "D12P02c",
        .bmaFileName = "D12P02m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_MAGMA_CAVERN_END] = {
        .bplFileName = "D12P04",
        .bpcFileName = "D12P04c",
        .bmaFileName = "D12P04m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_TOWER_ENTRY] = {
        .bplFileName = "D13P01",
        .bpcFileName = "D13P01c",
        .bmaFileName = "D13P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_TOWER_MID] = {
        .bplFileName = "D13P02",
        .bpcFileName = "D13P02c",
        .bmaFileName = "D13P02m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_TOWER_END] = {
        .bplFileName = "D13P03",
        .bpcFileName = "D13P03c",
        .bmaFileName = "D13P03m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_D14] = {
        .bplFileName = "D14P01",
        .bpcFileName = "D14P01c",
        .bmaFileName = "D14P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_D15] = {
        .bplFileName = "D15P01",
        .bpcFileName = "D15P01c",
        .bmaFileName = "D15P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_D16] = {
        .bplFileName = "D16P01",
        .bpcFileName = "D16P01c",
        .bmaFileName = "D16P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_D17] = {
        .bplFileName = "D17P01",
        .bpcFileName = "D17P01c",
        .bmaFileName = "D17P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_D18] = {
        .bplFileName = "D18P01",
        .bpcFileName = "D18P01c",
        .bmaFileName = "D18P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_D19] = {
        .bplFileName = "D19P01",
        .bpcFileName = "D19P01c",
        .bmaFileName = "D19P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_D20] = {
        .bplFileName = "D20P01",
        .bpcFileName = "D20P01c",
        .bmaFileName = "D20P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_D21] = {
        .bplFileName = "D21P01",
        .bpcFileName = "D21P01c",
        .bmaFileName = "D21P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_D22] = {
        .bplFileName = "D22P01",
        .bpcFileName = "D22P01c",
        .bmaFileName = "D22P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_D23] = {
        .bplFileName = "D23P01",
        .bpcFileName = "D23P01c",
        .bmaFileName = "D23P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_D24_1] = {
        .bplFileName = "D24P01",
        .bpcFileName = "D24P01c",
        .bmaFileName = "D24P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_D24_2] = {
        .bplFileName = "D24P02",
        .bpcFileName = "D24P02c",
        .bmaFileName = "D24P02m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_D25] = {
        .bplFileName = "D25P01",
        .bpcFileName = "D25P01c",
        .bmaFileName = "D25P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_PERSONALITY_TEST_MULTICOLOR] = {
        .bplFileName = "S01",
        .bpcFileName = "A01P01c",
        .bmaFileName = "A01P01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TITLE_SCREEN] = {
        .bplFileName = "S02",
        .bpcFileName = "S02c",
        .bmaFileName = "S02m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_INTRO] = {
        .bplFileName = "S03",
        .bpcFileName = "S03c",
        .bmaFileName = "S03m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_LOGO_POKEMON_COMPANY] = {
        .bplFileName = "S04",
        .bpcFileName = "S04c",
        .bmaFileName = "S04m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_LOGO_WARNING] = {
        .bplFileName = "S05",
        .bpcFileName = "S05c",
        .bmaFileName = "S05m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_TEAM_BASE_WALL_MAP] = {
        .bplFileName = "S06",
        .bpcFileName = "S06c",
        .bmaFileName = "S06m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_W01] = {
        .bplFileName = "W01",
        .bpcFileName = "W01c",
        .bmaFileName = "W01m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_W03_PO1] = {
        .bplFileName = "W03P01",
        .bpcFileName = "W03P01c",
        .bmaFileName = "W03P01m",
        .bpaFileNames = {"W03P011", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_W03_PO2] = {
        .bplFileName = "W03P02",
        .bpcFileName = "W03P02c",
        .bmaFileName = "W03P02m",
        .bpaFileNames = {"W03P021", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_W03_PO3] = {
        .bplFileName = "W03P03",
        .bpcFileName = "W03P03c",
        .bmaFileName = "W03P03m",
        .bpaFileNames = {"W03P031", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_W04] = {
        .bplFileName = "W04",
        .bpcFileName = "W04c",
        .bmaFileName = "W04m",
        .bpaFileNames = {"W041", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_W05] = {
        .bplFileName = "W05",
        .bpcFileName = "W05c",
        .bmaFileName = "W05m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_W06] = {
        .bplFileName = "W06",
        .bpcFileName = "W06c",
        .bmaFileName = "W06m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SPINDA_CAFE] = {
        .bplFileName = "T01P08",
        .bpcFileName = "T01P08c",
        .bmaFileName = "T01P08m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
#ifdef SKY_STORY
    [MAP_FILE_ID_SKY_STORM_SEA] = {
        .bplFileName = "EV0101A",
        .bpcFileName = "EV0101Ac",
        .bmaFileName = "EV0101Am",
        .bpaFileNames = {"EV0101A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_GUILD_DUSK] = {
        /* g01p01b2: g01p01b's BPC, BPL and BPA, its own BMA (gate closed) */
        .bplFileName = "EG0101B",
        .bpcFileName = "EG0101Bc",
        .bmaFileName = "EG0101B2m",
        .bpaFileNames = {"EG0101B1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_BEACH_DUSK] = {
        .bplFileName = "ED0111B",
        .bpcFileName = "ED0111Bc",
        .bmaFileName = "ED0111Bm",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_KRABBY_BUBBLES] = {
        .bplFileName = "EV0104B",
        .bpcFileName = "EV0104Bc",
        .bmaFileName = "EV0104Bm",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_KRABBY_SUNSET] = {
        .bplFileName = "EV0105B",
        .bpcFileName = "EV0105Bc",
        .bmaFileName = "EV0105Bm",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_BEACH_CAVE_PIT] = {
        .bplFileName = "ED0141A",
        .bpcFileName = "ED0141Ac",
        .bmaFileName = "ED0141Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_BEACH_DAY] = {
        .bplFileName = "ED0111A",
        .bpcFileName = "ED0111Ac",
        .bmaFileName = "ED0111Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_STORM_WAVES] = {
        /* v01p07b's waves animation is v01p01a's (same BPA) */
        .bplFileName = "EV0107B",
        .bpcFileName = "EV0107Bc",
        .bmaFileName = "EV0107Bm",
        .bpaFileNames = {"EV0101A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_GUILD_ENTRANCE] = {
        /* g01p01b: gate open */
        .bplFileName = "EG0101B",
        .bpcFileName = "EG0101Bc",
        .bmaFileName = "EG0101Bm",
        .bpaFileNames = {"EG0101B1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_GUILD_1F] = {
        /* g01p02a */
        .bplFileName = "EG0102A",
        .bpcFileName = "EG0102Ac",
        .bmaFileName = "EG0102Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_GUILD_B1F] = {
        /* g01p03a: the bulletin boards */
        .bplFileName = "EG0103A",
        .bpcFileName = "EG0103Ac",
        .bmaFileName = "EG0103Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_GUILD_B2F] = {
        /* g01p04a */
        .bplFileName = "EG0104A",
        .bpcFileName = "EG0104Ac",
        .bmaFileName = "EG0104Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_GUILD_B2F_DOOR] = {
        /* g01p04a2: g01p04a's BPC and BPL, its own BMA (as EoS) */
        .bplFileName = "EG0104A",
        .bpcFileName = "EG0104Ac",
        .bmaFileName = "EG0104A2m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_GUILD_B2F_NIGHT] = {
        /* g01p04c */
        .bplFileName = "EG0104C",
        .bpcFileName = "EG0104Cc",
        .bmaFileName = "EG0104Cm",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_GUILD_WIGGLYTUFF] = {
        /* g01p05a: Wigglytuff's room */
        .bplFileName = "EG0105A",
        .bpcFileName = "EG0105Ac",
        .bmaFileName = "EG0105Am",
        .bpaFileNames = {"EG0105A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_GUILD_WIGGLYTUFF_NIGHT] = {
        /* g01p05c */
        .bplFileName = "EG0105C",
        .bpcFileName = "EG0105Cc",
        .bmaFileName = "EG0105Cm",
        .bpaFileNames = {"EG0105C1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_GUILD_MESS_HALL] = {
        /* g01p06b */
        .bplFileName = "EG0106B",
        .bpcFileName = "EG0106Bc",
        .bmaFileName = "EG0106Bm",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_GUILD_CREW_ROOM] = {
        /* g01p07a */
        .bplFileName = "EG0107A",
        .bpcFileName = "EG0107Ac",
        .bmaFileName = "EG0107Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_GUILD_CREW_ROOM_NIGHT] = {
        /* g01p07c: g01p07a's BPC and BMA, its own BPL (as EoS) */
        .bplFileName = "EG0107C",
        .bpcFileName = "EG0107Ac",
        .bmaFileName = "EG0107Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_GUILD_CREW_ROOM_STORM] = {
        /* g01p07c with EoS's palette animation (the lightning, chapter 3's
         * storm: SKY_BACK_EFFECT 3 plays it, 1 stops it) */
        .bplFileName = "EG0107CS",
        .bpcFileName = "EG0107Ac",
        .bmaFileName = "EG0107Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_DRENCHED_BLUFF_ENTRANCE] = {
        /* d02p11a */
        .bplFileName = "ED0211A",
        .bpcFileName = "ED0211Ac",
        .bmaFileName = "ED0211Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_DRENCHED_BLUFF_END] = {
        /* d02p31a */
        .bplFileName = "ED0231A",
        .bpcFileName = "ED0231Ac",
        .bmaFileName = "ED0231Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    /* chapter 3 (documentation/Features/SkyChapter3.md) */
    [MAP_FILE_ID_SKY_TREASURE_TOWN_SQUARE] = {
        /* t01p01a: the main square (east): Duskull Bank, Electivire,
         * Chansey, the Dojo; streamed, its river BPA too */
        .bplFileName = "ET0101A",
        .bpcFileName = "ET0101Ac",
        .bmaFileName = "ET0101Am",
        .bpaFileNames = {"ET0101A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_TREASURE_TOWN_WEST] = {
        /* t01p02a: the west: Kecleon Market, Kangaskhan Storage, Xatu */
        .bplFileName = "ET0102A",
        .bpcFileName = "ET0102Ac",
        .bmaFileName = "ET0102Am",
        .bpaFileNames = {"ET0102A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_CROSSROADS] = {
        /* p01p01a: the crossroads */
        .bplFileName = "EP0101A",
        .bpcFileName = "EP0101Ac",
        .bmaFileName = "EP0101Am",
        .bpaFileNames = {"EP0101A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_BEACH_PATH] = {
        /* p01p02a: the path from the crossroads to the beach */
        .bplFileName = "EP0102A",
        .bpcFileName = "EP0102Ac",
        .bmaFileName = "EP0102Am",
        .bpaFileNames = {"EP0102A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_GUILD_ENTRANCE_DAY] = {
        /* g01p01a: Wigglytuff's Guild by day */
        .bplFileName = "EG0101A",
        .bpcFileName = "EG0101Ac",
        .bmaFileName = "EG0101Am",
        .bpaFileNames = {"EG0101A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_MT_BRISTLE_ENTRANCE] = {
        /* d03p11a: Mt. Bristle's entrance */
        .bplFileName = "ED0311A",
        .bpcFileName = "ED0311Ac",
        .bmaFileName = "ED0311Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_MT_BRISTLE_PEAK] = {
        /* d03p41a: Mt. Bristle's peak (one layer) */
        .bplFileName = "ED0341A",
        .bpcFileName = "ED0341Ac",
        .bmaFileName = "ED0341Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_BIDOOF_HOME] = {
        /* p15p01a: Bidoof's family's lodge (its top-left 19x12 chunks; EoS's BMA is 60x40) */
        .bplFileName = "EP1501A",
        .bpcFileName = "EP1501Ac",
        .bmaFileName = "EP1501Am",
        .bpaFileNames = {"EP1501A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_DUGTRIO_TUNNEL] = {
        /* v03p03a: behind the boards: Dugtrio's tunnel (m03a0505) */
        .bplFileName = "EV0303A",
        .bpcFileName = "EV0303Ac",
        .bmaFileName = "EV0303Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_STORM_CLOUDS] = {
        /* v03p05c: storm clouds (one layer, streamed) */
        .bplFileName = "EV0305C",
        .bpcFileName = "EV0305Cc",
        .bmaFileName = "EV0305Cm",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_TIME_GEAR_FOREST] = {
        /* v03p06a: a Time Gear in a forest (streamed) */
        .bplFileName = "EV0306A",
        .bpcFileName = "EV0306Ac",
        .bmaFileName = "EV0306Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_TIME_GEAR_LAKE] = {
        /* v03p07a: a Time Gear at an underground lake */
        .bplFileName = "EV0307A",
        .bpcFileName = "EV0307Ac",
        .bmaFileName = "EV0307Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_TIME_GEAR_VOLCANO] = {
        /* v03p08a: a Time Gear in a volcano */
        .bplFileName = "EV0308A",
        .bpcFileName = "EV0308Ac",
        .bmaFileName = "EV0308Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_TIME_FLOW] = {
        /* v03p09a: time flowing (palette animation; streamed) */
        .bplFileName = "EV0309A",
        .bpcFileName = "EV0309Ac",
        .bmaFileName = "EV0309Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_GROVYLE_RUN] = {
        /* v03p11a: the dream: Grovyle running through the rain (streamed) */
        .bplFileName = "EV0311A",
        .bpcFileName = "EV0311Ac",
        .bmaFileName = "EV0311Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_GROVYLE_CLOSEUP] = {
        /* v03p12a: the dream: Grovyle close up, his silhouette (streamed) */
        .bplFileName = "EV0312A",
        .bpcFileName = "EV0312Ac",
        .bmaFileName = "EV0312Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_SENTRY_POST] = {
        /* v02p03a */
        .bplFileName = "EV0203A",
        .bpcFileName = "EV0203Ac",
        .bmaFileName = "EV0203Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_KIT_OPEN] = {
        /* v02p08a */
        .bplFileName = "EV0208A",
        .bpcFileName = "EV0208Ac",
        .bmaFileName = "EV0208Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_SHARPEDO_BLUFF] = {
        /* h01p99a (streamed: the sea's BPA tiles stream; the BPL keeps its
         * palette animation) */
        .bplFileName = "EH0199A",
        .bpcFileName = "EH0199Ac",
        .bmaFileName = "EH0199Am",
        .bpaFileNames = {"EH0199A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_GUILD_CREW_HALL] = {
        /* g01p08a: the crew quarters' corridor */
        .bplFileName = "EG0108A",
        .bpcFileName = "EG0108Ac",
        .bmaFileName = "EG0108Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_GUILD_SUNFLORA_ROOM] = {
        /* g01p09a: Sunflora's room */
        .bplFileName = "EG0109A",
        .bpcFileName = "EG0109Ac",
        .bmaFileName = "EG0109Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_GUILD_BIDOOF_ROOM] = {
        /* g01p10a: Bidoof's room */
        .bplFileName = "EG0110A",
        .bpcFileName = "EG0110Ac",
        .bmaFileName = "EG0110Am",
        .bpaFileNames = {"EG0110A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_GUILD_CROSS_SECTION] = {
        /* v04p01a: the guild and the sentry tunnel, cut away (m04a0105) */
        .bplFileName = "EV0401A",
        .bpcFileName = "EV0401Ac",
        .bmaFileName = "EV0401Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    /* chapter 5 (documentation/Features/SkyChapter5.md) */
    [MAP_FILE_ID_SKY_WATERFALL] = {
        /* d04p11a: the waterfall, outside */
        .bplFileName = "ED0411A",
        .bpcFileName = "ED0411Ac",
        .bmaFileName = "ED0411Am",
        .bpaFileNames = {"ED0411A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_WATERFALL_CAVE] = {
        /* d04p12a: the cave behind the waterfall */
        .bplFileName = "ED0412A",
        .bpcFileName = "ED0412Ac",
        .bmaFileName = "ED0412Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_WATERFALL_CAVE_DEPTHS] = {
        /* d04p31a: the cave's depths, its pool */
        .bplFileName = "ED0431A",
        .bpcFileName = "ED0431Ac",
        .bmaFileName = "ED0431Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_HOT_SPRING] = {
        /* p02p01a: the Hot Spring */
        .bplFileName = "EP0201A",
        .bpcFileName = "EP0201Ac",
        .bmaFileName = "EP0201Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_WATERFALL_VISION] = {
        /* v05p01a: the vision at the waterfall (grey) */
        .bplFileName = "EV0501A",
        .bpcFileName = "EV0501Ac",
        .bmaFileName = "EV0501Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_WATERFALL_VISION_2] = {
        /* v05p02a: the vision's leaves (grey) */
        .bplFileName = "EV0502A",
        .bpcFileName = "EV0502Ac",
        .bmaFileName = "EV0502Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_HOT_SPRING_SKY] = {
        /* v05p03a: the sky over the Hot Spring */
        .bplFileName = "EV0503A",
        .bpcFileName = "EV0503Ac",
        .bmaFileName = "EV0503Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_WORLD_MAP] = {
        /* s01p01a: the world map (Chatot's map) */
        .bplFileName = "ES0101A",
        .bpcFileName = "ES0101Ac",
        .bmaFileName = "ES0101Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_THAT_SHAPE] = {
        /* s02p01a: "That shape...": the red backdrop */
        .bplFileName = "ES0201A",
        .bpcFileName = "ES0201Ac",
        .bmaFileName = "ES0201Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_MAROWAK_DOJO] = {
        /* t01p03a: Marowak Dojo, the hall */
        .bplFileName = "ET0103A",
        .bpcFileName = "ET0103Ac",
        .bmaFileName = "ET0103Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_APPLE_WOODS] = {
        /* d05p11a: Apple Woods, the entrance */
        .bplFileName = "ED0511A",
        .bpcFileName = "ED0511Ac",
        .bmaFileName = "ED0511Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_APPLE_WOODS_DEPTHS] = {
        /* d05p31a: Apple Woods, the Perfect Apple tree */
        .bplFileName = "ED0531A",
        .bpcFileName = "ED0531Ac",
        .bmaFileName = "ED0531Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_SPINDA_CAFE] = {
        /* p01p04a: Spinda's Café */
        .bplFileName = "EP0104A",
        .bpcFileName = "EP0104Ac",
        .bmaFileName = "EP0104Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_CRAGGY_COAST] = {
        /* d06p11a: Craggy Coast, the expedition's way in */
        .bplFileName = "ED0611A",
        .bpcFileName = "ED0611Ac",
        .bmaFileName = "ED0611Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_MT_HORN] = {
        /* d07p11a: Mt. Horn, the expedition's way in */
        .bplFileName = "ED0711A",
        .bpcFileName = "ED0711Ac",
        .bmaFileName = "ED0711Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_BASE_CAMP] = {
        /* d08p11a: the expedition's base camp */
        .bplFileName = "ED0811A",
        .bpcFileName = "ED0811Ac",
        .bmaFileName = "ED0811Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_FOGGY_FOREST_END] = {
        /* p03p01a: beyond Foggy Forest (P03P01A, P03P02A) */
        .bplFileName = "EP0301A",
        .bpcFileName = "EP0301Ac",
        .bmaFileName = "EP0301Am",
        .bpaFileNames = {"EP0301A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_FOGBOUND_LAKE_VIEW] = {
        /* v09p04a: Fogbound Lake from afar */
        .bplFileName = "EV0904A",
        .bpcFileName = "EV0904Ac",
        .bmaFileName = "EV0904Am",
        .bpaFileNames = {"EV0904A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_STEAM_CAVE] = {
        /* d09p11a: Steam Cave, the way in */
        .bplFileName = "ED0911A",
        .bpcFileName = "ED0911Ac",
        .bmaFileName = "ED0911Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_UPPER_STEAM_CAVE] = {
        /* d10p21a: Upper Steam Cave, the rest stop */
        .bplFileName = "ED1021A",
        .bpcFileName = "ED1021Ac",
        .bmaFileName = "ED1021Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_STEAM_CAVE_PEAK] = {
        /* d10p41a: Steam Cave's peak (Groudon) */
        .bplFileName = "ED1041A",
        .bpcFileName = "ED1041Ac",
        .bmaFileName = "ED1041Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_FOGBOUND_LAKE] = {
        /* p04p01c: Fogbound Lake */
        .bplFileName = "EP0401C",
        .bpcFileName = "EP0401Cc",
        .bmaFileName = "EP0401Cm",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_FOGBOUND_LAKE_GEYSERS] = {
        /* v10p01c: Fogbound Lake, the geysers */
        .bplFileName = "EV1001C",
        .bpcFileName = "EV1001Cc",
        .bmaFileName = "EV1001Cm",
        .bpaFileNames = {"EV1001C1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_FOGBOUND_LAKE_TIME_GEAR] = {
        /* v10p03c: Fogbound Lake, the Time Gear */
        .bplFileName = "EV1003C",
        .bpcFileName = "EV1003Cc",
        .bmaFileName = "EV1003Cm",
        .bpaFileNames = {"EV1003C1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_GUILD_ENTRANCE_NIGHT] = {
        /* g01p01c: Wigglytuff's Guild, the gate at night */
        .bplFileName = "EG0101C",
        .bpcFileName = "EG0101Cc",
        .bmaFileName = "EG0101Cm",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_AMP_PLAINS] = {
        /* d11p11a: Amp Plains, the way in */
        .bplFileName = "ED1111A",
        .bpcFileName = "ED1111Ac",
        .bmaFileName = "ED1111Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_FAR_AMP_PLAINS] = {
        /* d12p21a: Far Amp Plains, the rest stop (EoS's BMA is D10P21A's; the
         * tileset is dungeon 17's) */
        .bplFileName = "ED1221A",
        .bpcFileName = "ED1221Ac",
        .bmaFileName = "ED1221Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_AMP_CLEARING] = {
        /* d12p41a: Amp Clearing (Manectric) */
        .bplFileName = "ED1241A",
        .bpcFileName = "ED1241Ac",
        .bmaFileName = "ED1241Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_NORTHERN_DESERT] = {
        /* d13p11a: Northern Desert, the way in */
        .bplFileName = "ED1311A",
        .bpcFileName = "ED1311Ac",
        .bmaFileName = "ED1311Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_QUICKSAND_CAVE_WAY_IN] = {
        /* d14p11a: Northern Desert's end, Quicksand Cave's way in */
        .bplFileName = "ED1411A",
        .bpcFileName = "ED1411Ac",
        .bmaFileName = "ED1411Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_WORLD_MAP_2] = {
        /* s01p01a: the world map, EoS's level 2 (Fogbound Lake's clouds gone) */
        .bplFileName = "EW0002A",
        .bpcFileName = "EW0002Ac",
        .bmaFileName = "EW0002Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_WORLD_MAP_3] = {
        /* s01p01a: the world map, EoS's level 3 (Northern Desert's clouds gone) */
        .bplFileName = "EW0003A",
        .bpcFileName = "EW0003Ac",
        .bmaFileName = "EW0003Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_QUICKSAND_CAVE] = {
        /* d14p12a: Quicksand Cave, the way in */
        .bplFileName = "ED1412A",
        .bpcFileName = "ED1412Ac",
        .bmaFileName = "ED1412Am",
        .bpaFileNames = {"ED1412A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_UNDERGROUND_LAKE] = {
        /* d15p41a: Underground Lake (Mesprit) */
        .bplFileName = "ED1541A",
        .bpcFileName = "ED1541Ac",
        .bmaFileName = "ED1541Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_UNDERGROUND_LAKE_VIEW] = {
        /* v14p03a: Underground Lake, a view (m14a0802) */
        .bplFileName = "EV1403A",
        .bpcFileName = "EV1403Ac",
        .bmaFileName = "EV1403Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_UNDERGROUND_LAKE_VIEW_2] = {
        /* v14p04a: Underground Lake, a view (m14a0803) */
        .bplFileName = "EV1404A",
        .bpcFileName = "EV1404Ac",
        .bmaFileName = "EV1404Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_WORLD_MAP_4] = {
        /* s01p01a: the world map, EoS's level 4 (Quicksand Cave's clouds gone) */
        .bplFileName = "EW0004A",
        .bpcFileName = "EW0004Ac",
        .bmaFileName = "EW0004Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_CRYSTAL_CAVE] = {
        /* d16p11a: Crystal Cave's way in (m15a0101) */
        .bplFileName = "ED1611A",
        .bpcFileName = "ED1611Ac",
        .bmaFileName = "ED1611Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_CRYSTAL_CAVE_DEPTHS] = {
        /* d16p31a: the crystals' room (m15a0401) */
        .bplFileName = "ED1631A",
        .bpcFileName = "ED1631Ac",
        .bmaFileName = "ED1631Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_CRYSTAL_CROSSING] = {
        /* d17p11a: Crystal Crossing's way in (m15b0603) */
        .bplFileName = "ED1711A",
        .bpcFileName = "ED1711Ac",
        .bmaFileName = "ED1711Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_CRYSTAL_LAKE_PATH] = {
        /* d17p31a: the way to Crystal Lake (m15b0901) */
        .bplFileName = "ED1731A",
        .bpcFileName = "ED1731Ac",
        .bmaFileName = "ED1731Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_CRYSTAL_LAKE_PATH_2] = {
        /* d17p32a: the way to Crystal Lake (m15b0903) */
        .bplFileName = "ED1732A",
        .bpcFileName = "ED1732Ac",
        .bmaFileName = "ED1732Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_CRYSTAL_LAKE_PATH_3] = {
        /* d17p33a: the way to Crystal Lake (m15b0907) */
        .bplFileName = "ED1733A",
        .bpcFileName = "ED1733Ac",
        .bmaFileName = "ED1733Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_CRYSTAL_LAKE_PATH_4] = {
        /* d17p34a: the way to Crystal Lake (m15b0904) */
        .bplFileName = "ED1734A",
        .bpcFileName = "ED1734Ac",
        .bmaFileName = "ED1734Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_CRYSTAL_LAKE] = {
        /* d17p45a: Crystal Lake (m15b0909) */
        .bplFileName = "ED1745A",
        .bpcFileName = "ED1745Ac",
        .bmaFileName = "ED1745Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_CRYSTAL_CAVE_VIEW] = {
        /* v15p01a: Crystal Cave, a view (m15a0602) */
        .bplFileName = "EV1501A",
        .bpcFileName = "EV1501Ac",
        .bmaFileName = "EV1501Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_CRYSTAL_LAKE_VIEW] = {
        /* v15p02a: Crystal Lake, a view (m15b0902) */
        .bplFileName = "EV1502A",
        .bpcFileName = "EV1502Ac",
        .bmaFileName = "EV1502Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_WORLD_MAP_5] = {
        /* s01p01a: the world map, EoS's level 5 (Crystal Crossing's clouds gone) */
        .bplFileName = "EW0005A",
        .bpcFileName = "EW0005Ac",
        .bmaFileName = "EW0005Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_CROSSROADS_OPEN] = {
        /* p01p03a: the crossroads with Spinda's Café open (its stairs and sign) */
        .bplFileName = "EP0103A",
        .bpcFileName = "EP0103Ac",
        .bmaFileName = "EP0103Am",
        .bpaFileNames = {"EP0103A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_CAPTURE_VIEW] = {
        /* v16p02a: the capture's sky (m16a0702) */
        .bplFileName = "EX1602A",
        .bpcFileName = "EX1602Ac",
        .bmaFileName = "EX1602Am",
        .bpaFileNames = {"EX1602A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_FUTURE_VIEW] = {
        /* v17p03a: the dark future (m16a0103) */
        .bplFileName = "EX1703A",
        .bpcFileName = "EX1703Ac",
        .bmaFileName = "EX1703Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_FUTURE_CLIFFS] = {
        /* v17p02a: the paralyzed future, a pan (m17a0102) */
        .bplFileName = "EV1702A",
        .bpcFileName = "EV1702Ac",
        .bmaFileName = "EV1702Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_FUTURE_THRONE] = {
        /* p05p01a: Primal Dialga's hall (m17a0103) */
        .bplFileName = "EP0501A",
        .bpcFileName = "EP0501Ac",
        .bmaFileName = "EP0501Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_FUTURE_JAIL] = {
        /* p05p02a: the jail (m17a0104) */
        .bplFileName = "EP0502A",
        .bpcFileName = "EP0502Ac",
        .bmaFileName = "EP0502Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_STOCKADE] = {
        /* p05p03a: the stockade in the dark, then lit (m17a0302) */
        .bplFileName = "EP0503A",
        .bpcFileName = "EP0503Ac",
        .bmaFileName = "EP0503Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_STOCKADE_EXIT] = {
        /* p05p04a: outside the stockade (m17a0401) */
        .bplFileName = "EP0504A",
        .bpcFileName = "EP0504Ac",
        .bmaFileName = "EP0504Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_CHASM_CAVE_WAY_IN] = {
        /* d18p11a: Chasm Cave's way in (m17a0501) */
        .bplFileName = "ED1811A",
        .bpcFileName = "ED1811Ac",
        .bmaFileName = "ED1811Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_FUTURE_JAIL_OPEN] = {
        /* p05p02a2: the jail, its doors open (m17a0201): p05p02a's BPC and BPL, its own BMA */
        .bplFileName = "EP0502A",
        .bpcFileName = "EP0502Ac",
        .bmaFileName = "EP0502A2m",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_DARK_HILL_WAY_IN] = {
        /* d19p11a: the way up to Dark Hill */
        .bplFileName = "ED1911A",
        .bpcFileName = "ED1911Ac",
        .bmaFileName = "ED1911Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_SEALED_RUIN_WAY_IN] = {
        /* d20p11a: the Sealed Ruin's way in */
        .bplFileName = "ED2011A",
        .bpcFileName = "ED2011Ac",
        .bmaFileName = "ED2011Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_SEALED_RUIN_HALL] = {
        /* d21p21a: the Sealed Ruin's hall */
        .bplFileName = "ED2121A",
        .bpcFileName = "ED2121Ac",
        .bmaFileName = "ED2121Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_SEALED_RUIN_PIT] = {
        /* d21p41a: the Sealed Ruin's pit */
        .bplFileName = "ED2141A",
        .bpcFileName = "ED2141Ac",
        .bmaFileName = "ED2141Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_FUTURE_CAPTIVES] = {
        /* p06p01a: the captured future */
        .bplFileName = "EP0601A",
        .bpcFileName = "EP0601Ac",
        .bmaFileName = "EP0601Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_FUTURE_HIDEOUT] = {
        /* p07p01a: among the rocks, out of the Sableye's sight (m18b1401) */
        .bplFileName = "EP0701A",
        .bpcFileName = "EP0701Ac",
        .bmaFileName = "EP0701Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_DUSK_FOREST_WAY_IN] = {
        /* d22p11a: Dusk Forest's way in (m19a0201) */
        .bplFileName = "ED2211A",
        .bpcFileName = "ED2211Ac",
        .bmaFileName = "ED2211Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_DUSK_FOREST_CLEARING] = {
        /* p08p01a: past Dusk Forest: Celebi (m19a0601) */
        .bplFileName = "EP0801A",
        .bpcFileName = "EP0801Ac",
        .bmaFileName = "EP0801Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_DEEP_DUSK_FOREST_WAY_IN] = {
        /* d23p11a: Deep Dusk Forest's way in (m19b0701) */
        .bplFileName = "ED2311A",
        .bpcFileName = "ED2311Ac",
        .bmaFileName = "ED2311Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_PASSAGE_OF_TIME] = {
        /* p09p01a: the Passage of Time (m19b1001) */
        .bplFileName = "EP0901A",
        .bpcFileName = "EP0901Ac",
        .bmaFileName = "EP0901Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_DIALGA_EYES] = {
        /* v19p01a: two red eyes in the dark (m19b1001: EoS's top screen) */
        .bplFileName = "EV1901A",
        .bpcFileName = "EV1901Ac",
        .bmaFileName = "EV1901Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_DIALGA_CLIFF] = {
        /* v19p02a: Primal Dialga's cliff (m19b1001: EoS's top screen) */
        .bplFileName = "EV1902A",
        .bpcFileName = "EV1902Ac",
        .bmaFileName = "EV1902Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_DIALGA_BLAST] = {
        /* v19p03a: Primal Dialga's cliff and its blast (m19b1007: EoS's top screen) */
        .bplFileName = "EV1903A",
        .bpcFileName = "EV1903Ac",
        .bmaFileName = "EV1903Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_DIALGA_FAN] = {
        /* v19p04a: Primal Dialga's fan opens (m19b1007: EoS's top screen) */
        .bplFileName = "EV1904A",
        .bpcFileName = "EV1904Ac",
        .bmaFileName = "EV1904Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_DIALGA_CHARGE] = {
        /* v19p05a: Primal Dialga's charge (m19b1007: EoS's top screen) */
        .bplFileName = "EV1905A",
        .bpcFileName = "EV1905Ac",
        .bmaFileName = "EV1905Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_TIME_BREAKS] = {
        /* v19p06a: the screen cracks (m19b1008) */
        .bplFileName = "EV1906A",
        .bpcFileName = "EV1906Ac",
        .bmaFileName = "EV1906Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_BRINE_CAVE_WAY_IN] = {
        /* d24p11a: chapter 16's D24P11A */
        .bplFileName = "ED2411A",
        .bpcFileName = "ED2411Ac",
        .bmaFileName = "ED2411Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_BRINE_CAVE_DEPTHS] = {
        /* d24p31b: chapter 16's D24P31B */
        .bplFileName = "ED2431B",
        .bpcFileName = "ED2431Bc",
        .bmaFileName = "ED2431Bm",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_SHARPEDO_BLUFF_DUSK] = {
        /* h01p99d: chapter 16's H01P99D */
        .bplFileName = "EH0199D",
        .bpcFileName = "EH0199Dc",
        .bmaFileName = "EH0199Dm",
        .bpaFileNames = {"EH0199D1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_SHARPEDO_BLUFF_NIGHT] = {
        /* h01p99e: chapter 16's H01P99E */
        .bplFileName = "EH0199E",
        .bpcFileName = "EH0199Ec",
        .bmaFileName = "EH0199Em",
        .bpaFileNames = {"EH0199E1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_BLUFF_INSIDE] = {
        /* h02p99a: chapter 16's H02P99A */
        .bplFileName = "EH0299A",
        .bpcFileName = "EH0299Ac",
        .bmaFileName = "EH0299Am",
        .bpaFileNames = {"EH0299A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_BLUFF_INSIDE_NIGHT] = {
        /* h02p99c: chapter 16's H02P99C */
        .bplFileName = "EH0299C",
        .bpcFileName = "EH0299Cc",
        .bmaFileName = "EH0299Cm",
        .bpaFileNames = {"EH0299C1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_HOT_SPRING_CH16] = {
        /* p26p01a: chapter 16's P26P01A */
        .bplFileName = "EP2601A",
        .bpcFileName = "EP2601Ac",
        .bmaFileName = "EP2601Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_BEACH_SKY_CH16] = {
        /* v01p03a: chapter 16's V01P03A */
        .bplFileName = "EV0103A",
        .bpcFileName = "EV0103Ac",
        .bmaFileName = "EV0103Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_GUILD_VIEW_CH16] = {
        /* v02p06a: chapter 16's V02P06A */
        .bplFileName = "EV0206A",
        .bpcFileName = "EV0206Ac",
        .bmaFileName = "EV0206Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_BRINE_VIEW] = {
        /* v03p06b: chapter 16's V03P06B */
        .bplFileName = "EV0306B",
        .bpcFileName = "EV0306Bc",
        .bmaFileName = "EV0306Bm",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_BLUFF_VIEW_CH16] = {
        /* v21p01a: chapter 16's V21P01A */
        .bplFileName = "EV2101A",
        .bpcFileName = "EV2101Ac",
        .bmaFileName = "EV2101Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_BLUFF_VIEW_2] = {
        /* v21p02a: chapter 16's V21P02A */
        .bplFileName = "EV2102A",
        .bpcFileName = "EV2102Ac",
        .bmaFileName = "EV2102Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_BLUFF_VIEW_3] = {
        /* v21p02b: chapter 16's V21P02B */
        .bplFileName = "EV2102B",
        .bpcFileName = "EV2102Bc",
        .bmaFileName = "EV2102Bm",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_MOONLIT_SEA] = {
        /* v22p03a: The sea under the moon (chapter 18) */
        .bplFileName = "EV2203A",
        .bpcFileName = "EV2203Ac",
        .bmaFileName = "EV2203Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_SHORE_NIGHT] = {
        /* p10p01a: The shore at night (chapter 18) */
        .bplFileName = "EP1001A",
        .bpcFileName = "EP1001Ac",
        .bmaFileName = "EP1001Am",
        .bpaFileNames = {"EP1001A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_BRINE_PATTERN] = {
        /* v23p01a: Chapter 18: v23p01a */
        .bplFileName = "EV2301A",
        .bpcFileName = "EV2301Ac",
        .bmaFileName = "EV2301Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_BRINE_ALTAR] = {
        /* v23p04a: Chapter 18: v23p04a */
        .bplFileName = "EV2304A",
        .bpcFileName = "EV2304Ac",
        .bmaFileName = "EV2304Am",
        .bpaFileNames = {"EV2304A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_BRINE_CAVE_MOUTH] = {
        /* d25p11a: Chapter 18: d25p11a */
        .bplFileName = "ED2511A",
        .bpcFileName = "ED2511Ac",
        .bmaFileName = "ED2511Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_LOWER_BRINE_STOP] = {
        /* d26p21a: Chapter 18: d26p21a */
        .bplFileName = "ED2621A",
        .bpcFileName = "ED2621Ac",
        .bmaFileName = "ED2621Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_BRINE_PIT_WAY] = {
        /* d26p31a: Chapter 18: d26p31a */
        .bplFileName = "ED2631A",
        .bpcFileName = "ED2631Ac",
        .bmaFileName = "ED2631Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_BRINE_PIT_ARENA] = {
        /* d26p43a: Chapter 18: d26p43a */
        .bplFileName = "ED2643A",
        .bpcFileName = "ED2643Ac",
        .bmaFileName = "ED2643Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_LAPRAS_SHORE] = {
        /* p11p01a: Chapter 18: p11p01a */
        .bplFileName = "EP1101A",
        .bpcFileName = "EP1101Ac",
        .bmaFileName = "EP1101Am",
        .bpaFileNames = {"EP1101A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_QUICKSAND_REST_STOP] = {
        /* d15p21a: Quicksand Pit's rest stop */
        .bplFileName = "ED1521A",
        .bpcFileName = "ED1521Ac",
        .bmaFileName = "ED1521Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_NIGHT_SEA_CH19] = {
        /* v24p01a: chapter 19 */
        .bplFileName = "EV2401A",
        .bpcFileName = "EV2401Ac",
        .bmaFileName = "EV2401Am",
        .bpaFileNames = {"EV2401A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_DAY_SEA_CH19] = {
        /* v24p02a: chapter 19 */
        .bplFileName = "EV2402A",
        .bpcFileName = "EV2402Ac",
        .bmaFileName = "EV2402Am",
        .bpaFileNames = {"EV2402A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_LAPRAS_SIDE_CH19] = {
        /* v24p03a: chapter 19 */
        .bplFileName = "EV2403A",
        .bpcFileName = "EV2403Ac",
        .bmaFileName = "EV2403Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_CALM_SEA_CH19] = {
        /* v24p04a: chapter 19 */
        .bplFileName = "EV2404A",
        .bpcFileName = "EV2404Ac",
        .bmaFileName = "EV2404Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_HIDDEN_LAND_FAR_CH19] = {
        /* v24p05a: chapter 19 */
        .bplFileName = "EV2405A",
        .bpcFileName = "EV2405Ac",
        .bmaFileName = "EV2405Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_HIDDEN_LAND_CLIFF_CH19] = {
        /* v24p06a: chapter 19 */
        .bplFileName = "EV2406A",
        .bpcFileName = "EV2406Ac",
        .bmaFileName = "EV2406Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_SEA_HORIZON_CH19] = {
        /* v24p09a: chapter 19 */
        .bplFileName = "EV2409A",
        .bpcFileName = "EV2409Ac",
        .bmaFileName = "EV2409Am",
        .bpaFileNames = {"EV2409A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_HIDDEN_LAND] = {
        /* d27p11a: chapter 19 */
        .bplFileName = "ED2711A",
        .bpcFileName = "ED2711Ac",
        .bmaFileName = "ED2711Am",
        .bpaFileNames = {"ED2711A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_TEMPORAL_TOWER] = {
        /* d28p21a: chapter 19 */
        .bplFileName = "ED2821A",
        .bpcFileName = "ED2821Ac",
        .bmaFileName = "ED2821Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_TEMPORAL_TOWER_MID] = {
        /* d28p31a: chapter 19 */
        .bplFileName = "ED2831A",
        .bpcFileName = "ED2831Ac",
        .bmaFileName = "ED2831Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_TEMPORAL_TOWER_UP] = {
        /* d28p32a: chapter 19 */
        .bplFileName = "ED2832A",
        .bpcFileName = "ED2832Ac",
        .bmaFileName = "ED2832Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_TEMPORAL_TOWER_PEAK] = {
        /* d28p33a: chapter 19 */
        .bplFileName = "ED2833A",
        .bpcFileName = "ED2833Ac",
        .bmaFileName = "ED2833Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_TEMPORAL_SUMMIT] = {
        /* d28p44a: chapter 19 */
        .bplFileName = "ED2844A",
        .bpcFileName = "ED2844Ac",
        .bmaFileName = "ED2844Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_RAINBOW_STONESHIP] = {
        /* d29p11a: the Rainbow Stoneship (EoS D29P11A) */
        .bplFileName = "ED2911A",
        .bpcFileName = "ED2911Ac",
        .bmaFileName = "ED2911Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_TEMPORAL_APPROACH] = {
        /* d30p21a: the Temporal Tower approach (EoS D30P21A) */
        .bplFileName = "ED3021A",
        .bpcFileName = "ED3021Ac",
        .bmaFileName = "ED3021Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_PINNACLE_APPROACH] = {
        /* d30p41a: the pinnacle approach (EoS D30P41A) */
        .bplFileName = "ED3041A",
        .bpcFileName = "ED3041Ac",
        .bmaFileName = "ED3041Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_CLOUD_SEA_CH20_1] = {
        /* p12p01a: the golden cloud sea (EoS P12P01A) */
        .bplFileName = "EP1201A",
        .bpcFileName = "EP1201Ac",
        .bmaFileName = "EP1201Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_CLOUD_SEA_CH20_2] = {
        /* p12p02a: the golden cloud sea, far (EoS P12P02A) */
        .bplFileName = "EP1202A",
        .bpcFileName = "EP1202Ac",
        .bmaFileName = "EP1202Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_TOWER_CLOUDS_CH20] = {
        /* p13p01a: the tower in the clouds (EoS P13P01A) */
        .bplFileName = "EP1301A",
        .bpcFileName = "EP1301Ac",
        .bmaFileName = "EP1301Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_PINNACLE_FIELD] = {
        /* d30p32a: the pinnacle field (EoS D30P32A) */
        .bplFileName = "ED3032A",
        .bpcFileName = "ED3032Ac",
        .bmaFileName = "ED3032Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_PINNACLE_RIDGE] = {
        /* d30p33a: the pinnacle ridge (EoS D30P33A) */
        .bplFileName = "ED3033A",
        .bpcFileName = "ED3033Ac",
        .bmaFileName = "ED3033Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_RETURN_SEA] = {
        /* v26p02a: the return flight over the sea (EoS V26P02A) */
        .bplFileName = "EV2602A",
        .bpcFileName = "EV2602Ac",
        .bmaFileName = "EV2602Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_RETURN_CLOUDS] = {
        /* v26p03a: the return flight through clouds (EoS V26P03A) */
        .bplFileName = "EV2603A",
        .bpcFileName = "EV2603Ac",
        .bmaFileName = "EV2603Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_RETURN_SHORE] = {
        /* v26p05a: the beach panorama (EoS V26P05A) */
        .bplFileName = "EV2605A",
        .bpcFileName = "EV2605Ac",
        .bmaFileName = "EV2605Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_RETURN_FALLS] = {
        /* v26p07a: the waterfall view (EoS V26P07A) */
        .bplFileName = "EV2607A",
        .bpcFileName = "EV2607Ac",
        .bmaFileName = "EV2607Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_RETURN_TOWER] = {
        /* v26p09a: the tower from afar (EoS V26P09A) */
        .bplFileName = "EV2609A",
        .bpcFileName = "EV2609Ac",
        .bmaFileName = "EV2609Am",
        .bpaFileNames = {"EV2609A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_RETURN_SKY] = {
        /* v26p11a: the sky at the end (EoS V26P11A) */
        .bplFileName = "EV2611A",
        .bpcFileName = "EV2611Ac",
        .bmaFileName = "EV2611Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_RETURN_ISLE] = {
        /* v26p10a: the isle below (EoS V26P10A) */
        .bplFileName = "EV2610A",
        .bpcFileName = "EV2610Ac",
        .bmaFileName = "EV2610Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_MYSTIFYING_FOREST] = {
        /* d31p11a: the graduation exam's forest */
        .bplFileName = "ED3111A",
        .bpcFileName = "ED3111Ac",
        .bmaFileName = "ED3111Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_MYSTIFYING_CLEARING] = {
        /* d31p31a: the graduation exam's clearing */
        .bplFileName = "ED3131A",
        .bpcFileName = "ED3131Ac",
        .bmaFileName = "ED3131Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_MYSTIFYING_DEPTHS] = {
        /* d31p41a: the graduation exam's depths */
        .bplFileName = "ED3141A",
        .bpcFileName = "ED3141Ac",
        .bmaFileName = "ED3141Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_LUMINOUS_SPRING] = {
        /* p14p01a: the graduation exam's spring */
        .bplFileName = "EP1401A",
        .bpcFileName = "EP1401Ac",
        .bmaFileName = "EP1401Am",
        .bpaFileNames = {"EP1401A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_LUMINOUS_SPRING_2] = {
        /* p14p01a2: the graduation exam's spring2 (p14p01a's palettes and
         * tiles, its own layout) */
        .bplFileName = "EP1401A",
        .bpcFileName = "EP1401Ac",
        .bmaFileName = "EP1402Am",
        .bpaFileNames = {"EP1401A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_SHAYMIN_WAY] = {
        /* v37p01a: Sky Peak: the way there */
        .bplFileName = "EV3701A",
        .bpcFileName = "EV3701Ac",
        .bmaFileName = "EV3701Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_SHAYMIN_PEAK_SKY] = {
        /* v37p02a: the flower field under the sky */
        .bplFileName = "EV3702A",
        .bpcFileName = "EV3702Ac",
        .bmaFileName = "EV3702Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_SHAYMIN_PEAK_NIGHT] = {
        /* v37p03a: the flower field above the clouds */
        .bplFileName = "EV3703A",
        .bpcFileName = "EV3703Ac",
        .bmaFileName = "EV3703Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_SHAYMIN_VILLAGE] = {
        /* d73p11a: Shaymin Village */
        .bplFileName = "ED7311A",
        .bpcFileName = "ED7311Ac",
        .bmaFileName = "ED7311Am",
        .bpaFileNames = {"ED7311A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_PEAK_STATION_1] = {
        /* d73p21a: Sky Peak 2nd station */
        .bplFileName = "ED7321A",
        .bpcFileName = "ED7321Ac",
        .bmaFileName = "ED7321Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_PEAK_STATION_2] = {
        /* d73p22a: Sky Peak 3rd station */
        .bplFileName = "ED7322A",
        .bpcFileName = "ED7322Ac",
        .bmaFileName = "ED7322Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_PEAK_STATION_3] = {
        /* d73p23a: Sky Peak 4th station */
        .bplFileName = "ED7323A",
        .bpcFileName = "ED7323Ac",
        .bmaFileName = "ED7323Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_PEAK_STATION_4] = {
        /* d73p24a: Sky Peak 5th station */
        .bplFileName = "ED7324A",
        .bpcFileName = "ED7324Ac",
        .bmaFileName = "ED7324Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_PEAK_STATION_5] = {
        /* d73p25a: Sky Peak 6th station */
        .bplFileName = "ED7325A",
        .bpcFileName = "ED7325Ac",
        .bmaFileName = "ED7325Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_PEAK_STATION_6] = {
        /* d73p26a: Sky Peak 7th station */
        .bplFileName = "ED7326A",
        .bpcFileName = "ED7326Ac",
        .bmaFileName = "ED7326Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_PEAK_STATION_7] = {
        /* d73p27a: Sky Peak 8th station */
        .bplFileName = "ED7327A",
        .bpcFileName = "ED7327Ac",
        .bmaFileName = "ED7327Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_PEAK_STATION_8] = {
        /* d73p28a: Sky Peak 9th station */
        .bplFileName = "ED7328A",
        .bpcFileName = "ED7328Ac",
        .bmaFileName = "ED7328Am",
        .bpaFileNames = {"ED7328A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_PEAK_SUMMIT_WAY] = {
        /* d73p29a: Sky Peak summit way */
        .bplFileName = "ED7329A",
        .bpcFileName = "ED7329Ac",
        .bmaFileName = "ED7329Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_PEAK_SUMMIT_GROUND] = {
        /* d73p31a: Sky Peak summit */
        .bplFileName = "ED7331A",
        .bpcFileName = "ED7331Ac",
        .bmaFileName = "ED7331Am",
        .bpaFileNames = {"ED7331A1", NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_PEAK_SUMMIT_SLUDGE] = {
        /* d73p41a: Sky Peak summit, fouled */
        .bplFileName = "ED7341A",
        .bpcFileName = "ED7341Ac",
        .bmaFileName = "ED7341Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_PEAK_HAZE] = {
        /* w03a: the summit haze layer (weather, never a map) */
        .bplFileName = "EHAZE1A",
        .bpcFileName = "EHAZE1Ac",
        .bmaFileName = "EHAZE1Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_BLIZZARD_ENTRY] = {
        /* d79p11a: the foot of Crevice Cave */
        .bplFileName = "ED7911A",
        .bpcFileName = "ED7911Ac",
        .bmaFileName = "ED7911Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_CREVICE_PIT] = {
        /* d79p41a: the depths of Crevice Cave */
        .bplFileName = "ED7941A",
        .bpcFileName = "ED7941Ac",
        .bmaFileName = "ED7941Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_WORLD_MAP_6] = {
        /* s01p01a: the world map, level 6 */
        .bplFileName = "EW0006A",
        .bpcFileName = "EW0006Ac",
        .bmaFileName = "EW0006Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_WORLD_MAP_7] = {
        /* s01p01a: the world map, level 7 */
        .bplFileName = "EW0007A",
        .bpcFileName = "EW0007Ac",
        .bmaFileName = "EW0007Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_WORLD_MAP_8] = {
        /* s01p01a: the world map, level 8 */
        .bplFileName = "EW0008A",
        .bpcFileName = "EW0008Ac",
        .bmaFileName = "EW0008Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_CREVICE_REST] = {
        /* d79p21a: the Crevice Cave rest stop */
        .bplFileName = "ED7921A",
        .bpcFileName = "ED7921Ac",
        .bmaFileName = "ED7921Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_SURROUNDED_END] = {
        /* d34p41a: the Surrounded Sea's end */
        .bplFileName = "ED7951A",
        .bpcFileName = "ED7951Ac",
        .bmaFileName = "ED7951Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_MIRACLE_REST] = {
        /* d35p21a: the Miracle Sea rest stop */
        .bplFileName = "ED7961A",
        .bpcFileName = "ED7961Ac",
        .bmaFileName = "ED7961Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_MIRACLE_DEPTHS] = {
        /* d35p41a: the Miracle Sea depths */
        .bplFileName = "ED7971A",
        .bpcFileName = "ED7971Ac",
        .bmaFileName = "ED7971Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_AEGIS_REST1] = {
        /* d32p11a: the Ice Aegis Cave entrance */
        .bplFileName = "ED3211A",
        .bpcFileName = "ED3211Ac",
        .bmaFileName = "ED3211Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_AEGIS_REST2] = {
        /* d32p12a: the Rock Aegis Cave entrance */
        .bplFileName = "ED3212A",
        .bpcFileName = "ED3212Ac",
        .bmaFileName = "ED3212Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_AEGIS_REST3] = {
        /* d32p13a: the Steel Aegis Cave entrance */
        .bplFileName = "ED3213A",
        .bpcFileName = "ED3213Ac",
        .bmaFileName = "ED3213Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_AEGIS_EXIT] = {
        /* d32p14a: outside Aegis Cave */
        .bplFileName = "ED3214A",
        .bpcFileName = "ED3214Ac",
        .bmaFileName = "ED3214Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_AEGIS_DOOR1] = {
        /* d32p31a: the Regice stone marker */
        .bplFileName = "ED3231A",
        .bpcFileName = "ED3231Ac",
        .bmaFileName = "ED3231Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_AEGIS_DOOR2] = {
        /* d32p32a: the Regirock stone marker */
        .bplFileName = "ED3232A",
        .bpcFileName = "ED3232Ac",
        .bmaFileName = "ED3232Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_AEGIS_DOOR3] = {
        /* d32p33a: the Registeel stone marker */
        .bplFileName = "ED3233A",
        .bpcFileName = "ED3233Ac",
        .bmaFileName = "ED3233Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
    [MAP_FILE_ID_SKY_REGIGIGAS_HALL] = {
        /* d32p44a: the Regigigas hall */
        .bplFileName = "ED3244A",
        .bpcFileName = "ED3244Ac",
        .bmaFileName = "ED3244Am",
        .bpaFileNames = {NULL, NULL, NULL, NULL},
    },
#endif
};
