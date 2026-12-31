#include "global.h"
#include "globaldata.h"
#include "ground_map_conversion_table.h"
#include "ground_place.h"
#include "map_files_table.h"
#include "constants/ground_map.h"

const GroundConversionStruct gGroundMapConversionTable[MAP_COUNT] = {
    [MAP_SQUARE] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SQUARE,
        .mapFileTableId = MAP_FILE_ID_SQUARE,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00000"),
    },
    [MAP_POKEMON_SQUARE] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_POKEMON_SQUARE,
        .mapFileTableId = MAP_FILE_ID_POKEMON_SQUARE,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00001"),
    },
    [MAP_WHISCASH_POND] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_WHISCASH_POND,
        .mapFileTableId = MAP_FILE_ID_WHISCASH_POND,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00002"),
    },
    [MAP_WHISCASH_POND_OPEN] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_WHISCASH_POND,
        .mapFileTableId = MAP_FILE_ID_WHISCASH_POND_OPEN,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00003"),
    },
    [MAP_PELIPPER_POST_OFFICE] = {
        .unk0 = 5,
        .groundPlaceId = GROUND_PLACE_PELIPPER_POST_OFFICE,
        .mapFileTableId = MAP_FILE_ID_PELIPPER_POST_OFFICE,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00004"),
    },
    [MAP_PELIPPER_POST_OFFICE_INSIDE] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_PELIPPER_POST_OFFICE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_PELIPPER_POST_OFFICE_INSIDE,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00005"),
    },
    [MAP_MAKUHITA_DOJO] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_MAKUHITA_DOJO,
        .mapFileTableId = MAP_FILE_ID_MAKUHITA_DOJO,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00006"),
    },
    [MAP_MAKUHITA_DOJO_INSIDE] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_MAKUHITA_DOJO_INSIDE,
        .mapFileTableId = MAP_FILE_ID_MAKUHITA_DOJO_INSIDE,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00007"),
    },
    [MAP_LUMINOUS_CAVE] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_LUMINOUS_CAVE,
        .mapFileTableId = MAP_FILE_ID_LUMINOUS_CAVE,
        .unk6 = 0,
        .text = _("__ground_amd_conversion_00008"),
    },
    [MAP_TEAM_BASE_PIKACHU_BASIC] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_PIKACHU_BASIC,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00010"),
    },
    [MAP_TEAM_BASE_PIKACHU_CONSTRUCTION] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_PIKACHU_CONSTRUCTION,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00011"),
    },
    [MAP_TEAM_BASE_PIKACHU_FINAL] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_PIKACHU_FINAL,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00012"),
    },
    [MAP_TEAM_BASE_INSIDE_PIKACHU_BASIC] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_PIKACHU_BASIC,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00013"),
    },
    [MAP_TEAM_BASE_INSIDE_PIKACHU_CONSTRUCTION] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_PIKACHU_CONSTRUCTION,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00014"),
    },
    [MAP_TEAM_BASE_INSIDE_PIKACHU_FINAL] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_PIKACHU_FINAL,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00015"),
    },
    [MAP_TEAM_BASE_MEOWTH_BASIC] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_MEOWTH_BASIC,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00016"),
    },
    [MAP_TEAM_BASE_MEOWTH_CONSTRUCTION] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_MEOWTH_CONSTRUCTION,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00017"),
    },
    [MAP_TEAM_BASE_MEOWTH_FINAL] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_MEOWTH_FINAL,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00018"),
    },
    [MAP_TEAM_BASE_INSIDE_MEOWTH_BASIC] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_MEOWTH_BASIC,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00019"),
    },
    [MAP_TEAM_BASE_INSIDE_MEOWTH_CONSTRUCTION] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_MEOWTH_CONSTRUCTION,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00020"),
    },
    [MAP_TEAM_BASE_INSIDE_MEOWTH_FINAL] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_MEOWTH_FINAL,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00021"),
    },
    [MAP_TEAM_BASE_EEVEE_BASIC] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_EEVEE_BASIC,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00022"),
    },
    [MAP_TEAM_BASE_EEVEE_CONSTRUCTION] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_EEVEE_CONSTRUCTION,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00023"),
    },
    [MAP_TEAM_BASE_EEVEE_FINAL] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_EEVEE_FINAL,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00024"),
    },
    [MAP_TEAM_BASE_INSIDE_EEVEE_BASIC] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_EEVEE_BASIC,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00025"),
    },
    [MAP_TEAM_BASE_INSIDE_EEVEE_CONSTRUCTION] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_EEVEE_CONSTRUCTION,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00026"),
    },
    [MAP_TEAM_BASE_INSIDE_EEVEE_FINAL] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_EEVEE_FINAL,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00027"),
    },
    [MAP_TEAM_BASE_SKITTY_BASIC] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_SKITTY_BASIC,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00028"),
    },
    [MAP_TEAM_BASE_SKITTY_CONSTRUCTION] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_SKITTY_CONSTRUCTION,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00029"),
    },
    [MAP_TEAM_BASE_SKITTY_FINAL] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_SKITTY_FINAL,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00030"),
    },
    [MAP_TEAM_BASE_INSIDE_SKITTY_BASIC] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_SKITTY_BASIC,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00031"),
    },
    [MAP_TEAM_BASE_INSIDE_SKITTY_CONSTRUCTION] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_SKITTY_CONSTRUCTION,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00032"),
    },
    [MAP_TEAM_BASE_INSIDE_SKITTY_FINAL] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_SKITTY_FINAL,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00033"),
    },
    [MAP_TEAM_BASE_SQUIRTLE_BASIC] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_SQUIRTLE_BASIC,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00034"),
    },
    [MAP_TEAM_BASE_SQUIRTLE_CONSTRUCTION] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_SQUIRTLE_CONSTRUCTION,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00035"),
    },
    [MAP_TEAM_BASE_SQUIRTLE_FINAL] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_SQUIRTLE_FINAL,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00036"),
    },
    [MAP_TEAM_BASE_INSIDE_SQUIRTLE_BASIC] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_SQUIRTLE_BASIC,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00037"),
    },
    [MAP_TEAM_BASE_INSIDE_SQUIRTLE_CONSTRUCTION] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_SQUIRTLE_CONSTRUCTION,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00038"),
    },
    [MAP_TEAM_BASE_INSIDE_SQUIRTLE_FINAL] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_SQUIRTLE_FINAL,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00039"),
    },
    [MAP_TEAM_BASE_TOTODILE_BASIC] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_TOTODILE_BASIC,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00040"),
    },
    [MAP_TEAM_BASE_TOTODILE_CONSTRUCTION] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_TOTODILE_CONSTRUCTION,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00041"),
    },
    [MAP_TEAM_BASE_TOTODILE_FINAL] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_TOTODILE_FINAL,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00042"),
    },
    [MAP_TEAM_BASE_INSIDE_TOTODILE_BASIC] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_TOTODILE_BASIC,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00043"),
    },
    [MAP_TEAM_BASE_INSIDE_TOTODILE_CONSTRUCTION] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_TOTODILE_CONSTRUCTION,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00044"),
    },
    [MAP_TEAM_BASE_INSIDE_TOTODILE_FINAL] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_TOTODILE_FINAL,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00045"),
    },
    [MAP_TEAM_BASE_MUDKIP_BASIC] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_MUDKIP_BASIC,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00046"),
    },
    [MAP_TEAM_BASE_MUDKIP_CONSTRUCTION] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_MUDKIP_CONSTRUCTION,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00047"),
    },
    [MAP_TEAM_BASE_MUDKIP_FINAL] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_MUDKIP_FINAL,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00048"),
    },
    [MAP_TEAM_BASE_INSIDE_MUDKIP_BASIC] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_MUDKIP_BASIC,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00049"),
    },
    [MAP_TEAM_BASE_INSIDE_MUDKIP_CONSTRUCTION] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_MUDKIP_CONSTRUCTION,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00050"),
    },
    [MAP_TEAM_BASE_INSIDE_MUDKIP_FINAL] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_MUDKIP_FINAL,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00051"),
    },
    [MAP_TEAM_BASE_PSYDUCK_BASIC] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_PSYDUCK_BASIC,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00052"),
    },
    [MAP_TEAM_BASE_PSYDUCK_CONSTRUCTION] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_PSYDUCK_CONSTRUCTION,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00053"),
    },
    [MAP_TEAM_BASE_PSYDUCK_FINAL] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_PSYDUCK_FINAL,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00054"),
    },
    [MAP_TEAM_BASE_INSIDE_PSYDUCK_BASIC] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_PSYDUCK_BASIC,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00055"),
    },
    [MAP_TEAM_BASE_INSIDE_PSYDUCK_CONSTRUCTION] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_PSYDUCK_CONSTRUCTION,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00056"),
    },
    [MAP_TEAM_BASE_INSIDE_PSYDUCK_FINAL] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_PSYDUCK_FINAL,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00057"),
    },
    [MAP_TEAM_BASE_CHARMANDER_BASIC] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_CHARMANDER_BASIC,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00058"),
    },
    [MAP_TEAM_BASE_CHARMANDER_CONSTRUCTION] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_CHARMANDER_CONSTRUCTION,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00059"),
    },
    [MAP_TEAM_BASE_CHARMANDER_FINAL] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_CHARMANDER_FINAL,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00060"),
    },
    [MAP_TEAM_BASE_INSIDE_CHARMANDER_BASIC] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_CHARMANDER_BASIC,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00061"),
    },
    [MAP_TEAM_BASE_INSIDE_CHARMANDER_CONSTRUCTION] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_CHARMANDER_CONSTRUCTION,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00062"),
    },
    [MAP_TEAM_BASE_INSIDE_CHARMANDER_FINAL] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_CHARMANDER_FINAL,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00063"),
    },
    [MAP_TEAM_BASE_TORCHIC_BASIC] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_TORCHIC_BASIC,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00064"),
    },
    [MAP_TEAM_BASE_TORCHIC_CONSTRUCTION] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_TORCHIC_CONSTRUCTION,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00065"),
    },
    [MAP_TEAM_BASE_TORCHIC_FINAL] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_TORCHIC_FINAL,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00066"),
    },
    [MAP_TEAM_BASE_INSIDE_TORCHIC_BASIC] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_TORCHIC_BASIC,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00067"),
    },
    [MAP_TEAM_BASE_INSIDE_TORCHIC_CONSTRUCTION] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_TORCHIC_CONSTRUCTION,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00068"),
    },
    [MAP_TEAM_BASE_INSIDE_TORCHIC_FINAL] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_TORCHIC_FINAL,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00069"),
    },
    [MAP_TEAM_BASE_CYNDAQUIL_BASIC] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_CYNDAQUIL_BASIC,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00070"),
    },
    [MAP_TEAM_BASE_CYNDAQUIL_CONSTRUCTION] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_CYNDAQUIL_CONSTRUCTION,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00071"),
    },
    [MAP_TEAM_BASE_CYNDAQUIL_FINAL] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_CYNDAQUIL_FINAL,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00072"),
    },
    [MAP_TEAM_BASE_INSIDE_CYNDAQUIL_BASIC] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_CYNDAQUIL_BASIC,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00073"),
    },
    [MAP_TEAM_BASE_INSIDE_CYNDAQUIL_CONSTRUCTION] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_CYNDAQUIL_CONSTRUCTION,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00074"),
    },
    [MAP_TEAM_BASE_INSIDE_CYNDAQUIL_FINAL] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_CYNDAQUIL_FINAL,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00075"),
    },
    [MAP_TEAM_BASE_CUBONE_BASIC] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_CUBONE_BASIC,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00076"),
    },
    [MAP_TEAM_BASE_CUBONE_CONSTRUCTION] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_CUBONE_CONSTRUCTION,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00077"),
    },
    [MAP_TEAM_BASE_CUBONE_FINAL] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_CUBONE_FINAL,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00078"),
    },
    [MAP_TEAM_BASE_INSIDE_CUBONE_BASIC] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_CUBONE_BASIC,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00079"),
    },
    [MAP_TEAM_BASE_INSIDE_CUBONE_CONSTRUCTION] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_CUBONE_CONSTRUCTION,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00080"),
    },
    [MAP_TEAM_BASE_INSIDE_CUBONE_FINAL] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_CUBONE_FINAL,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00081"),
    },
    [MAP_TEAM_BASE_MACHOP_BASIC] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_MACHOP_BASIC,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00082"),
    },
    [MAP_TEAM_BASE_MACHOP_CONSTRUCTION] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_MACHOP_CONSTRUCTION,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00083"),
    },
    [MAP_TEAM_BASE_MACHOP_FINAL] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_MACHOP_FINAL,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00084"),
    },
    [MAP_TEAM_BASE_INSIDE_MACHOP_BASIC] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_MACHOP_BASIC,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00085"),
    },
    [MAP_TEAM_BASE_INSIDE_MACHOP_CONSTRUCTION] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_MACHOP_CONSTRUCTION,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00086"),
    },
    [MAP_TEAM_BASE_INSIDE_MACHOP_FINAL] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_MACHOP_FINAL,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00087"),
    },
    [MAP_TEAM_BASE_BULBASAUR_BASIC] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_BULBASAUR_BASIC,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00088"),
    },
    [MAP_TEAM_BASE_BULBASAUR_CONSTRUCTION] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_BULBASAUR_CONSTRUCTION,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00089"),
    },
    [MAP_TEAM_BASE_BULBASAUR_FINAL] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_BULBASAUR_FINAL,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00090"),
    },
    [MAP_TEAM_BASE_INSIDE_BULBASAUR_BASIC] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_BULBASAUR_BASIC,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00091"),
    },
    [MAP_TEAM_BASE_INSIDE_BULBASAUR_CONSTRUCTION] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_BULBASAUR_CONSTRUCTION,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00092"),
    },
    [MAP_TEAM_BASE_INSIDE_BULBASAUR_FINAL] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_BULBASAUR_FINAL,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00093"),
    },
    [MAP_TEAM_BASE_CHIKORITA_BASIC] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_CHIKORITA_BASIC,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00094"),
    },
    [MAP_TEAM_BASE_CHIKORITA_CONSTRUCTION] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_CHIKORITA_CONSTRUCTION,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00095"),
    },
    [MAP_TEAM_BASE_CHIKORITA_FINAL] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_CHIKORITA_FINAL,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00096"),
    },
    [MAP_TEAM_BASE_INSIDE_CHIKORITA_BASIC] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_CHIKORITA_BASIC,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00097"),
    },
    [MAP_TEAM_BASE_INSIDE_CHIKORITA_CONSTRUCTION] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_CHIKORITA_CONSTRUCTION,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00098"),
    },
    [MAP_TEAM_BASE_INSIDE_CHIKORITA_FINAL] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_CHIKORITA_FINAL,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00099"),
    },
    [MAP_TEAM_BASE_TREECKO_BASIC] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_TREECKO_BASIC,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00100"),
    },
    [MAP_TEAM_BASE_TREECKO_CONSTRUCTION] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_TREECKO_CONSTRUCTION,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00101"),
    },
    [MAP_TEAM_BASE_TREECKO_FINAL] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_TREECKO_FINAL,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00102"),
    },
    [MAP_TEAM_BASE_INSIDE_TREECKO_BASIC] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_TREECKO_BASIC,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00103"),
    },
    [MAP_TEAM_BASE_INSIDE_TREECKO_CONSTRUCTION] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_TREECKO_CONSTRUCTION,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00104"),
    },
    [MAP_TEAM_BASE_INSIDE_TREECKO_FINAL] = {
        .unk0 = 2,
        .groundPlaceId = GROUND_PLACE_TEAM_BASE_INSIDE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_INSIDE_TREECKO_FINAL,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00105"),
    },
    [MAP_FRIEND_AREA_BOUNTIFUL_SEA] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_BOUNTIFUL_SEA,
        .unk6 = 1,
        .text = _("__ground_amd_conversion_00106"),
    },
    [MAP_FRIEND_AREA_TREASURE_SEA] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_TREASURE_SEA,
        .unk6 = 14,
        .text = _("__ground_amd_conversion_00108"),
    },
    [MAP_FRIEND_AREA_SERENE_SEA] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_SERENE_SEA,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00109"),
    },
    [MAP_FRIEND_AREA_DEEP_SEA_FLOOR] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_DEEP_SEA_FLOOR,
        .unk6 = 2,
        .text = _("__ground_amd_conversion_00110"),
    },
    [MAP_FRIEND_AREA_DEEP_SEA_CURRENT] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_DEEP_SEA_CURRENT,
        .unk6 = 3,
        .text = _("__ground_amd_conversion_00112"),
    },
    [MAP_FRIEND_AREA_SEAFLOOR_CAVE] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_SEAFLOOR_CAVE,
        .unk6 = 4,
        .text = _("__ground_amd_conversion_00114"),
    },
    [MAP_FRIEND_AREA_SHALLOW_BEACH] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_SHALLOW_BEACH,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00116"),
    },
    [MAP_FRIEND_AREA_MT_DEEPGREEN] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_MT_DEEPGREEN,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00117"),
    },
    [MAP_FRIEND_AREA_MT_CLEFT] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_MT_CLEFT,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00118"),
    },
    [MAP_FRIEND_AREA_MT_MOONVIEW] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_MT_MOONVIEW,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00119"),
    },
    [MAP_FRIEND_AREA_RAINBOW_PEAK] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_RAINBOW_PEAK,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00120"),
    },
    [MAP_FRIEND_AREA_WILD_PLAINS] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_WILD_PLAINS,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00121"),
    },
    [MAP_FRIEND_AREA_BEAU_PLAINS] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_BEAU_PLAINS,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00122"),
    },
    [MAP_FRIEND_AREA_SKY_BLUE_PLAINS] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_SKY_BLUE_PLAINS,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00123"),
    },
    [MAP_FRIEND_AREA_SAFARI] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_SAFARI,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00124"),
    },
    [MAP_FRIEND_AREA_SCORCHED_PLAINS] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_SCORCHED_PLAINS,
        .unk6 = 13,
        .text = _("__ground_amd_conversion_00125"),
    },
    [MAP_FRIEND_AREA_SACRED_FIELD] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_SACRED_FIELD,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00126"),
    },
    [MAP_FRIEND_AREA_MIST_RISE_FOREST] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_MIST_RISE_FOREST,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00127"),
    },
    [MAP_FRIEND_AREA_FLYAWAY_FOREST] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_FLYAWAY_FOREST,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00128"),
    },
    [MAP_FRIEND_AREA_OVERGROWN_FOREST] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_OVERGROWN_FOREST,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00129"),
    },
    [MAP_FRIEND_AREA_ENERGETIC_FOREST] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_ENERGETIC_FOREST,
        .unk6 = 5,
        .text = _("__ground_amd_conversion_00130"),
    },
    [MAP_FRIEND_AREA_MUSHROOM_FOREST] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_MUSHROOM_FOREST,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00132"),
    },
    [MAP_FRIEND_AREA_HEALING_FOREST] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_HEALING_FOREST,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00133"),
    },
    [MAP_FRIEND_AREA_TRANSFORM_FOREST] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_TRANSFORM_FOREST,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00134"),
    },
    [MAP_FRIEND_AREA_SECRETIVE_FOREST] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_SECRETIVE_FOREST,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00135"),
    },
    [MAP_FRIEND_AREA_RUB_A_DUB_RIVER] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_RUB_A_DUB_RIVER,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00136"),
    },
    [MAP_FRIEND_AREA_TADPOLE_POND] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_TADPOLE_POND,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00137"),
    },
    [MAP_FRIEND_AREA_TURTLESHELL_POND] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_TURTLESHELL_POND,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00138"),
    },
    [MAP_FRIEND_AREA_MYSTIC_LAKE] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_MYSTIC_LAKE,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00139"),
    },
    [MAP_FRIEND_AREA_WATERFALL_LAKE] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_WATERFALL_LAKE,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00140"),
    },
    [MAP_FRIEND_AREA_PEANUT_SWAMP] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_PEANUT_SWAMP,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00141"),
    },
    [MAP_FRIEND_AREA_POISON_SWAMP] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_POISON_SWAMP,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00142"),
    },
    [MAP_FRIEND_AREA_ECHO_CAVE] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_ECHO_CAVE,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00143"),
    },
    [MAP_FRIEND_AREA_CRYPTIC_CAVE] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_CRYPTIC_CAVE,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00144"),
    },
    [MAP_FRIEND_AREA_DRAGON_CAVE] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_DRAGON_CAVE,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00145"),
    },
    [MAP_FRIEND_AREA_BOULDER_CAVE] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_BOULDER_CAVE,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00146"),
    },
    [MAP_FRIEND_AREA_JUNGLE] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_JUNGLE,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00147"),
    },
    [MAP_FRIEND_AREA_DECREPIT_LAB] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_DECREPIT_LAB,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00148"),
    },
    [MAP_FRIEND_AREA_MT_DISCIPLINE] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_MT_DISCIPLINE,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00149"),
    },
    [MAP_FRIEND_AREA_THUNDER_MEADOW] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_THUNDER_MEADOW,
        .unk6 = 6,
        .text = _("__ground_amd_conversion_00150"),
    },
    [MAP_FRIEND_AREA_POWER_PLANT] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_POWER_PLANT,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00152"),
    },
    [MAP_FRIEND_AREA_CRATER] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_CRATER,
        .unk6 = 7,
        .text = _("__ground_amd_conversion_00153"),
    },
    [MAP_FRIEND_AREA_FURNACE_DESERT] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_FURNACE_DESERT,
        .unk6 = 14,
        .text = _("__ground_amd_conversion_00155"),
    },
    [MAP_FRIEND_AREA_AGED_CHAMBER_AN] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_AGED_CHAMBER_AN,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00156"),
    },
    [MAP_FRIEND_AREA_AGED_CHAMBER_O_EXCLAIM] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_AGED_CHAMBER_O_EXCLAIM,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00157"),
    },
    [MAP_FRIEND_AREA_ANCIENT_RELIC] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_ANCIENT_RELIC,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00158"),
    },
    [MAP_FRIEND_AREA_DARKNESS_RIDGE] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_DARKNESS_RIDGE,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00159"),
    },
    [MAP_FRIEND_AREA_FRIGID_CAVERN] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_FRIGID_CAVERN,
        .unk6 = 10,
        .text = _("__ground_amd_conversion_00160"),
    },
    [MAP_FRIEND_AREA_ICE_FLOE_BEACH] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_ICE_FLOE_BEACH,
        .unk6 = 12,
        .text = _("__ground_amd_conversion_00161"),
    },
    [MAP_FRIEND_AREA_VOLCANIC_PIT] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_VOLCANIC_PIT,
        .unk6 = 13,
        .text = _("__ground_amd_conversion_00162"),
    },
    [MAP_FRIEND_AREA_STRATOS_LOOKOUT] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_STRATOS_LOOKOUT,
        .unk6 = 14,
        .text = _("__ground_amd_conversion_00163"),
    },
    [MAP_FRIEND_AREA_RAVAGED_FIELD] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_RAVAGED_FIELD,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00164"),
    },
    [MAP_FRIEND_AREA_MAGNETIC_QUARRY] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_MAGNETIC_QUARRY,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00165"),
    },
    [MAP_FRIEND_AREA_LEGENDARY_ISLAND] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_LEGENDARY_ISLAND,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00166"),
    },
    [MAP_FRIEND_AREA_SOUTHERN_ISLAND] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_SOUTHERN_ISLAND,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00167"),
    },
    [MAP_FRIEND_AREA_ENCLOSED_ISLAND] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_ENCLOSED_ISLAND,
        .unk6 = 8,
        .text = _("__ground_amd_conversion_00168"),
    },
    [MAP_FRIEND_AREA_FINAL_ISLAND] = {
        .unk0 = 5,
        .groundPlaceId = GROUND_PLACE_FRIEND_AREAS,
        .mapFileTableId = MAP_FILE_ID_FRIEND_AREA_FINAL_ISLAND,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00170"),
    },
    [MAP_PERSONALITY_TEST_CYAN] = {
        .unk0 = 9,
        .groundPlaceId = GROUND_PLACE_DIRECTION,
        .mapFileTableId = MAP_FILE_ID_PERSONALITY_TEST_CYAN,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00171"),
    },
    [MAP_PERSONALITY_TEST_PURPLE] = {
        .unk0 = 9,
        .groundPlaceId = GROUND_PLACE_DIRECTION,
        .mapFileTableId = MAP_FILE_ID_PERSONALITY_TEST_PURPLE,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00172"),
    },
    [MAP_FUGITIVES_FISSURE] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_DIRECTION,
        .mapFileTableId = MAP_FILE_ID_FUGITIVES_FISSURE,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00173"),
    },
    [MAP_FUGITIVES_FIRE] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_DIRECTION,
        .mapFileTableId = MAP_FILE_ID_FUGITIVES_FIRE,
        .unk6 = 13,
        .text = _("__ground_amd_conversion_00174"),
    },
    [MAP_FUGITIVES_LAPIS_CAVE] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_DIRECTION,
        .mapFileTableId = MAP_FILE_ID_FUGITIVES_LAPIS_CAVE,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00175"),
    },
    [MAP_FUGITIVES_VOLCANO] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_DIRECTION,
        .mapFileTableId = MAP_FILE_ID_FUGITIVES_VOLCANO,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00176"),
    },
    [MAP_FUGITIVES_SNOW_ROAD] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_DIRECTION,
        .mapFileTableId = MAP_FILE_ID_FUGITIVES_SNOW_ROAD,
        .unk6 = 10,
        .text = _("__ground_amd_conversion_00177"),
    },
    [MAP_FUGITIVES_SNOW_FOREST] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_DIRECTION,
        .mapFileTableId = MAP_FILE_ID_FUGITIVES_SNOW_FOREST,
        .unk6 = 10,
        .text = _("__ground_amd_conversion_00178"),
    },
    [MAP_FUGITIVES_BLIZZARD_ROAD] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_DIRECTION,
        .mapFileTableId = MAP_FILE_ID_FUGITIVES_BLIZZARD_ROAD,
        .unk6 = 12,
        .text = _("__ground_amd_conversion_00179"),
    },
    [MAP_SUMMIT_SUNSET] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_HILL_OF_THE_ANCIENTS,
        .mapFileTableId = MAP_FILE_ID_SUMMIT_SUNSET,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00180"),
    },
    [MAP_SKY_TOWER] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_DIRECTION,
        .mapFileTableId = MAP_FILE_ID_SKY_TOWER,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00181"),
    },
    [MAP_COMET] = {
        .unk0 = 9,
        .groundPlaceId = GROUND_PLACE_DIRECTION,
        .mapFileTableId = MAP_FILE_ID_COMET,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00182"),
    },
    [MAP_NIGHTMARE] = {
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_DIRECTION,
        .mapFileTableId = MAP_FILE_ID_NIGHTMARE,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00183"),
    },
    [MAP_NIGHT_SKY_1] = {
        .unk0 = 9,
        .groundPlaceId = GROUND_PLACE_DIRECTION,
        .mapFileTableId = MAP_FILE_ID_NIGHT_SKY_1,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00184"),
    },
    [MAP_NIGHT_SKY_2] = {
        .unk0 = 4,
        .groundPlaceId = GROUND_PLACE_DIRECTION,
        .mapFileTableId = MAP_FILE_ID_NIGHT_SKY_2,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00185"),
    },
    [MAP_THE_END] = {
        .unk0 = 4,
        .groundPlaceId = GROUND_PLACE_DIRECTION,
        .mapFileTableId = MAP_FILE_ID_THE_END,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00186"),
    },
    [MAP_TINY_WOODS_ENTRY] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_TINY_WOODS,
        .mapFileTableId = MAP_FILE_ID_TINY_WOODS_ENTRY,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00187"),
    },
    [MAP_TINY_WOODS_END] = {
        .unk0 = 10,
        .groundPlaceId = GROUND_PLACE_TINY_WOODS,
        .mapFileTableId = MAP_FILE_ID_TINY_WOODS_END,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00188"),
    },
    [MAP_THUNDERWAVE_CAVE_ENTRY] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_THUNDERWAVE_CAVE,
        .mapFileTableId = MAP_FILE_ID_THUNDERWAVE_CAVE_ENTRY,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00189"),
    },
    [MAP_THUNDERWAVE_CAVE_END] = {
        .unk0 = 10,
        .groundPlaceId = GROUND_PLACE_DUNGEON,
        .mapFileTableId = MAP_FILE_ID_THUNDERWAVE_CAVE_END,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00190"),
    },
    [MAP_MT_STEEL_ENTRY] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_MT_STEEL,
        .mapFileTableId = MAP_FILE_ID_MT_STEEL_ENTRY,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00191"),
    },
    [MAP_MT_STEEL_END] = {
        .unk0 = 11,
        .groundPlaceId = GROUND_PLACE_DUNGEON,
        .mapFileTableId = MAP_FILE_ID_MT_STEEL_END,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00192"),
    },
    [MAP_SINISTER_WOODS_ENTRY] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SINISTER_WOODS,
        .mapFileTableId = MAP_FILE_ID_SINISTER_WOODS_ENTRY,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00193"),
    },
    [MAP_SINISTER_WOODS_END] = {
        .unk0 = 11,
        .groundPlaceId = GROUND_PLACE_DUNGEON,
        .mapFileTableId = MAP_FILE_ID_SINISTER_WOODS_END,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00194"),
    },
    [MAP_SILENT_CHASM_ENTRY] = {
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SILENT_CHASM,
        .mapFileTableId = MAP_FILE_ID_SILENT_CHASM_ENTRY,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00195"),
    },
    [MAP_SILENT_CHASM_END] = {
        .unk0 = 10,
        .groundPlaceId = GROUND_PLACE_DUNGEON,
        .mapFileTableId = MAP_FILE_ID_SILENT_CHASM_END,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00196"),
    },
    [MAP_MT_THUNDER_ENTRY] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_MT_THUNDER,
        .mapFileTableId = MAP_FILE_ID_MT_THUNDER_ENTRY,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00197"),
    },
    [MAP_MT_THUNDER_MID] = {
        .unk0 = 10,
        .groundPlaceId = GROUND_PLACE_MT_THUNDER_MID,
        .mapFileTableId = MAP_FILE_ID_MT_THUNDER_MID,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00198"),
    },
    [MAP_MT_THUNDER_END] = {
        .unk0 = 11,
        .groundPlaceId = GROUND_PLACE_DUNGEON,
        .mapFileTableId = MAP_FILE_ID_MT_THUNDER_END,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00199"),
    },
    [MAP_GREAT_CANYON_ENTRY] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_GREAT_CANYON,
        .mapFileTableId = MAP_FILE_ID_GREAT_CANYON_ENTRY,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00200"),
    },
    [MAP_HILL_OF_THE_ANCIENTS] = {
        .unk0 = 3,
        .groundPlaceId = GROUND_PLACE_HILL_OF_THE_ANCIENTS,
        .mapFileTableId = MAP_FILE_ID_HILL_OF_THE_ANCIENTS,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00201"),
    },
    [MAP_LAPIS_CAVE_ENTRY] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_LAPIS_CAVE,
        .mapFileTableId = MAP_FILE_ID_LAPIS_CAVE_ENTRY,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00202"),
    },
    [MAP_LAPIS_CAVE_END] = {
        .unk0 = 3,
        .groundPlaceId = GROUND_PLACE_LAPIS_CAVE_EXIT,
        .mapFileTableId = MAP_FILE_ID_LAPIS_CAVE_END,
        .unk6 = 9,
        .text = _("__ground_amd_conversion_00203"),
    },
    [MAP_MT_BLAZE_ENTRY] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_MT_BLAZE,
        .mapFileTableId = MAP_FILE_ID_MT_BLAZE_ENTRY,
        .unk6 = 13,
        .text = _("__ground_amd_conversion_00204"),
    },
    [MAP_MT_BLAZE_MID] = {
        .unk0 = 10,
        .groundPlaceId = GROUND_PLACE_MT_BLAZE_MID,
        .mapFileTableId = MAP_FILE_ID_MT_BLAZE_MID,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00205"),
    },
    [MAP_MT_BLAZE_END] = {
        .unk0 = 11,
        .groundPlaceId = GROUND_PLACE_DUNGEON,
        .mapFileTableId = MAP_FILE_ID_MT_BLAZE_END,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00206"),
    },
    [MAP_FROSTY_FOREST_ENTRY] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_FROSTY_FOREST,
        .mapFileTableId = MAP_FILE_ID_FROSTY_FOREST_ENTRY,
        .unk6 = 10,
        .text = _("__ground_amd_conversion_00207"),
    },
    [MAP_FROSTY_FOREST_MID] = {
        .unk0 = 10,
        .groundPlaceId = GROUND_PLACE_FROSTY_CLEARING,
        .mapFileTableId = MAP_FILE_ID_FROSTY_FOREST_MID,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00208"),
    },
    [MAP_FROSTY_FOREST_END] = {
        .unk0 = 11,
        .groundPlaceId = GROUND_PLACE_DUNGEON,
        .mapFileTableId = MAP_FILE_ID_FROSTY_FOREST_END,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00209"),
    },
    [MAP_MT_FREEZE_ENTRY] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_MT_FREEZE,
        .mapFileTableId = MAP_FILE_ID_MT_FREEZE_ENTRY,
        .unk6 = 10,
        .text = _("__ground_amd_conversion_00210"),
    },
    [MAP_MT_FREEZE_MID] = {
        .unk0 = 10,
        .groundPlaceId = GROUND_PLACE_MT_FREEZE_MID,
        .mapFileTableId = MAP_FILE_ID_MT_FREEZE_MID,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00211"),
    },
    [MAP_MT_FREEZE_END] = {
        .unk0 = 11,
        .groundPlaceId = GROUND_PLACE_DUNGEON,
        .mapFileTableId = MAP_FILE_ID_MT_FREEZE_END,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00212"),
    },
    [MAP_MAGMA_CAVERN_ENTRY] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_MAGMA_CAVERN,
        .mapFileTableId = MAP_FILE_ID_MAGMA_CAVERN_ENTRY,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00213"),
    },
    [MAP_MAGMA_CAVERN_MID] = {
        .unk0 = 10,
        .groundPlaceId = GROUND_PLACE_MAGMA_CAVERN_MID,
        .mapFileTableId = MAP_FILE_ID_MAGMA_CAVERN_MID,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00214"),
    },
    [MAP_MAGMA_CAVERN_END] = {
        .unk0 = 11,
        .groundPlaceId = GROUND_PLACE_DUNGEON,
        .mapFileTableId = MAP_FILE_ID_MAGMA_CAVERN_END,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00215"),
    },
    [MAP_SKY_TOWER_ENTRY] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SKY_TOWER,
        .mapFileTableId = MAP_FILE_ID_SKY_TOWER_ENTRY,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00216"),
    },
    [MAP_SKY_TOWER_MID] = {
        .unk0 = 10,
        .groundPlaceId = GROUND_PLACE_SKY_TOWER_MID,
        .mapFileTableId = MAP_FILE_ID_SKY_TOWER_MID,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00217"),
    },
    [MAP_SKY_TOWER_END] = {
        .unk0 = 11,
        .groundPlaceId = GROUND_PLACE_DUNGEON,
        .mapFileTableId = MAP_FILE_ID_SKY_TOWER_END,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00218"),
    },
    [MAP_D14] = {
        .unk0 = 11,
        .groundPlaceId = GROUND_PLACE_DUNGEON,
        .mapFileTableId = MAP_FILE_ID_D14,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00219"),
    },
    [MAP_D15] = {
        .unk0 = 11,
        .groundPlaceId = GROUND_PLACE_DUNGEON,
        .mapFileTableId = MAP_FILE_ID_D15,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00220"),
    },
    [MAP_D16] = {
        .unk0 = 10,
        .groundPlaceId = GROUND_PLACE_DUNGEON,
        .mapFileTableId = MAP_FILE_ID_D16,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00221"),
    },
    [MAP_D17] = {
        .unk0 = 10,
        .groundPlaceId = GROUND_PLACE_DUNGEON,
        .mapFileTableId = MAP_FILE_ID_D17,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00222"),
    },
    [MAP_D18] = {
        .unk0 = 10,
        .groundPlaceId = GROUND_PLACE_DUNGEON,
        .mapFileTableId = MAP_FILE_ID_D18,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00223"),
    },
    [MAP_D19] = {
        .unk0 = 11,
        .groundPlaceId = GROUND_PLACE_DUNGEON,
        .mapFileTableId = MAP_FILE_ID_D19,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00224"),
    },
    [MAP_D20] = {
        .unk0 = 10,
        .groundPlaceId = GROUND_PLACE_WESTERN_CAVE,
        .mapFileTableId = MAP_FILE_ID_D20,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00225"),
    },
    [MAP_D21] = {
        .unk0 = 11,
        .groundPlaceId = GROUND_PLACE_DUNGEON,
        .mapFileTableId = MAP_FILE_ID_D21,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00226"),
    },
    [MAP_D22] = {
        .unk0 = 3,
        .groundPlaceId = GROUND_PLACE_DUNGEON,
        .mapFileTableId = MAP_FILE_ID_D22,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00227"),
    },
    [MAP_D23] = {
        .unk0 = 10,
        .groundPlaceId = GROUND_PLACE_DUNGEON,
        .mapFileTableId = MAP_FILE_ID_D23,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00228"),
    },
    [MAP_D24_1] = {
        .unk0 = 3,
        .groundPlaceId = GROUND_PLACE_DUNGEON,
        .mapFileTableId = MAP_FILE_ID_D24_1,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00229"),
    },
    [MAP_D24_2] = {
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_DUNGEON,
        .mapFileTableId = MAP_FILE_ID_D24_2,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00230"),
    },
    [MAP_D25] = {
        .unk0 = 10,
        .groundPlaceId = GROUND_PLACE_DUNGEON,
        .mapFileTableId = MAP_FILE_ID_D25,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00231"),
    },
    [MAP_PERSONALITY_TEST_MULTICOLOR] = {
        .unk0 = 9,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_PERSONALITY_TEST_MULTICOLOR,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00232"),
    },
    [MAP_TITLE_SCREEN] = {
        .unk0 = 9,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_TITLE_SCREEN,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00233"),
    },
    [MAP_INTRO] = {
        .unk0 = 4,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_INTRO,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00235"),
    },
    [MAP_LOGO_POKEMON_COMPANY] = {
        .unk0 = 4,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_LOGO_POKEMON_COMPANY,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00237"),
    },
    [MAP_LOGO_WARNING] = {
        .unk0 = 4,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_LOGO_WARNING,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00239"),
    },
    [MAP_TEAM_BASE_WALL_MAP] = {
        .unk0 = 4,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_TEAM_BASE_WALL_MAP,
        .unk6 = -1,
        .text = _("__ground_amd_conversion_00240"),
    },
    [MAP_SPINDA_CAFE] = {
        /* unk0=6: dual BG layers; sprites sit between BG2 (bars) and BG3 (room) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SPINDA_CAFE,
        .mapFileTableId = MAP_FILE_ID_SPINDA_CAFE,
        .unk6 = -1,
        .text = _("Spinda's Café"),
    },
#ifdef SKY_STORY
    [MAP_SKY_STORM_SEA] = {
        /* unk0 6: dual BG layers (EoS upper layer in front of sprites) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_STORM_SEA,
        .unk6 = -1,
        .text = _("Stormy Sea"),
    },
    [MAP_SKY_GUILD_DUSK] = {
        /* unk0 6: dual BG layers (EoS upper layer in front of sprites) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_DUSK,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_BEACH_DUSK] = {
        /* unk0 6: dual BG layers (EoS upper layer in front of sprites) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_BEACH_DUSK,
        .unk6 = -1,
        .text = _("Beach"),
    },
    [MAP_SKY_KRABBY_BUBBLES] = {
        /* unk0 6: dual BG layers (EoS upper layer in front of sprites) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_KRABBY_BUBBLES,
        .unk6 = -1,
        .text = _("Beach"),
    },
    [MAP_SKY_KRABBY_SUNSET] = {
        /* unk0 6: dual BG layers (EoS upper layer in front of sprites) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_KRABBY_SUNSET,
        .unk6 = -1,
        .text = _("Beach"),
    },
    [MAP_SKY_BEACH_CAVE_PIT] = {
        /* unk0 1: single BG layer */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_BEACH_CAVE_PIT,
        .unk6 = -1,
        .text = _("Beach Cave Pit"),
    },
    [MAP_SKY_BEACH_DAY] = {
        /* unk0 6: dual BG layers (EoS upper layer in front of sprites) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_BEACH_DAY,
        .unk6 = -1,
        .text = _("Beach"),
    },
    [MAP_SKY_SHARPEDO_BLUFF] = {
        /* unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_SHARPEDO_BLUFF,
        .unk6 = -1,
        .text = _("Sharpedo Bluff"),
    },
    [MAP_SKY_GUILD_CREW_HALL] = {
        /* unk0 1: single BG layer */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_CREW_HALL,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_SUNFLORA_ROOM] = {
        /* unk0 1: single BG layer */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_SUNFLORA_ROOM,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_SUNFLORA_ROOM_CH13] = {
        /* MAP_SKY_GUILD_SUNFLORA_ROOM's files; a map id of its own so that SELECT_MAP
         * selects chapter 13's station (gs195) */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_SUNFLORA_ROOM,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_BIDOOF_ROOM] = {
        /* unk0 1: single BG layer */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_BIDOOF_ROOM,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_CROSS_SECTION] = {
        /* unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_CROSS_SECTION,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_B2F_CH4] = {
        /* MAP_SKY_GUILD_B2F's files; a map id of its own so that SELECT_MAP
         * selects chapter 4's station (gs182) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_B2F,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_DUSK_CH4] = {
        /* MAP_SKY_GUILD_DUSK's files; a map id of its own so that SELECT_MAP
         * selects chapter 4's station (gs182) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_DUSK,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_MESS_HALL_CH4] = {
        /* MAP_SKY_GUILD_MESS_HALL's files; a map id of its own so that SELECT_MAP
         * selects chapter 4's station (gs182) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_MESS_HALL,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_CREW_ROOM_CH4] = {
        /* MAP_SKY_GUILD_CREW_ROOM's files; a map id of its own so that SELECT_MAP
         * selects chapter 4's station (gs182) */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_CREW_ROOM,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH4] = {
        /* MAP_SKY_GUILD_CREW_ROOM_NIGHT's files; a map id of its own so that SELECT_MAP
         * selects chapter 4's station (gs182) */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_CREW_ROOM_NIGHT,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_WATERFALL] = {
        /* EoS D04P11A: the waterfall, outside; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_WATERFALL,
        .unk6 = -1,
        .text = _("Waterfall Cave"),
    },
    [MAP_SKY_WATERFALL_CAVE] = {
        /* EoS D04P12A: the cave behind the waterfall; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_WATERFALL_CAVE,
        .unk6 = -1,
        .text = _("Waterfall Cave"),
    },
    [MAP_SKY_WATERFALL_CAVE_DEPTHS] = {
        /* EoS D04P31A: the cave's depths, its pool; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_WATERFALL_CAVE_DEPTHS,
        .unk6 = -1,
        .text = _("Waterfall Cave"),
    },
    [MAP_SKY_HOT_SPRING] = {
        /* EoS P02P01A: the Hot Spring; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_HOT_SPRING,
        .unk6 = -1,
        .text = _("Hot Spring"),
    },
    [MAP_SKY_WATERFALL_VISION] = {
        /* EoS V05P01A: the vision at the waterfall (grey); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_WATERFALL_VISION,
        .unk6 = -1,
        .text = _("Waterfall Cave"),
    },
    [MAP_SKY_WATERFALL_VISION_2] = {
        /* EoS V05P02A: the vision's leaves (grey); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_WATERFALL_VISION_2,
        .unk6 = -1,
        .text = _("Waterfall Cave"),
    },
    [MAP_SKY_HOT_SPRING_SKY] = {
        /* EoS V05P03A: the sky over the Hot Spring; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_HOT_SPRING_SKY,
        .unk6 = -1,
        .text = _("Hot Spring"),
    },
    [MAP_SKY_MAROWAK_DOJO] = {
        /* EoS T01P03A: Marowak Dojo, the hall; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_MAROWAK_DOJO,
        .unk6 = -1,
        .text = _("Marowak Dojo"),
    },
    [MAP_SKY_APPLE_WOODS] = {
        /* EoS D05P11A: Apple Woods, the entrance; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_APPLE_WOODS,
        .unk6 = -1,
        .text = _("Apple Woods"),
    },
    [MAP_SKY_APPLE_WOODS_DEPTHS] = {
        /* EoS D05P31A: Apple Woods, the Perfect Apple tree; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_APPLE_WOODS_DEPTHS,
        .unk6 = -1,
        .text = _("Apple Woods"),
    },
    [MAP_SKY_CRAGGY_COAST] = {
        /* EoS D06P11A: Craggy Coast, the expedition's way in; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_CRAGGY_COAST,
        .unk6 = -1,
        .text = _("Craggy Coast"),
    },
    [MAP_SKY_MT_HORN] = {
        /* EoS D07P11A: Mt. Horn, the expedition's way in; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_MT_HORN,
        .unk6 = -1,
        .text = _("Mt. Horn"),
    },
    [MAP_SKY_BASE_CAMP] = {
        /* EoS D08P11A: the expedition's base camp; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_BASE_CAMP,
        .unk6 = -1,
        .text = _("Base Camp"),
    },
    [MAP_SKY_FOGGY_FOREST_END] = {
        /* EoS P03P01A: beyond Foggy Forest (P03P01A, P03P02A); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_FOGGY_FOREST_END,
        .unk6 = -1,
        .text = _("Foggy Forest"),
    },
    [MAP_SKY_FOGBOUND_LAKE_VIEW] = {
        /* EoS V09P04A: Fogbound Lake from afar; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_FOGBOUND_LAKE_VIEW,
        .unk6 = -1,
        .text = _("Fogbound Lake"),
    },
    [MAP_SKY_STEAM_CAVE] = {
        /* EoS D09P11A: Steam Cave, the way in; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_STEAM_CAVE,
        .unk6 = -1,
        .text = _("Steam Cave"),
    },
    [MAP_SKY_UPPER_STEAM_CAVE] = {
        /* EoS D10P21A: Upper Steam Cave, the rest stop; unk0 6: dual BG layers */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_UPPER_STEAM_CAVE,
        .unk6 = -1,
        .text = _("Upper Steam Cave"),
    },
    [MAP_SKY_STEAM_CAVE_PEAK] = {
        /* EoS D10P41A: Steam Cave's peak (Groudon); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_STEAM_CAVE_PEAK,
        .unk6 = -1,
        .text = _("Steam Cave Peak"),
    },
    [MAP_SKY_FOGBOUND_LAKE] = {
        /* EoS P04P01C: Fogbound Lake; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_FOGBOUND_LAKE,
        .unk6 = -1,
        .text = _("Fogbound Lake"),
    },
    [MAP_SKY_FOGBOUND_LAKE_GEYSERS] = {
        /* EoS V10P01C: Fogbound Lake, the geysers; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_FOGBOUND_LAKE_GEYSERS,
        .unk6 = -1,
        .text = _("Fogbound Lake"),
    },
    [MAP_SKY_FOGBOUND_LAKE_TIME_GEAR] = {
        /* EoS V10P03C: Fogbound Lake, the Time Gear; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_FOGBOUND_LAKE_TIME_GEAR,
        .unk6 = -1,
        .text = _("Fogbound Lake"),
    },
    [MAP_SKY_GUILD_ENTRANCE_NIGHT] = {
        /* EoS G01P01C: Wigglytuff's Guild, the gate at night; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_ENTRANCE_NIGHT,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_AMP_PLAINS] = {
        /* EoS D11P11A: Amp Plains, the way in; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_AMP_PLAINS,
        .unk6 = -1,
        .text = _("Amp Plains"),
    },
    [MAP_SKY_FAR_AMP_PLAINS] = {
        /* EoS D12P21A: Far Amp Plains, the rest stop */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_FAR_AMP_PLAINS,
        .unk6 = -1,
        .text = _("Far Amp Plains"),
    },
    [MAP_SKY_AMP_CLEARING] = {
        /* EoS D12P41A: Amp Clearing (Manectric) */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_AMP_CLEARING,
        .unk6 = -1,
        .text = _("Amp Clearing"),
    },
    [MAP_SKY_NORTHERN_DESERT] = {
        /* EoS D13P11A: Northern Desert, the way in; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_NORTHERN_DESERT,
        .unk6 = -1,
        .text = _("Northern Desert"),
    },
    [MAP_SKY_QUICKSAND_CAVE_WAY_IN] = {
        /* EoS D14P11A: Northern Desert's end, Quicksand Cave's way in; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_QUICKSAND_CAVE_WAY_IN,
        .unk6 = -1,
        .text = _("Northern Desert"),
    },
    [MAP_SKY_WORLD_MAP_2] = {
        /* EoS S01P01A: the world map, EoS's level 2 (Fogbound Lake's clouds gone); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_WORLD_MAP_2,
        .unk6 = -1,
        .text = _("Treasure Town"),
    },
    [MAP_SKY_WORLD_MAP_3] = {
        /* EoS S01P01A: the world map, EoS's level 3 (Northern Desert's clouds gone); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_WORLD_MAP_3,
        .unk6 = -1,
        .text = _("Treasure Town"),
    },
    [MAP_SKY_WORLD_MAP_4] = {
        /* EoS S01P01A: the world map, EoS's level 4 (Quicksand Cave's clouds gone); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_WORLD_MAP_4,
        .unk6 = -1,
        .text = _("Treasure Town"),
    },
    [MAP_SKY_QUICKSAND_CAVE] = {
        /* EoS D14P12A: Quicksand Cave, the way in; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_QUICKSAND_CAVE,
        .unk6 = -1,
        .text = _("Quicksand Cave"),
    },
    [MAP_SKY_UNDERGROUND_LAKE] = {
        /* EoS D15P41A: Underground Lake (Mesprit) */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_UNDERGROUND_LAKE,
        .unk6 = -1,
        .text = _("Underground Lake"),
    },
    [MAP_SKY_UNDERGROUND_LAKE_VIEW] = {
        /* EoS V14P03A: Underground Lake, a view (m14a0802); its upper layer only
         * (opaque everywhere: --upper-only), one BG layer */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_UNDERGROUND_LAKE_VIEW,
        .unk6 = -1,
        .text = _("Underground Lake"),
    },
    [MAP_SKY_UNDERGROUND_LAKE_VIEW_2] = {
        /* EoS V14P04A: Underground Lake, a view (m14a0803); its upper layer only
         * (opaque everywhere: --upper-only), one BG layer */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_UNDERGROUND_LAKE_VIEW_2,
        .unk6 = -1,
        .text = _("Underground Lake"),
    },
    [MAP_SKY_CRYSTAL_CAVE] = {
        /* EoS D16P11A: Crystal Cave's way in (m15a0101); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_CRYSTAL_CAVE,
        .unk6 = -1,
        .text = _("Crystal Cave"),
    },
    [MAP_SKY_CRYSTAL_CAVE_CH13] = {
        /* MAP_SKY_CRYSTAL_CAVE's files; a map id of its own so that SELECT_MAP
         * selects chapter 13's station (gs195) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_CRYSTAL_CAVE,
        .unk6 = -1,
        .text = _("Crystal Cave"),
    },
    [MAP_SKY_CRYSTAL_CAVE_DEPTHS] = {
        /* EoS D16P31A: the crystals' room (m15a0401); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_CRYSTAL_CAVE_DEPTHS,
        .unk6 = -1,
        .text = _("Crystal Cave"),
    },
    [MAP_SKY_CRYSTAL_CROSSING] = {
        /* EoS D17P11A: Crystal Crossing's way in (m15b0603); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_CRYSTAL_CROSSING,
        .unk6 = -1,
        .text = _("Crystal Crossing"),
    },
    [MAP_SKY_CRYSTAL_LAKE_PATH] = {
        /* EoS D17P31A: the way to Crystal Lake (m15b0901); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_CRYSTAL_LAKE_PATH,
        .unk6 = -1,
        .text = _("Crystal Lake"),
    },
    [MAP_SKY_CRYSTAL_LAKE_PATH_2] = {
        /* EoS D17P32A: the way to Crystal Lake (m15b0903); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_CRYSTAL_LAKE_PATH_2,
        .unk6 = -1,
        .text = _("Crystal Lake"),
    },
    [MAP_SKY_CRYSTAL_LAKE_PATH_3] = {
        /* EoS D17P33A: the way to Crystal Lake (m15b0907); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_CRYSTAL_LAKE_PATH_3,
        .unk6 = -1,
        .text = _("Crystal Lake"),
    },
    [MAP_SKY_CRYSTAL_LAKE_PATH_4] = {
        /* EoS D17P34A: the way to Crystal Lake (m15b0904); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_CRYSTAL_LAKE_PATH_4,
        .unk6 = -1,
        .text = _("Crystal Lake"),
    },
    [MAP_SKY_CRYSTAL_LAKE] = {
        /* EoS D17P45A: Crystal Lake (m15b0909) */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_CRYSTAL_LAKE,
        .unk6 = -1,
        .text = _("Crystal Lake"),
    },
    [MAP_SKY_CROSSROADS_CAFE] = {
        /* MAP_SKY_CROSSROADS_OPEN's files; a map id of its own so that SELECT_MAP
         * selects Spinda's Café's story station (gs194) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_CROSSROADS_OPEN,
        .unk6 = -1,
        .text = _("Crossroads"),
    },
    [MAP_SKY_SPINDA_CAFE_EV] = {
        /* MAP_SKY_SPINDA_CAFE's files; a map id of its own so that SELECT_MAP
         * selects Spinda's Café's story station (gs194) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_SPINDA_CAFE,
        .unk6 = -1,
        .text = _("Spinda's Café"),
    },
    [MAP_SKY_CROSSROADS_OPEN] = {
        /* EoS P01P03A: the crossroads with Spinda's Café open (its stairs and sign); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_CROSSROADS_OPEN,
        .unk6 = -1,
        .text = _("Crossroads"),
    },
    [MAP_SKY_CRYSTAL_CAVE_VIEW] = {
        /* EoS V15P01A: Crystal Cave, a view (m15a0602); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_CRYSTAL_CAVE_VIEW,
        .unk6 = -1,
        .text = _("Crystal Cave"),
    },
    [MAP_SKY_CRYSTAL_LAKE_VIEW] = {
        /* EoS V15P02A: Crystal Lake, a view (m15b0902); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_CRYSTAL_LAKE_VIEW,
        .unk6 = -1,
        .text = _("Crystal Lake"),
    },
    [MAP_SKY_WORLD_MAP_5] = {
        /* EoS S01P01A: the world map, EoS's level 5 (Crystal Crossing's clouds gone); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_WORLD_MAP_5,
        .unk6 = -1,
        .text = _("Treasure Town"),
    },
    [MAP_SKY_SPINDA_CAFE] = {
        /* EoS P01P04A: Spinda's Café; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_SPINDA_CAFE,
        .unk6 = -1,
        .text = _("Spinda's Café"),
    },
    [MAP_SKY_CAPTURE_VIEW] = {
        /* EoS V16P02A: the capture's sky (m16a0702); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_CAPTURE_VIEW,
        .unk6 = -1,
        .text = _("Treasure Town"),
    },
    [MAP_SKY_BRINE_CAVE_WAY_IN] = {
        /* EoS D24P11A: chapter 16's D24P11A; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_BRINE_CAVE_WAY_IN,
        .unk6 = -1,
        .text = _("Treeshroud Forest"),
    },
    [MAP_SKY_BRINE_CAVE_DEPTHS] = {
        /* EoS D24P31B: chapter 16's D24P31B; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_BRINE_CAVE_DEPTHS,
        .unk6 = -1,
        .text = _("Treeshroud Forest"),
    },
    [MAP_SKY_SHARPEDO_BLUFF_DUSK] = {
        /* EoS H01P99D: chapter 16's H01P99D; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_SHARPEDO_BLUFF_DUSK,
        .unk6 = -1,
        .text = _("Sharpedo Bluff"),
    },
    [MAP_SKY_SHARPEDO_BLUFF_NIGHT] = {
        /* EoS H01P99E: chapter 16's H01P99E; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_SHARPEDO_BLUFF_NIGHT,
        .unk6 = -1,
        .text = _("Sharpedo Bluff"),
    },
    [MAP_SKY_BLUFF_INSIDE] = {
        /* EoS H02P99A: chapter 16's H02P99A; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_BLUFF_INSIDE,
        .unk6 = -1,
        .text = _("Sharpedo Bluff"),
    },
    [MAP_SKY_BLUFF_INSIDE_NIGHT] = {
        /* EoS H02P99C: chapter 16's H02P99C; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_BLUFF_INSIDE_NIGHT,
        .unk6 = -1,
        .text = _("Sharpedo Bluff"),
    },
    [MAP_SKY_HOT_SPRING_CH16] = {
        /* EoS P26P01A: chapter 16's P26P01A; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_HOT_SPRING_CH16,
        .unk6 = -1,
        .text = _("Time Gear"),
    },
    [MAP_SKY_BEACH_SKY_CH16] = {
        /* EoS V01P03A: chapter 16's V01P03A; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_BEACH_SKY_CH16,
        .unk6 = -1,
        .text = _("Beach"),
    },
    [MAP_SKY_GUILD_VIEW_CH16] = {
        /* EoS V02P06A: chapter 16's V02P06A; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_VIEW_CH16,
        .unk6 = -1,
        .text = _("Guild"),
    },
    [MAP_SKY_BRINE_VIEW] = {
        /* EoS V03P06B: chapter 16's V03P06B; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_BRINE_VIEW,
        .unk6 = -1,
        .text = _("Brine Cave"),
    },
    [MAP_SKY_BLUFF_VIEW_CH16] = {
        /* EoS V21P01A: chapter 16's V21P01A; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_BLUFF_VIEW_CH16,
        .unk6 = -1,
        .text = _("Sharpedo Bluff"),
    },
    [MAP_SKY_BLUFF_VIEW_2] = {
        /* EoS V21P02A: chapter 16's V21P02A; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_BLUFF_VIEW_2,
        .unk6 = -1,
        .text = _("Sharpedo Bluff"),
    },
    [MAP_SKY_BLUFF_VIEW_3] = {
        /* EoS V21P02B: chapter 16's V21P02B; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_BLUFF_VIEW_3,
        .unk6 = -1,
        .text = _("Sharpedo Bluff"),
    },
    [MAP_SKY_FUTURE_VIEW] = {
        /* EoS V17P03A: the dark future (m16a0103); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_FUTURE_VIEW,
        .unk6 = -1,
        .text = _("???"),
    },
    [MAP_SKY_FUTURE_CLIFFS] = {
        /* EoS V17P02A: the paralyzed future, a pan (m17a0102); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_FUTURE_CLIFFS,
        .unk6 = -1,
        .text = _("???"),
    },
    [MAP_SKY_FUTURE_THRONE] = {
        /* EoS P05P01A: Primal Dialga's hall (m17a0103); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_FUTURE_THRONE,
        .unk6 = -1,
        .text = _("???"),
    },
    [MAP_SKY_FUTURE_JAIL] = {
        /* EoS P05P02A: the jail (m17a0104); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_FUTURE_JAIL,
        .unk6 = -1,
        .text = _("Jail Cell"),
    },
    [MAP_SKY_FUTURE_JAIL_OPEN] = {
        /* EoS P05P02A2: the jail, its doors open (m17a0201); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_FUTURE_JAIL_OPEN,
        .unk6 = -1,
        .text = _("Jail Cell"),
    },
    [MAP_SKY_STOCKADE] = {
        /* EoS P05P03A: the stockade in the dark, then lit (m17a0302); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_STOCKADE,
        .unk6 = -1,
        .text = _("Stockade"),
    },
    [MAP_SKY_STOCKADE_EXIT] = {
        /* EoS P05P04A: outside the stockade (m17a0401); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_STOCKADE_EXIT,
        .unk6 = -1,
        .text = _("???"),
    },
    [MAP_SKY_CHASM_CAVE_WAY_IN] = {
        /* EoS D18P11A: Chasm Cave's way in (m17a0501); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_CHASM_CAVE_WAY_IN,
        .unk6 = -1,
        .text = _("Chasm Cave"),
    },
    [MAP_SKY_DARK_HILL_WAY_IN] = {
        /* EoS D19P11A: the way up to Dark Hill; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_DARK_HILL_WAY_IN,
        .unk6 = -1,
        .text = _("Dark Hill"),
    },
    [MAP_SKY_SEALED_RUIN_WAY_IN] = {
        /* EoS D20P11A: the Sealed Ruin's way in; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_SEALED_RUIN_WAY_IN,
        .unk6 = -1,
        .text = _("Sealed Ruin"),
    },
    [MAP_SKY_SEALED_RUIN_HALL] = {
        /* EoS D21P21A: the Sealed Ruin's hall */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_SEALED_RUIN_HALL,
        .unk6 = -1,
        .text = _("Sealed Ruin"),
    },
    [MAP_SKY_SEALED_RUIN_PIT] = {
        /* EoS D21P41A: the Sealed Ruin's pit */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_SEALED_RUIN_PIT,
        .unk6 = -1,
        .text = _("Sealed Ruin Pit"),
    },
    [MAP_SKY_FUTURE_CAPTIVES] = {
        /* EoS P06P01A: the captured future; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_FUTURE_CAPTIVES,
        .unk6 = -1,
        .text = _("Future"),
    },
    [MAP_SKY_FUTURE_HIDEOUT] = {
        /* EoS P07P01A: among the rocks, out of the Sableye's sight (m18b1401); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_FUTURE_HIDEOUT,
        .unk6 = -1,
        .text = _("???"),
    },
    [MAP_SKY_DUSK_FOREST_WAY_IN] = {
        /* EoS D22P11A: Dusk Forest's way in (m19a0201); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_DUSK_FOREST_WAY_IN,
        .unk6 = -1,
        .text = _("Dusk Forest"),
    },
    [MAP_SKY_DUSK_FOREST_CLEARING] = {
        /* EoS P08P01A: past Dusk Forest: Celebi (m19a0601); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_DUSK_FOREST_CLEARING,
        .unk6 = -1,
        .text = _("Dusk Forest"),
    },
    [MAP_SKY_DEEP_DUSK_FOREST_WAY_IN] = {
        /* EoS D23P11A: Deep Dusk Forest's way in (m19b0701); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_DEEP_DUSK_FOREST_WAY_IN,
        .unk6 = -1,
        .text = _("Deep Dusk Forest"),
    },
    [MAP_SKY_PASSAGE_OF_TIME] = {
        /* EoS P09P01A: the Passage of Time (m19b1001); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_PASSAGE_OF_TIME,
        .unk6 = -1,
        .text = _("???"),
    },
    [MAP_SKY_DIALGA_EYES] = {
        /* EoS V19P01A: two red eyes in the dark (m19b1001: EoS's top screen); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_DIALGA_EYES,
        .unk6 = -1,
        .text = _("???"),
    },
    [MAP_SKY_DIALGA_CLIFF] = {
        /* EoS V19P02A: Primal Dialga's cliff (m19b1001: EoS's top screen) */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_DIALGA_CLIFF,
        .unk6 = -1,
        .text = _("???"),
    },
    [MAP_SKY_DIALGA_BLAST] = {
        /* EoS V19P03A: Primal Dialga's cliff and its blast (m19b1007: EoS's top screen); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_DIALGA_BLAST,
        .unk6 = -1,
        .text = _("???"),
    },
    [MAP_SKY_DIALGA_FAN] = {
        /* EoS V19P04A: Primal Dialga's fan opens (m19b1007: EoS's top screen); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_DIALGA_FAN,
        .unk6 = -1,
        .text = _("???"),
    },
    [MAP_SKY_DIALGA_CHARGE] = {
        /* EoS V19P05A: Primal Dialga's charge (m19b1007: EoS's top screen); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_DIALGA_CHARGE,
        .unk6 = -1,
        .text = _("???"),
    },
    [MAP_SKY_TIME_BREAKS] = {
        /* EoS V19P06A: the screen cracks (m19b1008) */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_TIME_BREAKS,
        .unk6 = -1,
        .text = _("???"),
    },
    [MAP_SKY_WORLD_MAP] = {
        /* EoS S01P01A: the world map (Chatot's map); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_WORLD_MAP,
        .unk6 = -1,
        .text = _("Treasure Town"),
    },
    [MAP_SKY_THAT_SHAPE] = {
        /* EoS S02P01A: "That shape...": the red backdrop; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_THAT_SHAPE,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_MOONLIT_SEA] = {
        /* EoS V22P03A: The sea under the moon (chapter 18); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_MOONLIT_SEA,
        .unk6 = -1,
        .text = _("Moonlit sea"),
    },
    [MAP_SKY_SHORE_NIGHT] = {
        /* EoS P10P01A: The shore at night (chapter 18); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_SHORE_NIGHT,
        .unk6 = -1,
        .text = _("Shore at night"),
    },
    [MAP_SKY_BRINE_PATTERN] = {
        /* EoS V23P01A: Chapter 18: v23p01a; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_BRINE_PATTERN,
        .unk6 = -1,
        .text = _("Brine Cave"),
    },
    [MAP_SKY_BRINE_ALTAR] = {
        /* EoS V23P04A: Chapter 18: v23p04a; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_BRINE_ALTAR,
        .unk6 = -1,
        .text = _("Brine Cave"),
    },
    [MAP_SKY_BRINE_CAVE_MOUTH] = {
        /* EoS D25P11A: Chapter 18: d25p11a; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_BRINE_CAVE_MOUTH,
        .unk6 = -1,
        .text = _("Brine Cave"),
    },
    [MAP_SKY_LOWER_BRINE_STOP] = {
        /* EoS D26P21A: Chapter 18: d26p21a; unk0 1: one BG layer */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_LOWER_BRINE_STOP,
        .unk6 = -1,
        .text = _("Brine Cave"),
    },
    [MAP_SKY_BRINE_PIT_WAY] = {
        /* EoS D26P31A: Chapter 18: d26p31a; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_BRINE_PIT_WAY,
        .unk6 = -1,
        .text = _("Brine Cave"),
    },
    [MAP_SKY_BRINE_PIT_ARENA] = {
        /* EoS D26P43A: Chapter 18: d26p43a; unk0 6: dual BG layers (14 palettes) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_BRINE_PIT_ARENA,
        .unk6 = -1,
        .text = _("Brine Cave"),
    },
    [MAP_SKY_LAPRAS_SHORE] = {
        /* EoS P11P01A: Chapter 18: p11p01a; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_LAPRAS_SHORE,
        .unk6 = -1,
        .text = _("Brine Cave"),
    },
    [MAP_SKY_NIGHT_SEA_CH19] = {
        /* EoS V24P01A: chapter 19; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_NIGHT_SEA_CH19,
        .unk6 = -1,
        .text = _("MAP_SKY_NIGHT_SEA_CH19"),
    },
    [MAP_SKY_DAY_SEA_CH19] = {
        /* EoS V24P02A: chapter 19; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_DAY_SEA_CH19,
        .unk6 = -1,
        .text = _("MAP_SKY_DAY_SEA_CH19"),
    },
    [MAP_SKY_LAPRAS_SIDE_CH19] = {
        /* EoS V24P03A: chapter 19; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_LAPRAS_SIDE_CH19,
        .unk6 = -1,
        .text = _("MAP_SKY_LAPRAS_SIDE_CH19"),
    },
    [MAP_SKY_CALM_SEA_CH19] = {
        /* EoS V24P04A: chapter 19; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_CALM_SEA_CH19,
        .unk6 = -1,
        .text = _("MAP_SKY_CALM_SEA_CH19"),
    },
    [MAP_SKY_HIDDEN_LAND_FAR_CH19] = {
        /* EoS V24P05A: chapter 19; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_HIDDEN_LAND_FAR_CH19,
        .unk6 = -1,
        .text = _("MAP_SKY_HIDDEN_LAND_FAR_CH19"),
    },
    [MAP_SKY_HIDDEN_LAND_CLIFF_CH19] = {
        /* EoS V24P06A: chapter 19; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_HIDDEN_LAND_CLIFF_CH19,
        .unk6 = -1,
        .text = _("MAP_SKY_HIDDEN_LAND_CLIFF_CH19"),
    },
    [MAP_SKY_SEA_HORIZON_CH19] = {
        /* EoS V24P09A: chapter 19; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_SEA_HORIZON_CH19,
        .unk6 = -1,
        .text = _("MAP_SKY_SEA_HORIZON_CH19"),
    },
    [MAP_SKY_HIDDEN_LAND] = {
        /* EoS D27P11A: chapter 19; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_HIDDEN_LAND,
        .unk6 = -1,
        .text = _("MAP_SKY_HIDDEN_LAND"),
    },
    [MAP_SKY_TEMPORAL_TOWER] = {
        /* EoS D28P21A: chapter 19 */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_TEMPORAL_TOWER,
        .unk6 = -1,
        .text = _("MAP_SKY_TEMPORAL_TOWER"),
    },
    [MAP_SKY_TEMPORAL_TOWER_MID] = {
        /* EoS D28P31A: chapter 19; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_TEMPORAL_TOWER_MID,
        .unk6 = -1,
        .text = _("MAP_SKY_TEMPORAL_TOWER_MID"),
    },
    [MAP_SKY_TEMPORAL_TOWER_UP] = {
        /* EoS D28P32A: chapter 19; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_TEMPORAL_TOWER_UP,
        .unk6 = -1,
        .text = _("MAP_SKY_TEMPORAL_TOWER_UP"),
    },
    [MAP_SKY_TEMPORAL_TOWER_PEAK] = {
        /* EoS D28P33A: chapter 19; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_TEMPORAL_TOWER_PEAK,
        .unk6 = -1,
        .text = _("MAP_SKY_TEMPORAL_TOWER_PEAK"),
    },
    [MAP_SKY_TEMPORAL_SUMMIT] = {
        /* EoS D28P44A: chapter 19; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_TEMPORAL_SUMMIT,
        .unk6 = -1,
        .text = _("MAP_SKY_TEMPORAL_SUMMIT"),
    },
    [MAP_SKY_AEGIS_REST1] = {
        /* EoS D32P11A: the Ice Aegis Cave entrance */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_AEGIS_REST1,
        .unk6 = -1,
        .text = _("Aegis Cave"),
    },
    [MAP_SKY_AEGIS_REST2] = {
        /* EoS D32P12A: the Rock Aegis Cave entrance */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_AEGIS_REST2,
        .unk6 = -1,
        .text = _("Aegis Cave"),
    },
    [MAP_SKY_AEGIS_REST3] = {
        /* EoS D32P13A: the Steel Aegis Cave entrance */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_AEGIS_REST3,
        .unk6 = -1,
        .text = _("Aegis Cave"),
    },
    [MAP_SKY_AEGIS_EXIT] = {
        /* EoS D32P14A: outside Aegis Cave; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_AEGIS_EXIT,
        .unk6 = -1,
        .text = _("Aegis Cave"),
    },
    [MAP_SKY_AEGIS_DOOR1] = {
        /* EoS D32P31A: the Regice stone marker */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_AEGIS_DOOR1,
        .unk6 = -1,
        .text = _("Aegis Cave"),
    },
    [MAP_SKY_AEGIS_DOOR2] = {
        /* EoS D32P32A: the Regirock stone marker */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_AEGIS_DOOR2,
        .unk6 = -1,
        .text = _("Aegis Cave"),
    },
    [MAP_SKY_AEGIS_DOOR3] = {
        /* EoS D32P33A: the Registeel stone marker */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_AEGIS_DOOR3,
        .unk6 = -1,
        .text = _("Aegis Cave"),
    },
    [MAP_SKY_REGIGIGAS_HALL] = {
        /* EoS D32P44A: the Regigigas hall; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_REGIGIGAS_HALL,
        .unk6 = -1,
        .text = _("Aegis Cave"),
    },
    [MAP_SKY_GUILD_B2F_CH5] = {
        /* MAP_SKY_GUILD_B2F's files; a map id of its own so that SELECT_MAP
         * selects chapter 5's station (gs184) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_B2F,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_CREW_ROOM_CH5] = {
        /* MAP_SKY_GUILD_CREW_ROOM's files; a map id of its own so that SELECT_MAP
         * selects chapter 5's station (gs184) */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_CREW_ROOM,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH5] = {
        /* MAP_SKY_GUILD_CREW_ROOM_NIGHT's files; a map id of its own so that SELECT_MAP
         * selects chapter 5's station (gs184) */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_CREW_ROOM_NIGHT,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_WIGGLYTUFF_NIGHT_CH5] = {
        /* MAP_SKY_GUILD_WIGGLYTUFF_NIGHT's files; a map id of its own so that SELECT_MAP
         * selects chapter 5's station (gs184) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_WIGGLYTUFF_NIGHT,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_TREASURE_TOWN_SQUARE_CH5] = {
        /* MAP_SKY_TREASURE_TOWN_SQUARE's files; a map id of its own so that SELECT_MAP
         * selects chapter 5's station (gs184) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_TREASURE_TOWN_SQUARE,
        .unk6 = -1,
        .text = _("Treasure Town"),
    },
    [MAP_SKY_TREASURE_TOWN_WEST_CH5] = {
        /* MAP_SKY_TREASURE_TOWN_WEST's files; a map id of its own so that SELECT_MAP
         * selects chapter 5's station (gs184) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_TREASURE_TOWN_WEST,
        .unk6 = -1,
        .text = _("Treasure Town"),
    },
    [MAP_SKY_STORM_WAVES] = {
        /* unk0 6: dual BG layers (waves and clouds in front, sky behind) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_STORM_WAVES,
        .unk6 = -1,
        .text = _("Stormy Sea"),
    },
    [MAP_SKY_GUILD_ENTRANCE] = {
        /* unk0 6: dual BG layers (EoS upper layer in front of sprites) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_ENTRANCE,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_1F] = {
        /* unk0 6: dual BG layers (EoS upper layer in front of sprites) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_1F,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_B1F] = {
        /* unk0 6: dual BG layers (EoS upper layer in front of sprites) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_B1F,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_B2F] = {
        /* unk0 6: dual BG layers (EoS upper layer in front of sprites) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_B2F,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_B2F_CH13] = {
        /* MAP_SKY_GUILD_B2F's files; a map id of its own so that SELECT_MAP
         * selects chapter 13's station (gs195) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_B2F,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_B2F_DOOR] = {
        /* unk0 6: dual BG layers (EoS upper layer in front of sprites) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_B2F_DOOR,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_B2F_NIGHT] = {
        /* unk0 6: dual BG layers (EoS upper layer in front of sprites) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_B2F_NIGHT,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_RAINBOW_STONESHIP] = {
        /* EoS D29P11A: the Rainbow Stoneship (EoS D29P11A); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_RAINBOW_STONESHIP,
        .unk6 = -1,
        .text = _("Rainbow Stoneship"),
    },
    [MAP_SKY_TEMPORAL_APPROACH] = {
        /* EoS D30P21A: the Temporal Tower approach (EoS D30P21A) */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_TEMPORAL_APPROACH,
        .unk6 = -1,
        .text = _("Temporal Tower"),
    },
    [MAP_SKY_PINNACLE_APPROACH] = {
        /* EoS D30P41A: the pinnacle approach (EoS D30P41A) */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_PINNACLE_APPROACH,
        .unk6 = -1,
        .text = _("Temporal Pinnacle"),
    },
    [MAP_SKY_CLOUD_SEA_CH20_1] = {
        /* EoS P12P01A: the golden cloud sea (EoS P12P01A); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_CLOUD_SEA_CH20_1,
        .unk6 = -1,
        .text = _("Cloud Sea"),
    },
    [MAP_SKY_CLOUD_SEA_CH20_2] = {
        /* EoS P12P02A: the golden cloud sea, far (EoS P12P02A); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_CLOUD_SEA_CH20_2,
        .unk6 = -1,
        .text = _("Cloud Sea"),
    },
    [MAP_SKY_TOWER_CLOUDS_CH20] = {
        /* EoS P13P01A: the tower in the clouds (EoS P13P01A); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_TOWER_CLOUDS_CH20,
        .unk6 = -1,
        .text = _("Temporal Tower"),
    },
    [MAP_SKY_PINNACLE_FIELD] = {
        /* EoS D30P32A: the pinnacle field (EoS D30P32A); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_PINNACLE_FIELD,
        .unk6 = -1,
        .text = _("Temporal Pinnacle"),
    },
    [MAP_SKY_PINNACLE_RIDGE] = {
        /* EoS D30P33A: the pinnacle ridge (EoS D30P33A); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_PINNACLE_RIDGE,
        .unk6 = -1,
        .text = _("Temporal Pinnacle"),
    },
    [MAP_SKY_RETURN_SEA] = {
        /* EoS V26P02A: the return flight over the sea (EoS V26P02A); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_RETURN_SEA,
        .unk6 = -1,
        .text = _("Return Flight"),
    },
    [MAP_SKY_RETURN_CLOUDS] = {
        /* EoS V26P03A: the return flight through clouds (EoS V26P03A); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_RETURN_CLOUDS,
        .unk6 = -1,
        .text = _("Return Flight"),
    },
    [MAP_SKY_RETURN_SHORE] = {
        /* EoS V26P05A: the beach panorama (EoS V26P05A); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_RETURN_SHORE,
        .unk6 = -1,
        .text = _("Beach"),
    },
    [MAP_SKY_RETURN_FALLS] = {
        /* EoS V26P07A: the waterfall view (EoS V26P07A) */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_RETURN_FALLS,
        .unk6 = -1,
        .text = _("Waterfall"),
    },
    [MAP_SKY_RETURN_TOWER] = {
        /* EoS V26P09A: the tower from afar (EoS V26P09A); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_RETURN_TOWER,
        .unk6 = -1,
        .text = _("Temporal Tower"),
    },
    [MAP_SKY_RETURN_SKY] = {
        /* EoS V26P11A: the sky at the end (EoS V26P11A) */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_RETURN_SKY,
        .unk6 = -1,
        .text = _("Sky"),
    },
    [MAP_SKY_MYSTIFYING_FOREST] = {
        /* EoS D31P11A: the graduation exam's forest; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_MYSTIFYING_FOREST,
        .unk6 = -1,
        .text = _("Mystifying Forest"),
    },
    [MAP_SKY_MYSTIFYING_CLEARING] = {
        /* EoS D31P31A: the graduation exam's clearing; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_MYSTIFYING_CLEARING,
        .unk6 = -1,
        .text = _("Mystifying Forest"),
    },
    [MAP_SKY_MYSTIFYING_DEPTHS] = {
        /* EoS D31P41A: the graduation exam's depths */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_MYSTIFYING_DEPTHS,
        .unk6 = -1,
        .text = _("Mystifying Forest"),
    },
    [MAP_SKY_LUMINOUS_SPRING] = {
        /* EoS P14P01A: the graduation exam's spring; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_LUMINOUS_SPRING,
        .unk6 = -1,
        .text = _("Luminous Spring"),
    },
    [MAP_SKY_LUMINOUS_SPRING_2] = {
        /* EoS P14P01A2: the graduation exam's spring2; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_LUMINOUS_SPRING_2,
        .unk6 = -1,
        .text = _("Luminous Spring"),
    },
    [MAP_SKY_SHAYMIN_WAY] = {
        /* EoS V37P01A: Sky Peak: the way there; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_SHAYMIN_WAY,
        .unk6 = -1,
        .text = _("Sky Peak"),
    },
    [MAP_SKY_SHAYMIN_PEAK_SKY] = {
        /* EoS V37P02A: the flower field under the sky; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_SHAYMIN_PEAK_SKY,
        .unk6 = -1,
        .text = _("Sky Peak Summit"),
    },
    [MAP_SKY_SHAYMIN_PEAK_NIGHT] = {
        /* EoS V37P03A: the flower field above the clouds; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_SHAYMIN_PEAK_NIGHT,
        .unk6 = -1,
        .text = _("Sky Peak Summit"),
    },
    [MAP_SKY_SHAYMIN_VILLAGE] = {
        /* EoS D73P11A: Shaymin Village; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_SHAYMIN_VILLAGE,
        .unk6 = -1,
        .text = _("Shaymin Village"),
    },
    [MAP_SKY_PEAK_STATION_1] = {
        /* EoS D73P21A: Sky Peak 2nd station */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_PEAK_STATION_1,
        .unk6 = -1,
        .text = _("2nd Station Clearing"),
    },
    [MAP_SKY_PEAK_STATION_2] = {
        /* EoS D73P22A: Sky Peak 3rd station */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_PEAK_STATION_2,
        .unk6 = -1,
        .text = _("3rd Station Clearing"),
    },
    [MAP_SKY_PEAK_STATION_3] = {
        /* EoS D73P23A: Sky Peak 4th station */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_PEAK_STATION_3,
        .unk6 = -1,
        .text = _("4th Station Clearing"),
    },
    [MAP_SKY_PEAK_STATION_4] = {
        /* EoS D73P24A: Sky Peak 5th station */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_PEAK_STATION_4,
        .unk6 = -1,
        .text = _("5th Station Clearing"),
    },
    [MAP_SKY_PEAK_STATION_5] = {
        /* EoS D73P25A: Sky Peak 6th station */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_PEAK_STATION_5,
        .unk6 = -1,
        .text = _("6th Station Clearing"),
    },
    [MAP_SKY_PEAK_STATION_6] = {
        /* EoS D73P26A: Sky Peak 7th station */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_PEAK_STATION_6,
        .unk6 = -1,
        .text = _("7th Station Clearing"),
    },
    [MAP_SKY_PEAK_STATION_7] = {
        /* EoS D73P27A: Sky Peak 8th station */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_PEAK_STATION_7,
        .unk6 = -1,
        .text = _("8th Station Clearing"),
    },
    [MAP_SKY_PEAK_STATION_8] = {
        /* EoS D73P28A: Sky Peak 9th station; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_PEAK_STATION_8,
        .unk6 = -1,
        .text = _("9th Station Clearing"),
    },
    [MAP_SKY_BLIZZARD_ENTRY] = {
        /* EoS D79P11A: the foot of Crevice Cave; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_BLIZZARD_ENTRY,
        .unk6 = -1,
        .text = _("Crevice Cave"),
    },
    [MAP_SKY_CREVICE_PIT] = {
        /* EoS D79P41A: the depths of Crevice Cave */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_CREVICE_PIT,
        .unk6 = -1,
        .text = _("Crevice Cave Pit"),
    },
    [MAP_SKY_CREVICE_REST] = {
        /* EoS D79P21A: the Crevice Cave rest stop */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_CREVICE_REST,
        .unk6 = -1,
        .text = _("Crevice Cave"),
    },
    [MAP_SKY_SURROUNDED_END] = {
        /* EoS D34P41A: the Surrounded Sea's end */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_SURROUNDED_END,
        .unk6 = -1,
        .text = _("Surrounded Sea"),
    },
    [MAP_SKY_MIRACLE_REST] = {
        /* EoS D35P21A: the Miracle Sea rest stop */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_MIRACLE_REST,
        .unk6 = -1,
        .text = _("Miracle Sea"),
    },
    [MAP_SKY_MIRACLE_DEPTHS] = {
        /* EoS D35P41A: the Miracle Sea depths */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_MIRACLE_DEPTHS,
        .unk6 = -1,
        .text = _("Miracle Sea"),
    },
    [MAP_SKY_WORLD_MAP_6] = {
        /* EoS S01P01A: the world map, level 6; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_WORLD_MAP_6,
        .unk6 = -1,
        .text = _("World Map"),
    },
    [MAP_SKY_WORLD_MAP_7] = {
        /* EoS S01P01A: the world map, level 7; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_WORLD_MAP_7,
        .unk6 = -1,
        .text = _("World Map"),
    },
    [MAP_SKY_WORLD_MAP_8] = {
        /* EoS S01P01A: the world map, level 8; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_WORLD_MAP_8,
        .unk6 = -1,
        .text = _("World Map"),
    },
    [MAP_SKY_PEAK_SUMMIT_WAY] = {
        /* EoS D73P29A: Sky Peak summit way */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_PEAK_SUMMIT_WAY,
        .unk6 = -1,
        .text = _("Final Station Clearing"),
    },
    [MAP_SKY_PEAK_SUMMIT_GROUND] = {
        /* EoS D73P31A: Sky Peak summit; unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_PEAK_SUMMIT_GROUND,
        .unk6 = -1,
        .text = _("Sky Peak Summit"),
    },
    [MAP_SKY_PEAK_SUMMIT_SLUDGE] = {
        /* EoS D73P41A: Sky Peak summit, fouled */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_PEAK_SUMMIT_SLUDGE,
        .unk6 = -1,
        .text = _("Sky Peak Summit"),
    },
    [MAP_SKY_PEAK_HAZE] = {
        /* EoS W03A: the summit haze layer (weather, never a map) */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_PEAK_HAZE,
        .unk6 = -1,
        .text = _("Sky Peak"),
    },
    [MAP_SKY_RETURN_ISLE] = {
        /* EoS V26P10A: the isle below (EoS V26P10A); unk0 6: dual BG layers */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_RETURN_ISLE,
        .unk6 = -1,
        .text = _("Return Flight"),
    },
    [MAP_SKY_GUILD_WIGGLYTUFF] = {
        /* unk0 6: dual BG layers (EoS upper layer in front of sprites) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_WIGGLYTUFF,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_WIGGLYTUFF_NIGHT] = {
        /* unk0 6: dual BG layers (EoS upper layer in front of sprites) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_WIGGLYTUFF_NIGHT,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_MESS_HALL] = {
        /* unk0 6: dual BG layers (EoS upper layer in front of sprites) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_MESS_HALL,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_CREW_ROOM] = {
        /* unk0 1: single BG layer */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_CREW_ROOM,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_CREW_ROOM_NIGHT] = {
        /* unk0 1: single BG layer */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_CREW_ROOM_NIGHT,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_DRENCHED_BLUFF_ENTRANCE] = {
        /* unk0 6: dual BG layers (EoS upper layer in front of sprites) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_DRENCHED_BLUFF_ENTRANCE,
        .unk6 = -1,
        .text = _("Drenched Bluff"),
    },
    [MAP_SKY_DRENCHED_BLUFF_END] = {
        /* unk0 6: dual BG layers (EoS upper layer in front of sprites) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_DRENCHED_BLUFF_END,
        .unk6 = -1,
        .text = _("Drenched Bluff"),
    },
    [MAP_SKY_TREASURE_TOWN_SQUARE] = {
        /* unk0 6: dual BG layers (EoS upper layer in front of sprites) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_TREASURE_TOWN_SQUARE,
        .unk6 = -1,
        .text = _("Treasure Town"),
    },
    [MAP_SKY_TREASURE_TOWN_SQUARE_CH13] = {
        /* MAP_SKY_TREASURE_TOWN_SQUARE's files; a map id of its own so that SELECT_MAP
         * selects chapter 13's station (gs195) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_TREASURE_TOWN_SQUARE,
        .unk6 = -1,
        .text = _("Treasure Town"),
    },
    [MAP_SKY_TREASURE_TOWN_WEST] = {
        /* unk0 6: dual BG layers (EoS upper layer in front of sprites) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_TREASURE_TOWN_WEST,
        .unk6 = -1,
        .text = _("Treasure Town"),
    },
    [MAP_SKY_CROSSROADS] = {
        /* unk0 6: dual BG layers (EoS upper layer in front of sprites) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_CROSSROADS,
        .unk6 = -1,
        .text = _("Crossroads"),
    },
    [MAP_SKY_CROSSROADS_CH13] = {
        /* MAP_SKY_CROSSROADS's files; a map id of its own so that SELECT_MAP
         * selects chapter 13's station (gs195) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_CROSSROADS,
        .unk6 = -1,
        .text = _("Crossroads"),
    },
    [MAP_SKY_BEACH_PATH] = {
        /* unk0 6: dual BG layers (EoS upper layer in front of sprites) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_BEACH_PATH,
        .unk6 = -1,
        .text = _("Beach Path"),
    },
    [MAP_SKY_GUILD_ENTRANCE_DAY] = {
        /* unk0 6: dual BG layers (EoS upper layer in front of sprites) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_ENTRANCE_DAY,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_MT_BRISTLE_ENTRANCE] = {
        /* unk0 6: dual BG layers (EoS upper layer in front of sprites) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_MT_BRISTLE_ENTRANCE,
        .unk6 = -1,
        .text = _("Mt. Bristle"),
    },
    [MAP_SKY_MT_BRISTLE_PEAK] = {
        /* unk0 1: single BG layer */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_MT_BRISTLE_PEAK,
        .unk6 = -1,
        .text = _("Mt. Bristle Peak"),
    },
    [MAP_SKY_BIDOOF_HOME] = {
        /* unk0 6: dual BG layers (EoS upper layer in front of sprites) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_BIDOOF_HOME,
        .unk6 = -1,
        .text = _("Bidoof's Home"),
    },
    [MAP_SKY_DUGTRIO_TUNNEL] = {
        /* unk0 6: dual BG layers (EoS upper layer in front of sprites) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_DUGTRIO_TUNNEL,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_STORM_CLOUDS] = {
        /* unk0 1: single BG layer */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_STORM_CLOUDS,
        .unk6 = -1,
        .text = _("Stormy Sea"),
    },
    [MAP_SKY_TIME_GEAR_FOREST] = {
        /* unk0 6: dual BG layers (EoS upper layer in front of sprites) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_TIME_GEAR_FOREST,
        .unk6 = -1,
        .text = _("Time Gear"),
    },
    [MAP_SKY_TIME_GEAR_LAKE] = {
        /* unk0 6: dual BG layers (EoS upper layer in front of sprites) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_TIME_GEAR_LAKE,
        .unk6 = -1,
        .text = _("Time Gear"),
    },
    [MAP_SKY_TIME_GEAR_VOLCANO] = {
        /* unk0 6: dual BG layers (EoS upper layer in front of sprites) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_TIME_GEAR_VOLCANO,
        .unk6 = -1,
        .text = _("Time Gear"),
    },
    [MAP_SKY_TIME_FLOW] = {
        /* unk0 6: dual BG layers (EoS upper layer in front of sprites) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_TIME_FLOW,
        .unk6 = -1,
        .text = _("Time Gear"),
    },
    [MAP_SKY_GROVYLE_RUN] = {
        /* unk0 6: dual BG layers (EoS upper layer in front of sprites) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GROVYLE_RUN,
        .unk6 = -1,
        .text = _("Forest"),
    },
    [MAP_SKY_GROVYLE_CLOSEUP] = {
        /* unk0 6: dual BG layers (EoS upper layer in front of sprites) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GROVYLE_CLOSEUP,
        .unk6 = -1,
        .text = _("Time Gear"),
    },
    [MAP_SKY_SENTRY_POST] = {
        /* unk0 6: dual BG layers (EoS upper layer in front of sprites) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_SENTRY_POST,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_KIT_OPEN] = {
        /* unk0 6: dual BG layers (EoS upper layer in front of sprites) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_KIT_OPEN,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_DUSK2] = {
        /* MAP_SKY_GUILD_DUSK's files; a map id of its own so that SELECT_MAP
         * selects chapter 2's station (gs180) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_DUSK,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_1F_CH3] = {
        /* MAP_SKY_GUILD_1F's files; a map id of its own so that SELECT_MAP
         * selects chapter 3's station (gs181) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_1F,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_B1F_CH3] = {
        /* MAP_SKY_GUILD_B1F's files; a map id of its own so that SELECT_MAP
         * selects chapter 3's station (gs181) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_B1F,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_B2F_CH3] = {
        /* MAP_SKY_GUILD_B2F's files; a map id of its own so that SELECT_MAP
         * selects chapter 3's station (gs181) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_B2F,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_WIGGLYTUFF_CH3] = {
        /* MAP_SKY_GUILD_WIGGLYTUFF's files; a map id of its own so that SELECT_MAP
         * selects chapter 3's station (gs181) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_WIGGLYTUFF,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_MESS_HALL_CH3] = {
        /* MAP_SKY_GUILD_MESS_HALL's files; a map id of its own so that SELECT_MAP
         * selects chapter 3's station (gs181) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_MESS_HALL,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_CREW_ROOM_CH3] = {
        /* MAP_SKY_GUILD_CREW_ROOM's files; a map id of its own so that SELECT_MAP
         * selects chapter 3's station (gs181) */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_CREW_ROOM,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH3] = {
        /* MAP_SKY_GUILD_CREW_ROOM_NIGHT with EoS's palette animation (the
         * lightning: SKY_BACK_EFFECT); a map id of its own so that SELECT_MAP
         * selects chapter 3's station (gs181) */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_CREW_ROOM_STORM,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH13] = {
        /* MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH3's files; a map id of its own so that SELECT_MAP
         * selects chapter 13's station (gs195) */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_CREW_ROOM_STORM,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_BEACH_DAY_CH3] = {
        /* MAP_SKY_BEACH_DAY's files; a map id of its own so that SELECT_MAP
         * selects chapter 3's station (gs181) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_BEACH_DAY,
        .unk6 = -1,
        .text = _("Beach"),
    },
    [MAP_SKY_GUILD_B1F_CH6] = {
        /* MAP_SKY_GUILD_B1F's files; a map id of its own so that SELECT_MAP
         * selects chapter 6's station (gs185) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_B1F,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_B2F_CH6] = {
        /* MAP_SKY_GUILD_B2F's files; a map id of its own so that SELECT_MAP
         * selects chapter 6's station (gs185) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_B2F,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_CREW_ROOM_CH6] = {
        /* MAP_SKY_GUILD_CREW_ROOM's files; a map id of its own so that SELECT_MAP
         * selects chapter 6's station (gs185) */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_CREW_ROOM,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_BEACH_CAVE_PIT_CH6] = {
        /* MAP_SKY_BEACH_CAVE_PIT's files; a map id of its own so that SELECT_MAP
         * selects chapter 6's station (gs185) */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_BEACH_CAVE_PIT,
        .unk6 = -1,
        .text = _("Beach Cave Pit"),
    },
    [MAP_SKY_GUILD_CROSS_SECTION_CH6] = {
        /* MAP_SKY_GUILD_CROSS_SECTION's files; a map id of its own so that SELECT_MAP
         * selects chapter 6's station (gs185) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_CROSS_SECTION,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_B1F_CH6B] = {
        /* MAP_SKY_GUILD_B1F's files; a map id of its own so that SELECT_MAP
         * selects chapter 6b's station (gs186) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_B1F,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_B2F_CH6B] = {
        /* MAP_SKY_GUILD_B2F's files; a map id of its own so that SELECT_MAP
         * selects chapter 6b's station (gs186) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_B2F,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_CREW_ROOM_CH6B] = {
        /* MAP_SKY_GUILD_CREW_ROOM's files; a map id of its own so that SELECT_MAP
         * selects chapter 6b's station (gs186) */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_CREW_ROOM,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH6B] = {
        /* MAP_SKY_GUILD_CREW_ROOM_NIGHT's files; a map id of its own so that SELECT_MAP
         * selects chapter 6b's station (gs186) */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_CREW_ROOM_NIGHT,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_MESS_HALL_CH6B] = {
        /* MAP_SKY_GUILD_MESS_HALL's files; a map id of its own so that SELECT_MAP
         * selects chapter 6b's station (gs186) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_MESS_HALL,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_WIGGLYTUFF_NIGHT_CH6B] = {
        /* MAP_SKY_GUILD_WIGGLYTUFF_NIGHT's files; a map id of its own so that SELECT_MAP
         * selects chapter 6b's station (gs186) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_WIGGLYTUFF_NIGHT,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_HOT_SPRING_CH3] = {
        /* MAP_SKY_HOT_SPRING's files; a map id of its own so that SELECT_MAP
         * selects the free roam's station (gs181) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_HOT_SPRING,
        .unk6 = -1,
        .text = _("Hot Spring"),
    },
    [MAP_SKY_GUILD_B2F_CH7] = {
        /* MAP_SKY_GUILD_B2F's files; a map id of its own so that SELECT_MAP
         * selects chapter 7's station (gs187) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_B2F,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_MESS_HALL_CH7] = {
        /* MAP_SKY_GUILD_MESS_HALL's files; a map id of its own so that SELECT_MAP
         * selects chapter 7's station (gs187) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_MESS_HALL,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_CREW_ROOM_CH7] = {
        /* MAP_SKY_GUILD_CREW_ROOM's files; a map id of its own so that SELECT_MAP
         * selects chapter 7's station (gs187) */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_CREW_ROOM,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH7] = {
        /* MAP_SKY_GUILD_CREW_ROOM_NIGHT's files; a map id of its own so that SELECT_MAP
         * selects chapter 7's station (gs187) */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_CREW_ROOM_NIGHT,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_WORLD_MAP_CH7] = {
        /* MAP_SKY_WORLD_MAP's files; a map id of its own so that SELECT_MAP
         * selects chapter 7's station (gs187) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_WORLD_MAP,
        .unk6 = -1,
        .text = _("Treasure Town"),
    },
    [MAP_SKY_TIME_GEAR_LAKE_CH7] = {
        /* MAP_SKY_TIME_GEAR_LAKE's files; a map id of its own so that SELECT_MAP
         * selects chapter 7's station (gs187) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_TIME_GEAR_LAKE,
        .unk6 = -1,
        .text = _("Time Gear"),
    },
    [MAP_SKY_GROVYLE_CLOSEUP_CH7] = {
        /* MAP_SKY_GROVYLE_CLOSEUP's files; a map id of its own so that SELECT_MAP
         * selects chapter 7's station (gs187) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GROVYLE_CLOSEUP,
        .unk6 = -1,
        .text = _("Time Gear"),
    },
    [MAP_SKY_CRAGGY_COAST_CH3] = {
        /* MAP_SKY_CRAGGY_COAST's files; a map id of its own so that SELECT_MAP
         * selects the free roam's station (gs181): the expedition's camp */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_CRAGGY_COAST,
        .unk6 = -1,
        .text = _("Craggy Coast"),
    },
    [MAP_SKY_MT_HORN_CH3] = {
        /* MAP_SKY_MT_HORN's files; a map id of its own so that SELECT_MAP
         * selects the free roam's station (gs181): the expedition's camp */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_MT_HORN,
        .unk6 = -1,
        .text = _("Mt. Horn"),
    },
    [MAP_SKY_BASE_CAMP_CH3] = {
        /* MAP_SKY_BASE_CAMP's files; a map id of its own so that SELECT_MAP
         * selects the free roam's station (gs181): the base camp */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_BASE_CAMP,
        .unk6 = -1,
        .text = _("Base Camp"),
    },
    [MAP_SKY_FOGGY_FOREST_END_CH9] = {
        /* MAP_SKY_FOGGY_FOREST_END's files; a map id of its own so that SELECT_MAP
         * selects chapter 9's station (gs189) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_FOGGY_FOREST_END,
        .unk6 = -1,
        .text = _("Foggy Forest"),
    },
    [MAP_SKY_TIME_FLOW_CH9] = {
        /* MAP_SKY_TIME_FLOW's files; a map id of its own so that SELECT_MAP
         * selects chapter 9's station (gs189) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_TIME_FLOW,
        .unk6 = -1,
        .text = _("Time Gear"),
    },
    [MAP_SKY_STEAM_CAVE_CH3] = {
        /* MAP_SKY_STEAM_CAVE's files; a map id of its own so that SELECT_MAP
         * selects the free roam's station (gs181): Steam Cave's way in */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_STEAM_CAVE,
        .unk6 = -1,
        .text = _("Steam Cave"),
    },
    [MAP_SKY_UPPER_STEAM_CAVE_CH3] = {
        /* MAP_SKY_UPPER_STEAM_CAVE's files; a map id of its own so that SELECT_MAP
         * selects the free roam's station (gs181): the rest stop */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_UPPER_STEAM_CAVE,
        .unk6 = -1,
        .text = _("Upper Steam Cave"),
    },
    [MAP_SKY_GUILD_CREW_ROOM_CH10] = {
        /* MAP_SKY_GUILD_CREW_ROOM's files; a map id of its own so that SELECT_MAP
         * selects chapter 10's station (gs190) */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_CREW_ROOM,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_B2F_CH10] = {
        /* MAP_SKY_GUILD_B2F's files; a map id of its own so that SELECT_MAP
         * selects chapter 10's station (gs190) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_B2F,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH10] = {
        /* MAP_SKY_GUILD_CREW_ROOM_NIGHT's files; a map id of its own so that SELECT_MAP
         * selects chapter 10's station (gs190) */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_CREW_ROOM_NIGHT,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_TREASURE_TOWN_WEST_CH10] = {
        /* MAP_SKY_TREASURE_TOWN_WEST's files; a map id of its own so that SELECT_MAP
         * selects chapter 10's station (gs190) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_TREASURE_TOWN_WEST,
        .unk6 = -1,
        .text = _("Treasure Town"),
    },
    [MAP_SKY_GUILD_MESS_HALL_CH10] = {
        /* MAP_SKY_GUILD_MESS_HALL's files; a map id of its own so that SELECT_MAP
         * selects chapter 10's station (gs190) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_MESS_HALL,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_TIME_FLOW_CH10] = {
        /* MAP_SKY_TIME_FLOW's files; a map id of its own so that SELECT_MAP
         * selects chapter 10's station (gs190) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_TIME_FLOW,
        .unk6 = -1,
        .text = _("Time Gear"),
    },
    [MAP_SKY_STEAM_CAVE_PEAK_CH10] = {
        /* MAP_SKY_STEAM_CAVE_PEAK's files; a map id of its own so that SELECT_MAP
         * selects chapter 10's station (gs190) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_STEAM_CAVE_PEAK,
        .unk6 = -1,
        .text = _("Steam Cave Peak"),
    },
    [MAP_SKY_FOGBOUND_LAKE_CH10] = {
        /* MAP_SKY_FOGBOUND_LAKE's files; a map id of its own so that SELECT_MAP
         * selects chapter 10's station (gs190) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_FOGBOUND_LAKE,
        .unk6 = -1,
        .text = _("Fogbound Lake"),
    },
    [MAP_SKY_GROVYLE_CLOSEUP_CH10] = {
        /* MAP_SKY_GROVYLE_CLOSEUP's files; a map id of its own so that SELECT_MAP
         * selects chapter 10's station (gs190) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GROVYLE_CLOSEUP,
        .unk6 = -1,
        .text = _("Time Gear"),
    },
    [MAP_SKY_GUILD_B2F_CH10B] = {
        /* MAP_SKY_GUILD_B2F's files; a map id of its own so that SELECT_MAP
         * selects chapter 10b's station (gs191) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_B2F,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_B1F_CH10B] = {
        /* MAP_SKY_GUILD_B1F's files; a map id of its own so that SELECT_MAP
         * selects chapter 10b's station (gs191) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_B1F,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_ENTRANCE_DAY_CH10B] = {
        /* MAP_SKY_GUILD_ENTRANCE_DAY's files; a map id of its own so that SELECT_MAP
         * selects chapter 10b's station (gs191) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_ENTRANCE_DAY,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_TREASURE_TOWN_WEST_CH10B] = {
        /* MAP_SKY_TREASURE_TOWN_WEST's files; a map id of its own so that SELECT_MAP
         * selects chapter 10b's station (gs191) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_TREASURE_TOWN_WEST,
        .unk6 = -1,
        .text = _("Treasure Town"),
    },
    [MAP_SKY_BEACH_DAY_CH10B] = {
        /* MAP_SKY_BEACH_DAY's files; a map id of its own so that SELECT_MAP
         * selects chapter 10b's station (gs191) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_BEACH_DAY,
        .unk6 = -1,
        .text = _("Beach"),
    },
    [MAP_SKY_FAR_AMP_PLAINS_CH3] = {
        /* MAP_SKY_FAR_AMP_PLAINS's files; a map id of its own so that SELECT_MAP
         * selects the free roam's station (gs181): the rest stop */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_FAR_AMP_PLAINS,
        .unk6 = -1,
        .text = _("Far Amp Plains"),
    },
    [MAP_SKY_GUILD_B1F_CH11] = {
        /* MAP_SKY_GUILD_B1F's files; a map id of its own so that SELECT_MAP
         * selects chapter 11's station (gs192) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_B1F,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_TREASURE_TOWN_SQUARE_CH11] = {
        /* MAP_SKY_TREASURE_TOWN_SQUARE's files; a map id of its own so that SELECT_MAP
         * selects chapter 11's station (gs192) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_TREASURE_TOWN_SQUARE,
        .unk6 = -1,
        .text = _("Treasure Town"),
    },
    [MAP_SKY_CROSSROADS_CH11] = {
        /* MAP_SKY_CROSSROADS_OPEN's files (the café open); a map id of its own so that SELECT_MAP
         * selects chapter 11's station (gs192) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_CROSSROADS_OPEN,
        .unk6 = -1,
        .text = _("Crossroads"),
    },
    [MAP_SKY_WORLD_MAP_CH11] = {
        /* MAP_SKY_WORLD_MAP's files; a map id of its own so that SELECT_MAP
         * selects chapter 11's station (gs192) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_WORLD_MAP,
        .unk6 = -1,
        .text = _("Treasure Town"),
    },
    [MAP_SKY_GUILD_B2F_CH11] = {
        /* MAP_SKY_GUILD_B2F's files; a map id of its own so that SELECT_MAP
         * selects chapter 11's station (gs192) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_B2F,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_WORLD_MAP_CH9] = {
        /* MAP_SKY_WORLD_MAP's files; a map id of its own so that SELECT_MAP
         * selects chapter 9's station (gs189): m10a1213's world map */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_WORLD_MAP,
        .unk6 = -1,
        .text = _("Treasure Town"),
    },
    [MAP_SKY_QUICKSAND_REST_STOP] = {
        /* EoS D15P21A: Quicksand Pit's rest stop (gs192) */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_QUICKSAND_REST_STOP,
        .unk6 = -1,
        .text = _("Quicksand Pit"),
    },
    [MAP_SKY_QUICKSAND_REST_STOP_CH3] = {
        /* EoS D15P21A: Quicksand Pit's rest stop, the free roam (gs181) */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_QUICKSAND_REST_STOP,
        .unk6 = -1,
        .text = _("Quicksand Pit"),
    },
    [MAP_SKY_WATERFALL_CH11] = {
        /* MAP_SKY_WATERFALL's files; a map id of its own so that SELECT_MAP
         * selects chapter 11's station (gs192): m05d0334 */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_WATERFALL,
        .unk6 = -1,
        .text = _("Waterfall Cave"),
    },
    [MAP_SKY_GUILD_B2F_CH12] = {
        /* MAP_SKY_GUILD_B2F's files; a map id of its own so that SELECT_MAP
         * selects chapter 12's station (gs193) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_B2F,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_B1F_CH12] = {
        /* MAP_SKY_GUILD_B1F's files; a map id of its own so that SELECT_MAP
         * selects chapter 12's station (gs193) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_B1F,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_CREW_ROOM_CH12] = {
        /* MAP_SKY_GUILD_CREW_ROOM's files; a map id of its own so that SELECT_MAP
         * selects chapter 12's station (gs193) */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_CREW_ROOM,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_UNDERGROUND_LAKE_CH12] = {
        /* MAP_SKY_UNDERGROUND_LAKE's files; a map id of its own so that SELECT_MAP
         * selects chapter 12's station (gs193) */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_UNDERGROUND_LAKE,
        .unk6 = -1,
        .text = _("Underground Lake"),
    },
    [MAP_SKY_CRYSTAL_LAKE_VIEW_2] = {
        /* MAP_SKY_CRYSTAL_LAKE_VIEW's files; a map id of its own so that SELECT_MAP
         * selects chapter 12's station (gs193) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_CRYSTAL_LAKE_VIEW,
        .unk6 = -1,
        .text = _("Crystal Lake"),
    },
    [MAP_SKY_FUTURE_VIEW_CH14] = {
        /* MAP_SKY_FUTURE_VIEW's files; a map id of its own so that SELECT_MAP
         * selects chapter 14's station (gs196) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_FUTURE_VIEW,
        .unk6 = -1,
        .text = _("???"),
    },
    [MAP_SKY_TREASURE_TOWN_SQUARE_CH14] = {
        /* MAP_SKY_TREASURE_TOWN_SQUARE's files; a map id of its own so that SELECT_MAP
         * selects chapter 14's station (gs196) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_TREASURE_TOWN_SQUARE,
        .unk6 = -1,
        .text = _("Treasure Town"),
    },
    [MAP_SKY_FUTURE_CLIFFS_CH15] = {
        /* MAP_SKY_FUTURE_CLIFFS's files; a map id of its own so that SELECT_MAP
         * selects chapter 15's station (gs197) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_FUTURE_CLIFFS,
        .unk6 = -1,
        .text = _("???"),
    },
    [MAP_SKY_FUTURE_THRONE_CH15] = {
        /* MAP_SKY_FUTURE_THRONE's files; a map id of its own so that SELECT_MAP
         * selects chapter 15's station (gs197) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_FUTURE_THRONE,
        .unk6 = -1,
        .text = _("???"),
    },
    [MAP_SKY_CAPTURE_VIEW_CH15] = {
        /* MAP_SKY_CAPTURE_VIEW's files; a map id of its own so that SELECT_MAP
         * selects chapter 15's station (gs197) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_CAPTURE_VIEW,
        .unk6 = -1,
        .text = _("Treasure Town"),
    },
    [MAP_SKY_BEACH_CH16] = {
        /* MAP_SKY_BEACH_DAY's files, on chapter 16's station (gs199) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_BEACH_DAY,
        .unk6 = -1,
        .text = _("Beach"),
    },
    [MAP_SKY_DARK_HILL_WAY_IN_CH16] = {
        /* MAP_SKY_DARK_HILL_WAY_IN's files, on chapter 16's station (gs199) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_DARK_HILL_WAY_IN,
        .unk6 = -1,
        .text = _("Dark Hill"),
    },
    [MAP_SKY_PASSAGE_CH16] = {
        /* MAP_SKY_PASSAGE_OF_TIME's files, on chapter 16's station (gs199) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_PASSAGE_OF_TIME,
        .unk6 = -1,
        .text = _("???"),
    },
    [MAP_SKY_STEAM_CAVE_CH16] = {
        /* MAP_SKY_STEAM_CAVE_PEAK's files, on chapter 16's station (gs199) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_STEAM_CAVE_PEAK,
        .unk6 = -1,
        .text = _("Steam Cave Peak"),
    },
    [MAP_SKY_TREASURE_TOWN_SQUARE_CH16] = {
        /* MAP_SKY_TREASURE_TOWN_SQUARE_CH14's files, on chapter 16's station (gs199) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_TREASURE_TOWN_SQUARE,
        .unk6 = -1,
        .text = _("Treasure Town"),
    },
    [MAP_SKY_WATERFALL_VISION_CH16] = {
        /* MAP_SKY_WATERFALL_VISION's files, on chapter 16's station (gs199) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_WATERFALL_VISION,
        .unk6 = -1,
        .text = _("Waterfall Cave"),
    },
    [MAP_SKY_WATERFALL_VISION_2_CH16] = {
        /* MAP_SKY_WATERFALL_VISION_2's files, on chapter 16's station (gs199) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_WATERFALL_VISION_2,
        .unk6 = -1,
        .text = _("Waterfall Cave"),
    },
    [MAP_SKY_SHARPEDO_BLUFF_CH16] = {
        /* MAP_SKY_SHARPEDO_BLUFF's files, on chapter 16's station (gs199) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_SHARPEDO_BLUFF,
        .unk6 = -1,
        .text = _("Sharpedo Bluff"),
    },
    [MAP_SKY_WATERFALL_CH16] = {
        /* MAP_SKY_WATERFALL's files, on chapter 16's station (gs199) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_WATERFALL,
        .unk6 = -1,
        .text = _("Waterfall Cave"),
    },
    [MAP_SKY_GUILD_ENTRANCE_CH17] = {
        /* MAP_SKY_GUILD_ENTRANCE's files, on chapter 17's station (gs200) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_ENTRANCE,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_B2F_CH17] = {
        /* MAP_SKY_GUILD_B2F_CH13's files, on chapter 17's station (gs200) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_B2F,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_TREASURE_TOWN_SQUARE_CH17] = {
        /* MAP_SKY_TREASURE_TOWN_SQUARE_CH14's files, on chapter 17's station (gs200) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_TREASURE_TOWN_SQUARE,
        .unk6 = -1,
        .text = _("Treasure Town"),
    },
    [MAP_SKY_HOT_SPRING_CH17] = {
        /* MAP_SKY_HOT_SPRING's files, on chapter 17's station (gs200) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_HOT_SPRING,
        .unk6 = -1,
        .text = _("Hot Spring"),
    },
    [MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH17] = {
        /* MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH13's files, on chapter 17's station (gs200) */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_CREW_ROOM_STORM,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_B2F_CH18] = {
        /* MAP_SKY_GUILD_B2F_CH13's files, on chapter 17's station (gs201) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_B2F,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_BEACH_DUSK_CH18] = {
        /* MAP_SKY_BEACH_DUSK's files, on chapter 17's station (gs201) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_BEACH_DUSK,
        .unk6 = -1,
        .text = _("Beach"),
    },
    [MAP_SKY_CROSSROADS_CH18] = {
        /* MAP_SKY_CROSSROADS's files, on chapter 17's station (gs201) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_CROSSROADS,
        .unk6 = -1,
        .text = _("Crossroads"),
    },
    [MAP_SKY_CROSSROADS_CAFE_CH18] = {
        /* MAP_SKY_CROSSROADS_CAFE's files, on chapter 17's station (gs201) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_CROSSROADS_OPEN,
        .unk6 = -1,
        .text = _("Crossroads"),
    },
    [MAP_SKY_TREASURE_TOWN_SQUARE_CH18] = {
        /* MAP_SKY_TREASURE_TOWN_SQUARE_CH14's files, on chapter 17's station (gs201) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_TREASURE_TOWN_SQUARE,
        .unk6 = -1,
        .text = _("Treasure Town"),
    },
    [MAP_SKY_TREASURE_TOWN_WEST_CH18] = {
        /* MAP_SKY_TREASURE_TOWN_WEST's files, on chapter 17's station (gs201) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_TREASURE_TOWN_WEST,
        .unk6 = -1,
        .text = _("Treasure Town"),
    },
    [MAP_SKY_SHARPEDO_BLUFF_CH18] = {
        /* MAP_SKY_SHARPEDO_BLUFF's files, on chapter 17's station (gs201) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_SHARPEDO_BLUFF,
        .unk6 = -1,
        .text = _("Sharpedo Bluff"),
    },
    [MAP_SKY_BLUFF_INSIDE_CH18] = {
        /* MAP_SKY_BLUFF_INSIDE's files, on chapter 17's station (gs201) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_BLUFF_INSIDE,
        .unk6 = -1,
        .text = _("Sharpedo Bluff"),
    },
    [MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH18] = {
        /* MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH13's files, on chapter 17's station (gs201) */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_CREW_ROOM_STORM,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_BEACH_DUSK_CH18B] = {
        /* MAP_SKY_BEACH_DUSK's files, on chapter 18's station (gs202) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_BEACH_DUSK,
        .unk6 = -1,
        .text = _("Beach"),
    },
    [MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH18B] = {
        /* MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH13's files, on chapter 18's station (gs202) */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_CREW_ROOM_STORM,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_B2F_CH18B] = {
        /* MAP_SKY_GUILD_B2F_CH13's files, on chapter 18's station (gs203) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_B2F,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_ENTRANCE_NIGHT_CH19] = {
        /* MAP_SKY_GUILD_ENTRANCE_NIGHT's files, on chapter 19's station (gs204) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_ENTRANCE_NIGHT,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_B2F_NIGHT_CH19] = {
        /* MAP_SKY_GUILD_B2F_NIGHT's files, on chapter 19's station (gs204) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_B2F_NIGHT,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_BRINE_PATTERN_CH19] = {
        /* MAP_SKY_BRINE_PATTERN's files, on chapter 19's station (gs204) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_BRINE_PATTERN,
        .unk6 = -1,
        .text = _("Brine Cave"),
    },
    [MAP_SKY_SHORE_NIGHT_CH19] = {
        /* MAP_SKY_SHORE_NIGHT's files, on chapter 19's station (gs204) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_SHORE_NIGHT,
        .unk6 = -1,
        .text = _("Shore at night"),
    },
    [MAP_SKY_TEMPORAL_SUMMIT_CH20] = {
        /* MAP_SKY_TEMPORAL_SUMMIT's files, on station gs205 */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_TEMPORAL_SUMMIT,
        .unk6 = -1,
        .text = _("MAP_SKY_TEMPORAL_SUMMIT"),
    },
    [MAP_SKY_DUSK_FOREST_CLEARING_CH20] = {
        /* MAP_SKY_DUSK_FOREST_CLEARING's files, on station gs205 */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_DUSK_FOREST_CLEARING,
        .unk6 = -1,
        .text = _("Dusk Forest"),
    },
    [MAP_SKY_TEMPORAL_TOWER_PEAK_CH20] = {
        /* MAP_SKY_TEMPORAL_TOWER_PEAK's files, on station gs205 */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_TEMPORAL_TOWER_PEAK,
        .unk6 = -1,
        .text = _("MAP_SKY_TEMPORAL_TOWER_PEAK"),
    },
    [MAP_SKY_MT_BRISTLE_PEAK_CH20] = {
        /* MAP_SKY_MT_BRISTLE_PEAK's files, on station gs205 */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_MT_BRISTLE_PEAK,
        .unk6 = -1,
        .text = _("Mt. Bristle Peak"),
    },
    [MAP_SKY_PINNACLE_APPROACH_CH21] = {
        /* MAP_SKY_PINNACLE_APPROACH's files, on station gs206 */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_PINNACLE_APPROACH,
        .unk6 = -1,
        .text = _("Temporal Pinnacle"),
    },
    [MAP_SKY_TREASURE_TOWN_SQUARE_CH21] = {
        /* MAP_SKY_TREASURE_TOWN_SQUARE's files, on station gs206 */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_TREASURE_TOWN_SQUARE,
        .unk6 = -1,
        .text = _("Treasure Town"),
    },
    [MAP_SKY_TREASURE_TOWN_WEST_CH21] = {
        /* MAP_SKY_TREASURE_TOWN_WEST's files, on station gs206 */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_TREASURE_TOWN_WEST,
        .unk6 = -1,
        .text = _("Treasure Town"),
    },
    [MAP_SKY_TOWER_CLOUDS_CH21] = {
        /* MAP_SKY_TOWER_CLOUDS_CH20's files, on station gs206 */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_TOWER_CLOUDS_CH20,
        .unk6 = -1,
        .text = _("Temporal Tower"),
    },
    [MAP_SKY_CLOUD_SEA_CH20_2_CH21] = {
        /* MAP_SKY_CLOUD_SEA_CH20_2's files, on station gs206 */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_CLOUD_SEA_CH20_2,
        .unk6 = -1,
        .text = _("Cloud Sea"),
    },
    [MAP_SKY_CLOUD_SEA_CH20_1_CH21] = {
        /* MAP_SKY_CLOUD_SEA_CH20_1's files, on station gs206 */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_CLOUD_SEA_CH20_1,
        .unk6 = -1,
        .text = _("Cloud Sea"),
    },
    [MAP_SKY_GUILD_ENTRANCE_DAY_CH21] = {
        /* MAP_SKY_GUILD_ENTRANCE_DAY's files, on station gs206 */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_ENTRANCE_DAY,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_GUILD_ENTRANCE_CH21] = {
        /* MAP_SKY_GUILD_ENTRANCE's files, on station gs206 */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_ENTRANCE,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_BEACH_DUSK_CH21] = {
        /* MAP_SKY_BEACH_DUSK's files, on station gs206 */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_BEACH_DUSK,
        .unk6 = -1,
        .text = _("Beach"),
    },
    [MAP_SKY_KRABBY_BUBBLES_CH21] = {
        /* MAP_SKY_KRABBY_BUBBLES's files, on station gs206 */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_KRABBY_BUBBLES,
        .unk6 = -1,
        .text = _("Beach"),
    },
    [MAP_SKY_KRABBY_SUNSET_CH21] = {
        /* MAP_SKY_KRABBY_SUNSET's files, on station gs206 */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_KRABBY_SUNSET,
        .unk6 = -1,
        .text = _("Beach"),
    },
    [MAP_SKY_GUILD_B1F_CH21] = {
        /* MAP_SKY_GUILD_B1F's files, on station gs206 */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_B1F,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_WATERFALL_CH21] = {
        /* MAP_SKY_WATERFALL's files, on station gs206 */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_WATERFALL,
        .unk6 = -1,
        .text = _("Waterfall Cave"),
    },
    [MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH21] = {
        /* MAP_SKY_GUILD_CREW_ROOM_NIGHT's files, on station gs206 */
        .unk0 = 1,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_CREW_ROOM_NIGHT,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_STEAM_CAVE_PEAK_CH21] = {
        /* MAP_SKY_STEAM_CAVE_PEAK's files, on station gs206 */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_STEAM_CAVE_PEAK,
        .unk6 = -1,
        .text = _("Steam Cave Peak"),
    },
    [MAP_SKY_FOGBOUND_LAKE_TIME_GEAR_CH21] = {
        /* MAP_SKY_FOGBOUND_LAKE_TIME_GEAR's files, on station gs206 */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_FOGBOUND_LAKE_TIME_GEAR,
        .unk6 = -1,
        .text = _("Fogbound Lake"),
    },
    [MAP_SKY_STOCKADE_CH21] = {
        /* MAP_SKY_STOCKADE's files, on station gs206 */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_STOCKADE,
        .unk6 = -1,
        .text = _("Stockade"),
    },
    [MAP_SKY_FUTURE_CAPTIVES_CH21] = {
        /* MAP_SKY_FUTURE_CAPTIVES's files, on station gs206 */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_FUTURE_CAPTIVES,
        .unk6 = -1,
        .text = _("Future"),
    },
    [MAP_SKY_GUILD_WIGGLYTUFF_CH21] = {
        /* MAP_SKY_GUILD_WIGGLYTUFF's files, on station gs206 */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_WIGGLYTUFF,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_QUICKSAND_CAVE_WAY_IN_CH21] = {
        /* MAP_SKY_QUICKSAND_CAVE_WAY_IN's files, on station gs206 */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_QUICKSAND_CAVE_WAY_IN,
        .unk6 = -1,
        .text = _("Northern Desert"),
    },
    [MAP_SKY_CRYSTAL_CROSSING_CH21] = {
        /* MAP_SKY_CRYSTAL_CROSSING's files, on station gs206 */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_CRYSTAL_CROSSING,
        .unk6 = -1,
        .text = _("Crystal Crossing"),
    },
    [MAP_SKY_FUTURE_HIDEOUT_CH21] = {
        /* MAP_SKY_FUTURE_HIDEOUT's files, on station gs206 */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_FUTURE_HIDEOUT,
        .unk6 = -1,
        .text = _("???"),
    },
    [MAP_SKY_TEMPORAL_SUMMIT_CH21] = {
        /* MAP_SKY_TEMPORAL_SUMMIT's files, on station gs206 */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_TEMPORAL_SUMMIT,
        .unk6 = -1,
        .text = _("MAP_SKY_TEMPORAL_SUMMIT"),
    },
    [MAP_SKY_GUILD_B2F_GRAD] = {
        /* MAP_SKY_GUILD_B2F's files, on station gs207 */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_B2F,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_TREASURE_TOWN_SQUARE_GRAD] = {
        /* MAP_SKY_TREASURE_TOWN_SQUARE's files, on station gs207 */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_TREASURE_TOWN_SQUARE,
        .unk6 = -1,
        .text = _("Treasure Town"),
    },
    [MAP_SKY_BLUFF_INSIDE_GRAD] = {
        /* MAP_SKY_BLUFF_INSIDE's files, on station gs207 */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_BLUFF_INSIDE,
        .unk6 = -1,
        .text = _("Sharpedo Bluff"),
    },
    [MAP_SKY_BLUFF_VIEW_GRAD] = {
        /* MAP_SKY_BLUFF_VIEW_CH16's files, on station gs207 */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_BLUFF_VIEW_CH16,
        .unk6 = -1,
        .text = _("Sharpedo Bluff"),
    },
    [MAP_SKY_FUTURE_VIEW_GRAD] = {
        /* MAP_SKY_FUTURE_VIEW_CH14's files, on station gs207 */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_FUTURE_VIEW,
        .unk6 = -1,
        .text = _("???"),
    },
    [MAP_SKY_GUILD_B2F_PEAK] = {
        /* MAP_SKY_GUILD_B2F_CH3's files; a map id of its own so that SELECT_MAP
         * selects Sky Peak's station (gs208) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_GUILD_B2F,
        .unk6 = -1,
        .text = _("Wigglytuff's Guild"),
    },
    [MAP_SKY_BEACH_DAY_PEAK] = {
        /* MAP_SKY_BEACH_DAY's files; a map id of its own so that SELECT_MAP
         * selects Sky Peak's station (gs208) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_BEACH_DAY,
        .unk6 = -1,
        .text = _("Beach"),
    },
    [MAP_SKY_BEACH_DUSK_PEAK] = {
        /* MAP_SKY_BEACH_DUSK's files; a map id of its own so that SELECT_MAP
         * selects Sky Peak's station (gs208) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_BEACH_DUSK,
        .unk6 = -1,
        .text = _("Beach"),
    },
    [MAP_SKY_BLUFF_NIGHT_PEAK] = {
        /* MAP_SKY_BLUFF_INSIDE_NIGHT's files; a map id of its own so that SELECT_MAP
         * selects Sky Peak's station (gs208) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_BLUFF_INSIDE_NIGHT,
        .unk6 = -1,
        .text = _("Sharpedo Bluff"),
    },
    [MAP_SKY_SHARPEDO_BLUFF_PEAK] = {
        /* MAP_SKY_SHARPEDO_BLUFF's files; a map id of its own so that SELECT_MAP
         * selects Sky Peak's station (gs208) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_SHARPEDO_BLUFF,
        .unk6 = -1,
        .text = _("Sharpedo Bluff"),
    },
    [MAP_SKY_CROSSROADS_PEAK] = {
        /* MAP_SKY_CROSSROADS's files; a map id of its own so that SELECT_MAP
         * selects Sky Peak's station (gs208) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_CROSSROADS,
        .unk6 = -1,
        .text = _("Crossroads"),
    },
    [MAP_SKY_WORLD_MAP_PEAK] = {
        /* MAP_SKY_WORLD_MAP's files; a map id of its own so that SELECT_MAP
         * selects Sky Peak's station (gs208) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_WORLD_MAP,
        .unk6 = -1,
        .text = _("Treasure Town"),
    },
    [MAP_SKY_SPINDA_CAFE_PEAK] = {
        /* MAP_SKY_SPINDA_CAFE_EV's files; a map id of its own so that SELECT_MAP
         * selects Sky Peak's station (gs208) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_SPINDA_CAFE,
        .unk6 = -1,
        .text = _("Spinda's Café"),
    },
    [MAP_SKY_BLUFF_INSIDE_PEAK] = {
        /* MAP_SKY_BLUFF_INSIDE's files; a map id of its own so that SELECT_MAP
         * selects Sky Peak's station (gs208) */
        .unk0 = 6,
        .groundPlaceId = GROUND_PLACE_SCENE,
        .mapFileTableId = MAP_FILE_ID_SKY_BLUFF_INSIDE,
        .unk6 = -1,
        .text = _("Sharpedo Bluff"),
    },
#endif
};
