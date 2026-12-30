"""The EoS ground maps' files (tools/convert_eos_ground_map.py): every
MAP_SKY_* map is registered, its files are linked, it fits the tile budget,
and it renders exactly as it did when it was checked against EoS."""

import hashlib
import re
import struct
import sys
from pathlib import Path

from harness import check, expect

# sha1 of tools/convert_eos_ground_map.py's render_rt_image (both layers, BPA
# frame 0) of each map. Each was pixel-identical to skytemple's render of the
# EoS level when it was converted (`convert_eos_ground_map.py EOS.nds LEVEL
# STEM --compare`, which needs the ROM); a changed file or converter changes
# the hash. EV0107B is built by tools/make_sky_storm_waves_map.py.
RENDER_SHA1 = {
    "MAP_SKY_STORM_SEA": "e6f064b6fb0fe0372e1ac4edf3eb09d3c4c444a2",
    "MAP_SKY_GUILD_DUSK": "2d5c10489ba52caabd8874121938e5944009b356",
    "MAP_SKY_BEACH_DUSK": "4d9006dbbf6bbeda9d33d2b28791f9ba22b83609",
    "MAP_SKY_KRABBY_BUBBLES": "c49f4b9eb2267b37cb57b1a2ef5b2aa71aa50116",
    "MAP_SKY_KRABBY_SUNSET": "e04c17a38a6f0feec9fdf0900b96d8356bb721c0",
    "MAP_SKY_BEACH_CAVE_PIT": "2bbd99456894fa93b1e55bee693fa65485559a83",
    "MAP_SKY_BEACH_DAY": "53315bf6d8248b1c1a8f9c384056ce18cc620e84",
    "MAP_SKY_STORM_WAVES": "b63c5957382643a90f5ec6fb5d40ccaec80b28f3",
    "MAP_SKY_GUILD_ENTRANCE": "1b00d96b3ee21c83806269c43fbf5b2486df2e60",
    "MAP_SKY_GUILD_1F": "66e52c2a23991c538c74ccf56d30331e638ec187",
    "MAP_SKY_GUILD_B1F": "1ad9c2bad3bf2edd2c14d505526de3c3c05f4329",
    "MAP_SKY_GUILD_B2F": "eda0a70be4c3b31d4ac155d8cb7729725c0979eb",
    "MAP_SKY_GUILD_B2F_DOOR": "ff0d8cad866c31f6a0615c55d12331b651eefd1d",
    "MAP_SKY_GUILD_B2F_NIGHT": "2c835a0418c72fe00ef0decf37a2ae6c1469df5f",
    "MAP_SKY_GUILD_WIGGLYTUFF": "a2439888ee8aa22c87a13ccfeb85f15aed0362d6",
    "MAP_SKY_GUILD_WIGGLYTUFF_NIGHT": "6ae92b58e774b3692ef14bf56dd84f0e8e565c1a",
    "MAP_SKY_GUILD_MESS_HALL": "bd7711459e728d24f57c4c8f52a7b2d0bba46733",
    "MAP_SKY_GUILD_CREW_ROOM": "fc916132cd6ae20d776da4882b1184c4d45155d0",
    "MAP_SKY_GUILD_CREW_ROOM_NIGHT": "76e98d5357a793f5c84c9cc145c16c5ed71f6d12",
    "MAP_SKY_DRENCHED_BLUFF_ENTRANCE": "2ff6668319ac58c612295d2d1045d7e23d6c86e6",
    "MAP_SKY_DRENCHED_BLUFF_END": "b63620ed6e777696e6ab571d20ae28172498cec4",
    # chapter 3 (documentation/Features/SkyChapter3.md). EP1501A and EV0309A
    # are cropped (--crop-chunks 0 0 19 12, 1 2 11 8); their render is the
    # same crop of EoS's.
    "MAP_SKY_TREASURE_TOWN_SQUARE": "fa5d27ae13a7c5874652021403e0fe7b63997839",
    "MAP_SKY_TREASURE_TOWN_WEST": "81af7d918c8e50932d55ec39108b37d91c6d2bc8",
    "MAP_SKY_CROSSROADS": "da304da2ab7aa2612d5dd7cbc57ab576a87dec26",
    "MAP_SKY_BEACH_PATH": "a78257510d9289d85d4977e403d2c5bc48520c57",
    "MAP_SKY_GUILD_ENTRANCE_DAY": "a151dc60957ebd7ba9e657310acd78b296880141",
    "MAP_SKY_MT_BRISTLE_ENTRANCE": "6724c81329e7bb9b542356dbc5c1c207ccb2ab10",
    "MAP_SKY_MT_BRISTLE_PEAK": "097954be6f699df81c779ca7831cce3c448250ea",
    "MAP_SKY_BIDOOF_HOME": "2463c8aef2520143e94fa134ba92237388491985",
    "MAP_SKY_DUGTRIO_TUNNEL": "69a8ed3c9f104fc6f6e2f067a4ba2bb3684b9e41",
    "MAP_SKY_STORM_CLOUDS": "4677a64b721a000aa19b9eaeb18304901f3b6eff",
    "MAP_SKY_TIME_GEAR_FOREST": "3d64c5ffaf2c41973f23fc8c1c0d6033c5302584",
    "MAP_SKY_TIME_GEAR_LAKE": "6bf2f338c22708e2ff1c9ab0d599e98167ceee7c",
    "MAP_SKY_TIME_GEAR_VOLCANO": "1790ae8a780602bcb894aafae350d4d65b17affb",
    "MAP_SKY_TIME_FLOW": "603a05db6248ae0e445aae2a297440421dfe85bc",
    "MAP_SKY_GROVYLE_RUN": "68230ea12d2fac24c676f6f16a570f0a3ef8f15b",
    "MAP_SKY_GROVYLE_CLOSEUP": "47d2d5fd95bbe941ffbb3a22b1e26cbedee874bc",
    "MAP_SKY_SENTRY_POST": "501abf2a51ff4138de6cc76ea57352873eaefe90",
    "MAP_SKY_KIT_OPEN": "1000149b21739cb788116a1ca70e1713a79e1418",
    # converted at build time from baserom.nds (your EoS ROM): checked when it was there
    "MAP_SKY_SHARPEDO_BLUFF": "3ca2a23e0922abab3a8d7bcbf426306c8533ea07",
    "MAP_SKY_GUILD_CREW_HALL": "97c6c3cf6c572bb08ebb671365b1e53ee6196db2",
    "MAP_SKY_GUILD_SUNFLORA_ROOM": "e0e6eacd603c1bf74486a0ce35bab844523a97ef",
    "MAP_SKY_GUILD_BIDOOF_ROOM": "e7eb43ec84363be7e6a5b71047452999abb11ee8",
    "MAP_SKY_GUILD_DUSK2": "2d5c10489ba52caabd8874121938e5944009b356",  # MAP_SKY_GUILD_DUSK's files, gs180 script
    "MAP_SKY_GUILD_1F_CH3": "66e52c2a23991c538c74ccf56d30331e638ec187",  # MAP_SKY_GUILD_1F's files, gs181 script
    "MAP_SKY_GUILD_B1F_CH3": "1ad9c2bad3bf2edd2c14d505526de3c3c05f4329",  # MAP_SKY_GUILD_B1F's files, gs181 script
    "MAP_SKY_GUILD_B2F_CH3": "eda0a70be4c3b31d4ac155d8cb7729725c0979eb",  # MAP_SKY_GUILD_B2F's files, gs181 script
    # chapter 4 (SkyChapter4.md): V04P01A (pixel-identical to EoS's render) and the guild's maps on gs182
    "MAP_SKY_GUILD_CROSS_SECTION": "fa12ed679284c94a30b12881be0c13df1ec88cb1",
    "MAP_SKY_GUILD_B2F_CH4": "eda0a70be4c3b31d4ac155d8cb7729725c0979eb",
    "MAP_SKY_GUILD_DUSK_CH4": "2d5c10489ba52caabd8874121938e5944009b356",
    "MAP_SKY_GUILD_MESS_HALL_CH4": "bd7711459e728d24f57c4c8f52a7b2d0bba46733",
    "MAP_SKY_GUILD_CREW_ROOM_CH4": "fc916132cd6ae20d776da4882b1184c4d45155d0",
    "MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH4": "76e98d5357a793f5c84c9cc145c16c5ed71f6d12",
    # chapter 5 (SkyChapter5.md): pixel-identical to EoS's render (--compare)
    "MAP_SKY_WATERFALL": "cbb02831ed7544f33a342fd03c61c3ae5dc4b5fc",
    "MAP_SKY_WATERFALL_CAVE": "8f9b0a3596e37aae02d520c8b3622a82aa90e181",
    "MAP_SKY_WATERFALL_CAVE_DEPTHS": "83f1e4039360902b9441dd9d8ed647e431e720f1",
    "MAP_SKY_HOT_SPRING": "89b4fb58e0b0b148e4407a99c4bafc93aaf3556b",
    "MAP_SKY_WATERFALL_VISION": "82f22dfad804f8bc62d0d8c0c3d31ca7e6e77366",
    "MAP_SKY_WATERFALL_VISION_2": "d71f9d923ddb121357a67e69733ddc9a00471489",
    "MAP_SKY_HOT_SPRING_SKY": "6a5b6cfd98e869ce78cde1257990b07f9d99fb35",
    "MAP_SKY_MAROWAK_DOJO": "3a91bb9bc2c834d9dcac48f04d49078023c763fd",   # T01P03A
    "MAP_SKY_WORLD_MAP": "6c4591e801207dd8aad810c6e2534d531ba78044",  # S01P01A's level-1 panel, its first (--crop-chunks 0 0 21 14)
    "MAP_SKY_THAT_SHAPE": "d0773ef53c3e4c2959a75abf88e087d575b48496",
    "MAP_SKY_GUILD_B2F_CH5": "eda0a70be4c3b31d4ac155d8cb7729725c0979eb",  # MAP_SKY_GUILD_B2F's files, gs184 script
    "MAP_SKY_GUILD_CREW_ROOM_CH5": "fc916132cd6ae20d776da4882b1184c4d45155d0",  # MAP_SKY_GUILD_CREW_ROOM's files, gs184 script
    "MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH5": "76e98d5357a793f5c84c9cc145c16c5ed71f6d12",  # MAP_SKY_GUILD_CREW_ROOM_NIGHT's files, gs184 script
    "MAP_SKY_GUILD_WIGGLYTUFF_NIGHT_CH5": "6ae92b58e774b3692ef14bf56dd84f0e8e565c1a",  # MAP_SKY_GUILD_WIGGLYTUFF_NIGHT's files, gs184 script
    "MAP_SKY_TREASURE_TOWN_SQUARE_CH5": "fa5d27ae13a7c5874652021403e0fe7b63997839",  # MAP_SKY_TREASURE_TOWN_SQUARE's files, gs184 script
    "MAP_SKY_TREASURE_TOWN_WEST_CH5": "81af7d918c8e50932d55ec39108b37d91c6d2bc8",  # MAP_SKY_TREASURE_TOWN_WEST's files, gs184 script
    "MAP_SKY_GUILD_B1F_CH6": "1ad9c2bad3bf2edd2c14d505526de3c3c05f4329",  # MAP_SKY_GUILD_B1F's files, gs185 script
    "MAP_SKY_GUILD_B2F_CH6": "eda0a70be4c3b31d4ac155d8cb7729725c0979eb",  # MAP_SKY_GUILD_B2F's files, gs185 script
    "MAP_SKY_GUILD_CREW_ROOM_CH6": "fc916132cd6ae20d776da4882b1184c4d45155d0",  # MAP_SKY_GUILD_CREW_ROOM's files, gs185 script
    "MAP_SKY_BEACH_CAVE_PIT_CH6": "2bbd99456894fa93b1e55bee693fa65485559a83",  # MAP_SKY_BEACH_CAVE_PIT's files, gs185 script
    "MAP_SKY_GUILD_CROSS_SECTION_CH6": "fa12ed679284c94a30b12881be0c13df1ec88cb1",  # MAP_SKY_GUILD_CROSS_SECTION's files, gs185 script
    "MAP_SKY_APPLE_WOODS": "21dfb8aa8dc85c253f4cdd78493cc545bd3ddf9e",  # EoS D05P11A, pixel-identical to EoS (--compare)
    "MAP_SKY_APPLE_WOODS_DEPTHS": "470efc27ec74a48830351dffb21d77f2e89fca02",  # EoS D05P31A, pixel-identical to EoS (--compare)
    "MAP_SKY_SPINDA_CAFE": "71513e7a87d49938f2621eb2f19148fb9f54696f",  # EoS P01P04A, pixel-identical to EoS (--compare)
    "MAP_SKY_SPINDA_CAFE_EV": "71513e7a87d49938f2621eb2f19148fb9f54696f",  # MAP_SKY_SPINDA_CAFE's files, gs194 script (the café's story)
    "MAP_SKY_CROSSROADS_CAFE": "033dd2d461d4f39ecbe24547d43f375b15237018",  # EP0103A: the crossroads with the café's stairs (EoS P01P03A art), gs194 script
    "MAP_SKY_CROSSROADS_OPEN": "033dd2d461d4f39ecbe24547d43f375b15237018",  # EP0103A, gs181 script (from (6, 4))
    "MAP_SKY_HOT_SPRING_CH3": "89b4fb58e0b0b148e4407a99c4bafc93aaf3556b",  # MAP_SKY_HOT_SPRING's files, gs181 script
    "MAP_SKY_GUILD_B1F_CH6B": "1ad9c2bad3bf2edd2c14d505526de3c3c05f4329",  # MAP_SKY_GUILD_B1F's files, gs186 script
    "MAP_SKY_GUILD_B2F_CH6B": "eda0a70be4c3b31d4ac155d8cb7729725c0979eb",  # MAP_SKY_GUILD_B2F's files, gs186 script
    "MAP_SKY_GUILD_CREW_ROOM_CH6B": "fc916132cd6ae20d776da4882b1184c4d45155d0",  # MAP_SKY_GUILD_CREW_ROOM's files, gs186 script
    "MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH6B": "76e98d5357a793f5c84c9cc145c16c5ed71f6d12",  # MAP_SKY_GUILD_CREW_ROOM_NIGHT's files, gs186 script
    "MAP_SKY_GUILD_MESS_HALL_CH6B": "bd7711459e728d24f57c4c8f52a7b2d0bba46733",  # MAP_SKY_GUILD_MESS_HALL's files, gs186 script
    "MAP_SKY_GUILD_WIGGLYTUFF_NIGHT_CH6B": "6ae92b58e774b3692ef14bf56dd84f0e8e565c1a",  # MAP_SKY_GUILD_WIGGLYTUFF_NIGHT's files, gs186 script
    "MAP_SKY_GUILD_WIGGLYTUFF_CH3": "a2439888ee8aa22c87a13ccfeb85f15aed0362d6",  # MAP_SKY_GUILD_WIGGLYTUFF's files, gs181 script
    "MAP_SKY_GUILD_MESS_HALL_CH3": "bd7711459e728d24f57c4c8f52a7b2d0bba46733",  # MAP_SKY_GUILD_MESS_HALL's files, gs181 script
    "MAP_SKY_GUILD_CREW_ROOM_CH3": "fc916132cd6ae20d776da4882b1184c4d45155d0",  # MAP_SKY_GUILD_CREW_ROOM's files, gs181 script
    "MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH3": "76e98d5357a793f5c84c9cc145c16c5ed71f6d12",  # MAP_SKY_GUILD_CREW_ROOM_NIGHT's files, gs181 script
    "MAP_SKY_BEACH_DAY_CH3": "53315bf6d8248b1c1a8f9c384056ce18cc620e84",  # MAP_SKY_BEACH_DAY's files, gs181 script
    # chapter 7 (documentation/Features/SkyChapter7.md)
    "MAP_SKY_CRAGGY_COAST": "c6123b94b10778a2964cf12fe5864d1ccea6d5e0",  # EoS D06P11A, pixel-identical to EoS (--compare)
    "MAP_SKY_MT_HORN": "7e4d28276d509f98204c10cf630acaa2db2c8242",  # EoS D07P11A, pixel-identical to EoS (--compare)
    "MAP_SKY_GUILD_B2F_CH7": "eda0a70be4c3b31d4ac155d8cb7729725c0979eb",  # MAP_SKY_GUILD_B2F's files, gs187 script
    "MAP_SKY_GUILD_MESS_HALL_CH7": "bd7711459e728d24f57c4c8f52a7b2d0bba46733",  # MAP_SKY_GUILD_MESS_HALL's files, gs187 script
    "MAP_SKY_GUILD_CREW_ROOM_CH7": "fc916132cd6ae20d776da4882b1184c4d45155d0",  # MAP_SKY_GUILD_CREW_ROOM's files, gs187 script
    "MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH7": "76e98d5357a793f5c84c9cc145c16c5ed71f6d12",  # MAP_SKY_GUILD_CREW_ROOM_NIGHT's files, gs187 script
    "MAP_SKY_WORLD_MAP_CH7": "6c4591e801207dd8aad810c6e2534d531ba78044",  # MAP_SKY_WORLD_MAP's files, gs187 script
    "MAP_SKY_TIME_GEAR_LAKE_CH7": "6bf2f338c22708e2ff1c9ab0d599e98167ceee7c",  # MAP_SKY_TIME_GEAR_LAKE's files, gs187 script
    "MAP_SKY_GROVYLE_CLOSEUP_CH7": "47d2d5fd95bbe941ffbb3a22b1e26cbedee874bc",  # MAP_SKY_GROVYLE_CLOSEUP's files, gs187 script
    "MAP_SKY_CRAGGY_COAST_CH3": "c6123b94b10778a2964cf12fe5864d1ccea6d5e0",  # MAP_SKY_CRAGGY_COAST's files, gs181 script (the camp)
    "MAP_SKY_MT_HORN_CH3": "7e4d28276d509f98204c10cf630acaa2db2c8242",  # MAP_SKY_MT_HORN's files, gs181 script (the camp)
    # chapter 8 (documentation/Features/SkyChapter8.md)
    "MAP_SKY_BASE_CAMP": "60638c1cbd8dbbb622c9bcf756eb932bd51f4c49",  # EoS D08P11A, pixel-identical to EoS (--compare)
    "MAP_SKY_FOGGY_FOREST_END": "8c956f7734f393a9842847e58ed24895f797c256",  # EoS P03P01A (P03P02A's too), pixel-identical to EoS (--compare)
    "MAP_SKY_FOGBOUND_LAKE_VIEW": "32c0e7e4a0887791708bcc5cc11dc2bf4dc59f9b",  # EoS V09P04A, pixel-identical to EoS (--compare)
    "MAP_SKY_BASE_CAMP_CH3": "60638c1cbd8dbbb622c9bcf756eb932bd51f4c49",  # MAP_SKY_BASE_CAMP's files, gs181 script (the camp)
    # chapter 9 (documentation/Features/SkyChapter9.md)
    "MAP_SKY_STEAM_CAVE": "574cf5a97a4dfae52c95a7eb9ab0f54758ccd0b3",  # EoS D09P11A, pixel-identical to EoS (--compare)
    "MAP_SKY_UPPER_STEAM_CAVE": "93d2e3fb53be2e4479cab43f1afaa6f523dd3d82",  # EoS D10P21A: rest stop, drawn with its dungeon tileset (--dungeon)
    "MAP_SKY_STEAM_CAVE_PEAK": "895c38b4caba014e2f22e039939d04a9abac1a1c",  # EoS D10P41A, pixel-identical to EoS (--compare)
    "MAP_SKY_FOGBOUND_LAKE": "e3b3967c94973e5511385d02b8b710fda10b3e59",  # EoS P04P01C, pixel-identical to EoS (--compare)
    "MAP_SKY_FOGBOUND_LAKE_GEYSERS": "89eb3b0f74bbc8dc3540c23380e10a0499f77ae8",  # EoS V10P01C, pixel-identical to EoS (--compare)
    "MAP_SKY_FOGBOUND_LAKE_TIME_GEAR": "4af3e7cca6d030e19b1df3216323d2bf59ced976",  # EoS V10P03C, pixel-identical to EoS (--compare)
    "MAP_SKY_FOGGY_FOREST_END_CH9": "8c956f7734f393a9842847e58ed24895f797c256",  # MAP_SKY_FOGGY_FOREST_END's files, gs189 script
    "MAP_SKY_STEAM_CAVE_CH3": "574cf5a97a4dfae52c95a7eb9ab0f54758ccd0b3",  # MAP_SKY_STEAM_CAVE's files, gs181 script (the free roam)
    "MAP_SKY_UPPER_STEAM_CAVE_CH3": "93d2e3fb53be2e4479cab43f1afaa6f523dd3d82",  # EoS D10P21A: rest stop, drawn with its dungeon tileset (--dungeon), the free roam
    # chapter 10 (documentation/Features/SkyChapter10.md)
    "MAP_SKY_GUILD_ENTRANCE_NIGHT": "f3116e65eee6df33633f2a77d95088ca54b11cd2",  # EoS G01P01C, pixel-identical to EoS (--compare)
    "MAP_SKY_GUILD_CREW_ROOM_CH10": "fc916132cd6ae20d776da4882b1184c4d45155d0",  # MAP_SKY_GUILD_CREW_ROOM's files, gs190 script
    "MAP_SKY_GUILD_B2F_CH10": "eda0a70be4c3b31d4ac155d8cb7729725c0979eb",  # MAP_SKY_GUILD_B2F's files, gs190 script
    "MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH10": "76e98d5357a793f5c84c9cc145c16c5ed71f6d12",  # MAP_SKY_GUILD_CREW_ROOM_NIGHT's files, gs190 script
    "MAP_SKY_TREASURE_TOWN_WEST_CH10": "81af7d918c8e50932d55ec39108b37d91c6d2bc8",  # MAP_SKY_TREASURE_TOWN_WEST's files, gs190 script
    "MAP_SKY_GUILD_MESS_HALL_CH10": "bd7711459e728d24f57c4c8f52a7b2d0bba46733",  # MAP_SKY_GUILD_MESS_HALL's files, gs190 script
    "MAP_SKY_TIME_FLOW_CH10": "603a05db6248ae0e445aae2a297440421dfe85bc",  # MAP_SKY_TIME_FLOW's files, gs190 script
    "MAP_SKY_STEAM_CAVE_PEAK_CH10": "895c38b4caba014e2f22e039939d04a9abac1a1c",  # MAP_SKY_STEAM_CAVE_PEAK's files, gs190 script
    "MAP_SKY_FOGBOUND_LAKE_CH10": "e3b3967c94973e5511385d02b8b710fda10b3e59",  # MAP_SKY_FOGBOUND_LAKE's files, gs190 script
    "MAP_SKY_GROVYLE_CLOSEUP_CH10": "47d2d5fd95bbe941ffbb3a22b1e26cbedee874bc",  # MAP_SKY_GROVYLE_CLOSEUP's files, gs190 script
    "MAP_SKY_TIME_FLOW_CH9": "603a05db6248ae0e445aae2a297440421dfe85bc",  # MAP_SKY_TIME_FLOW's files, gs189 script
    # chapter 10b (documentation/Features/SkyChapter10b.md)
    "MAP_SKY_AMP_PLAINS": "14d08f660c2dcad826b45963e79273f8ba293bd2",  # EoS D11P11A (ED1111A)
    "MAP_SKY_FAR_AMP_PLAINS": "96f53472893c04964d1f3c083899a349b25d6dfe",  # EoS D12P21A: rest stop, drawn with its dungeon tileset (--dungeon)
    "MAP_SKY_AMP_CLEARING": "46365846b3f80fd73fbe3d15e525014a1b448851",  # EoS D12P41A (ED1241A)
    "MAP_SKY_GUILD_B2F_CH10B": "eda0a70be4c3b31d4ac155d8cb7729725c0979eb",  # MAP_SKY_GUILD_B2F's files, gs191 script
    "MAP_SKY_GUILD_B1F_CH10B": "1ad9c2bad3bf2edd2c14d505526de3c3c05f4329",  # MAP_SKY_GUILD_B1F's files, gs191 script
    "MAP_SKY_GUILD_ENTRANCE_DAY_CH10B": "a151dc60957ebd7ba9e657310acd78b296880141",  # MAP_SKY_GUILD_ENTRANCE_DAY's files, gs191 script
    "MAP_SKY_TREASURE_TOWN_WEST_CH10B": "81af7d918c8e50932d55ec39108b37d91c6d2bc8",  # MAP_SKY_TREASURE_TOWN_WEST's files, gs191 script
    "MAP_SKY_BEACH_DAY_CH10B": "53315bf6d8248b1c1a8f9c384056ce18cc620e84",  # MAP_SKY_BEACH_DAY's files, gs191 script
    "MAP_SKY_FAR_AMP_PLAINS_CH3": "96f53472893c04964d1f3c083899a349b25d6dfe",  # EoS D12P21A: rest stop, drawn with its dungeon tileset (--dungeon), the free roam
    # chapter 11 (documentation/Features/SkyChapter11.md)
    "MAP_SKY_NORTHERN_DESERT": "9d177b6b59b8875cb02bea41803c3dd6d58938d4",  # EoS D13P11A (ED1311A)
    "MAP_SKY_QUICKSAND_CAVE_WAY_IN": "fc2e60b70a50a3ae3725c54b26715e09366c760d",  # EoS D14P11A (ED1411A), its palette animation kept
    "MAP_SKY_GUILD_B1F_CH11": "1ad9c2bad3bf2edd2c14d505526de3c3c05f4329",  # MAP_SKY_GUILD_B1F's files, gs192 script
    "MAP_SKY_TREASURE_TOWN_SQUARE_CH11": "fa5d27ae13a7c5874652021403e0fe7b63997839",  # MAP_SKY_TREASURE_TOWN_SQUARE's files, gs192 script
    "MAP_SKY_CROSSROADS_CH11": "033dd2d461d4f39ecbe24547d43f375b15237018",  # MAP_SKY_CROSSROADS_OPEN's files, gs192 script
    "MAP_SKY_WORLD_MAP_CH11": "6c4591e801207dd8aad810c6e2534d531ba78044",  # MAP_SKY_WORLD_MAP's files, gs192 script
    "MAP_SKY_GUILD_B2F_CH11": "eda0a70be4c3b31d4ac155d8cb7729725c0979eb",  # MAP_SKY_GUILD_B2F's files, gs192 script
    "MAP_SKY_WORLD_MAP_2": "e833440befc62b2b1a0612d53dbf134a834b7397",  # EoS S01P01A's level-2 panel (--crop-chunks 21 0 21 14)
    "MAP_SKY_WORLD_MAP_3": "90135c39fc17aae88ea45dc4e3d4d212186ae98f",  # EoS S01P01A's level-3 panel (--crop-chunks 0 14 21 14)
    "MAP_SKY_WORLD_MAP_4": "6292369d46c94eaf0414dd34e3c3687157b297eb",  # EoS S01P01A's level-4 panel (--crop-chunks 21 14 21 14)
    "MAP_SKY_QUICKSAND_CAVE": "f88c5f460ca04e9d34c199d6ba7f4bf6e478a07b",  # EoS D14P12A (ED1412A; --crop-chunks 5 1 13 12, its sand BPA animated)
    "MAP_SKY_UNDERGROUND_LAKE": "c0582dc7c39ee59aeee3cd5b76a126f70e185c09",  # EoS D15P41A (ED1541A)
    "MAP_SKY_UNDERGROUND_LAKE_VIEW": "fa498c9d0da7b267e1998eafd97f016904c3fd63",  # EoS V14P03A (EV1403A)
    "MAP_SKY_UNDERGROUND_LAKE_VIEW_2": "2f9a24ae41b8c0fcc6bcc4f01d20616cb24503e0",  # EoS V14P04A (EV1404A)
    "MAP_SKY_QUICKSAND_REST_STOP": "8928dc36e8e32d990b554e9635d4f8a29c3aba01",  # EoS D15P21A: rest stop, drawn with its dungeon tileset (--dungeon)
    "MAP_SKY_QUICKSAND_REST_STOP_CH3": "8928dc36e8e32d990b554e9635d4f8a29c3aba01",  # EoS D15P21A: rest stop, drawn with its dungeon tileset (--dungeon), the free roam
    "MAP_SKY_WATERFALL_CH11": "cbb02831ed7544f33a342fd03c61c3ae5dc4b5fc",  # MAP_SKY_WATERFALL's files, gs192 script
    # chapter 12 (documentation/Features/SkyChapter12.md)
    "MAP_SKY_CRYSTAL_CAVE": "5e59033d8ccb69adb30d22d22505df36d9d65b25",  # EoS D16P11A (ED1611A), pixel-identical to EoS (--compare)
    "MAP_SKY_CRYSTAL_CAVE_DEPTHS": "ad1c61ed5b94b4ed713a9805f9733f868e23dcc7",  # EoS D16P31A (ED1631A), pixel-identical to EoS (--compare)
    "MAP_SKY_CRYSTAL_CROSSING": "c872be258377277ad3ac650989f34561f1a67aa1",  # EoS D17P11A (ED1711A), pixel-identical to EoS (--compare)
    "MAP_SKY_CRYSTAL_LAKE_PATH": "9591b0de5331aac0e30f8fd58dab4a9ee77df810",  # EoS D17P31A (ED1731A), pixel-identical to EoS (--compare)
    "MAP_SKY_CRYSTAL_LAKE_PATH_2": "8ebe4d0c5d193d15cc473f49f23998d63894dcaf",  # EoS D17P32A (ED1732A), pixel-identical to EoS (--compare)
    "MAP_SKY_CRYSTAL_LAKE_PATH_3": "7df64be9883d45d1429906cccd35fe33173ca768",  # EoS D17P33A (ED1733A), pixel-identical to EoS (--compare)
    "MAP_SKY_CRYSTAL_LAKE_PATH_4": "21289ae55da19ebf9b143bae698ea1f064e3e607",  # EoS D17P34A (ED1734A), pixel-identical to EoS (--compare)
    "MAP_SKY_CRYSTAL_LAKE": "da5627d189a2ee91d4aa5b5e4eca9a0546e3b49b",  # EoS D17P45A (ED1745A), pixel-identical to EoS (--compare)
    "MAP_SKY_CRYSTAL_CAVE_VIEW": "24ca44fbe0f5bff51e5228e6e70440fd3112676c",  # EoS V15P01A (EV1501A), pixel-identical to EoS (--compare)
    "MAP_SKY_CRYSTAL_LAKE_VIEW": "a37a56a8ad9695f773b6ecbb2d8698e88283d2a6",  # EoS V15P02A (EV1502A), pixel-identical to EoS (--compare)
    "MAP_SKY_CRYSTAL_LAKE_VIEW_2": "a37a56a8ad9695f773b6ecbb2d8698e88283d2a6",  # EoS V15P03A: EV1503A is EV1502A, MAP_SKY_CRYSTAL_LAKE_VIEW's files
    "MAP_SKY_CAPTURE_VIEW": "4e10d31918c54b5826500a130311aa41ea833f9a",  # EoS V16P02A, pixel-identical to EoS (--compare)
    "MAP_SKY_FUTURE_VIEW": "6a2d6a3ad11d365486f963cff48ddea4f6e6d401",  # EoS V17P03A, pixel-identical to EoS (--compare)
    "MAP_SKY_FUTURE_CLIFFS": "5fbbf8850b007d359d089d27a596ff1c601d5655",  # EV1702A, gs196
    "MAP_SKY_FUTURE_THRONE": "45d73c275a01fe2e5013cc23a234b890e5bca7c9",  # EP0501A, gs196
    "MAP_SKY_FUTURE_JAIL": "56b8227972dc6a7faa9f69bf9ca5c87101edb6db",  # EP0502A, gs196
    "MAP_SKY_FUTURE_JAIL_OPEN": "4fdcd9544151da62210ba4f04f53eb5cb539154f",  # EP0502A, gs196
    "MAP_SKY_STOCKADE": "c0ced6651e258b171df506efa32a5c276a1d2152",  # EP0503A, gs196
    "MAP_SKY_STOCKADE_EXIT": "4d2bb469ac226328d02ec0ce35f7dfa6c78ee4b8",  # EP0504A, gs196
    "MAP_SKY_CHASM_CAVE_WAY_IN": "094ee0b6695565f2a2fcdc5d5bea8d90f72f5e9e",  # ED1811A, gs196
    "MAP_SKY_DARK_HILL_WAY_IN": "db1c18f0b154c7ee0ff36dbb2920d011c3c3fd14",  # ED1911A, gs198
    "MAP_SKY_SEALED_RUIN_WAY_IN": "359d24abff030e8b7e183148183eabf52a42cbe0",  # ED2011A, gs198
    "MAP_SKY_SEALED_RUIN_HALL": "d3668611f3301eb47b64880eb8d7dbd179d357e2",  # EoS D21P21A: rest stop, drawn with its dungeon tileset (--dungeon)
    "MAP_SKY_SEALED_RUIN_PIT": "7b05d4c21670c0d2a9d04f5cd4d9dce5123aa5a4",  # ED2141A, gs198
    "MAP_SKY_FUTURE_CAPTIVES": "ce00f50bbe54dfd713b8f155b4d5a3d7c4ac73c0",  # EP0601A, gs198
    "MAP_SKY_FUTURE_HIDEOUT": "9e7f81ca15266a64679049f36574ffc20dfd240c",  # EP0701A, gs197
    "MAP_SKY_DUSK_FOREST_WAY_IN": "217653bdc69cc6cf4c24d2c2a148cb34d3e5062b",  # ED2211A, gs197
    "MAP_SKY_DUSK_FOREST_CLEARING": "3f2e5e7d4e885b50a2b7503e7df4f785fcf95181",  # EP0801A, gs197
    "MAP_SKY_DEEP_DUSK_FOREST_WAY_IN": "bdc4f1076227ca77aa3e6049727348546acbf8a6",  # ED2311A, gs197
    "MAP_SKY_PASSAGE_OF_TIME": "cfa0d2fe78d0bae8d5acb22adca354c38cd7343a",  # EP0901A, gs197
    "MAP_SKY_DIALGA_EYES": "a8685199335c9cccf5689f5f38ab382c2f9610cd",  # EV1901A, gs197
    "MAP_SKY_DIALGA_CLIFF": "21316a0f6dd72a01570e99ffe185dd806627c3c2",  # EV1902A, gs197
    "MAP_SKY_DIALGA_BLAST": "6b7d6479b3a2820dc5dd751972404d15a68490a0",  # EV1903A, gs197
    "MAP_SKY_DIALGA_FAN": "ed51c0b40177f87f1b0a1a7d6db981d502fb79ac",  # EV1904A, gs197
    "MAP_SKY_DIALGA_CHARGE": "a6f230b3ff36db61060911a84a872982769ea8dc",  # EV1905A, gs197
    "MAP_SKY_TIME_BREAKS": "385d6aa045136b5107f98cad5b5e675bfc0e9bb9",  # EV1906A, gs197
    "MAP_SKY_FUTURE_CLIFFS_CH15": "5fbbf8850b007d359d089d27a596ff1c601d5655",  # MAP_SKY_FUTURE_CLIFFS's files, gs197 script
    "MAP_SKY_FUTURE_THRONE_CH15": "45d73c275a01fe2e5013cc23a234b890e5bca7c9",  # MAP_SKY_FUTURE_THRONE's files, gs197 script
    "MAP_SKY_CAPTURE_VIEW_CH15": "4e10d31918c54b5826500a130311aa41ea833f9a",  # MAP_SKY_CAPTURE_VIEW's files, gs197 script
    "MAP_SKY_BRINE_CAVE_WAY_IN": "717db48855c33241db22f8a5381bdda1b7253629",  # chapter 16, gs199
    "MAP_SKY_BRINE_CAVE_DEPTHS": "fe3954f2ae526b65dce26b14f93ad58800837aeb",  # chapter 16, gs199
    "MAP_SKY_SHARPEDO_BLUFF_DUSK": "bf35fb44b91a4cdeeea8f12e43491fb9e94ff1a9",  # chapter 16, gs199
    "MAP_SKY_SHARPEDO_BLUFF_NIGHT": "51409d00c0c8fa51c45ea1b04b33ad5a89560c78",  # chapter 16, gs199
    "MAP_SKY_BLUFF_INSIDE": "f0266bf504a05b55b38d4aa3368ec0946494e6d5",  # chapter 16, gs199
    "MAP_SKY_BLUFF_INSIDE_NIGHT": "918078094d8d50f861e59fa8115bd144f84198fc",  # chapter 16, gs199
    "MAP_SKY_HOT_SPRING_CH16": "9d24efd5111b7615bb671c64c8a6eb6df106acab",  # chapter 16, gs199
    "MAP_SKY_BEACH_SKY_CH16": "ca44cbe2618567ad882316447fb09c6cf26d6b57",  # chapter 16, gs199
    "MAP_SKY_GUILD_VIEW_CH16": "171af42fa1cfa02e58fa4a6df575bdb3936a1842",  # chapter 16, gs199
    "MAP_SKY_BRINE_VIEW": "ad5263284673b11904738301eedc77cf987a7d67",  # chapter 16, gs199
    "MAP_SKY_BLUFF_VIEW_CH16": "dcd039a9069438959e2e04b3f661594b86cdc9ec",  # chapter 16, gs199
    "MAP_SKY_BLUFF_VIEW_2": "b404a802986d0da701ac92deb11a333e2cf2eb39",  # chapter 16, gs199
    "MAP_SKY_BLUFF_VIEW_3": "0c888063dcc2ceb5a5e39edced0a8e92a0da2f39",  # chapter 16, gs199
    "MAP_SKY_BEACH_CH16": "53315bf6d8248b1c1a8f9c384056ce18cc620e84",  # chapter 16, gs199
    "MAP_SKY_DARK_HILL_WAY_IN_CH16": "db1c18f0b154c7ee0ff36dbb2920d011c3c3fd14",  # chapter 16, gs199
    "MAP_SKY_PASSAGE_CH16": "cfa0d2fe78d0bae8d5acb22adca354c38cd7343a",  # chapter 16, gs199
    "MAP_SKY_GUILD_ENTRANCE_CH17": "1b00d96b3ee21c83806269c43fbf5b2486df2e60",  # MAP_SKY_GUILD_ENTRANCE's files, gs200 script
    "MAP_SKY_GUILD_B2F_CH17": "eda0a70be4c3b31d4ac155d8cb7729725c0979eb",  # MAP_SKY_GUILD_B2F's files, gs200 script
    "MAP_SKY_TREASURE_TOWN_SQUARE_CH17": "fa5d27ae13a7c5874652021403e0fe7b63997839",  # MAP_SKY_TREASURE_TOWN_SQUARE's files, gs200 script
    "MAP_SKY_HOT_SPRING_CH17": "89b4fb58e0b0b148e4407a99c4bafc93aaf3556b",  # MAP_SKY_HOT_SPRING's files, gs200 script
    "MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH17": "76e98d5357a793f5c84c9cc145c16c5ed71f6d12",  # MAP_SKY_GUILD_CREW_ROOM_NIGHT's files, gs200 script
    "MAP_SKY_GUILD_B2F_CH18": "eda0a70be4c3b31d4ac155d8cb7729725c0979eb",  # MAP_SKY_GUILD_B2F_CH13's files, gs201 script
    "MAP_SKY_BEACH_DUSK_CH18": "4d9006dbbf6bbeda9d33d2b28791f9ba22b83609",  # MAP_SKY_BEACH_DUSK's files, gs201 script
    "MAP_SKY_CROSSROADS_CH18": "da304da2ab7aa2612d5dd7cbc57ab576a87dec26",  # MAP_SKY_CROSSROADS's files, gs201 script
    "MAP_SKY_CROSSROADS_CAFE_CH18": "033dd2d461d4f39ecbe24547d43f375b15237018",  # MAP_SKY_CROSSROADS_CAFE's files, gs201 script
    "MAP_SKY_TREASURE_TOWN_SQUARE_CH18": "fa5d27ae13a7c5874652021403e0fe7b63997839",  # MAP_SKY_TREASURE_TOWN_SQUARE_CH14's files, gs201 script
    "MAP_SKY_TREASURE_TOWN_WEST_CH18": "81af7d918c8e50932d55ec39108b37d91c6d2bc8",  # MAP_SKY_TREASURE_TOWN_WEST's files, gs201 script
    "MAP_SKY_SHARPEDO_BLUFF_CH18": "3ca2a23e0922abab3a8d7bcbf426306c8533ea07",  # MAP_SKY_SHARPEDO_BLUFF's files, gs201 script
    "MAP_SKY_BLUFF_INSIDE_CH18": "f0266bf504a05b55b38d4aa3368ec0946494e6d5",  # MAP_SKY_BLUFF_INSIDE's files, gs201 script
    "MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH18": "76e98d5357a793f5c84c9cc145c16c5ed71f6d12",  # MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH13's files, gs201 script
    "MAP_SKY_STEAM_CAVE_CH16": "895c38b4caba014e2f22e039939d04a9abac1a1c",  # chapter 16, gs199
    "MAP_SKY_TREASURE_TOWN_SQUARE_CH16": "fa5d27ae13a7c5874652021403e0fe7b63997839",  # chapter 16, gs199
    "MAP_SKY_WATERFALL_VISION_CH16": "82f22dfad804f8bc62d0d8c0c3d31ca7e6e77366",  # chapter 16, gs199
    "MAP_SKY_WATERFALL_VISION_2_CH16": "d71f9d923ddb121357a67e69733ddc9a00471489",  # chapter 16, gs199
    "MAP_SKY_SHARPEDO_BLUFF_CH16": "3ca2a23e0922abab3a8d7bcbf426306c8533ea07",  # chapter 16, gs199
    "MAP_SKY_WATERFALL_CH16": "cbb02831ed7544f33a342fd03c61c3ae5dc4b5fc",  # chapter 16, gs199
    "MAP_SKY_FUTURE_VIEW_CH14": "6a2d6a3ad11d365486f963cff48ddea4f6e6d401",  # MAP_SKY_FUTURE_VIEW's files, gs196 script
    "MAP_SKY_TREASURE_TOWN_SQUARE_CH14": "fa5d27ae13a7c5874652021403e0fe7b63997839",  # MAP_SKY_TREASURE_TOWN_SQUARE's files, gs196 script
    "MAP_SKY_GUILD_B2F_CH13": "eda0a70be4c3b31d4ac155d8cb7729725c0979eb",  # MAP_SKY_GUILD_B2F's files, gs195 script
    "MAP_SKY_TREASURE_TOWN_SQUARE_CH13": "fa5d27ae13a7c5874652021403e0fe7b63997839",  # MAP_SKY_TREASURE_TOWN_SQUARE's files, gs195 script
    "MAP_SKY_CRYSTAL_CAVE_CH13": "5e59033d8ccb69adb30d22d22505df36d9d65b25",  # MAP_SKY_CRYSTAL_CAVE's files, gs195 script
    "MAP_SKY_GUILD_SUNFLORA_ROOM_CH13": "e0e6eacd603c1bf74486a0ce35bab844523a97ef",  # MAP_SKY_GUILD_SUNFLORA_ROOM's files, gs195 script
    "MAP_SKY_CROSSROADS_CH13": "da304da2ab7aa2612d5dd7cbc57ab576a87dec26",  # MAP_SKY_CROSSROADS's files, gs195 script
    "MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH13": "76e98d5357a793f5c84c9cc145c16c5ed71f6d12",  # MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH3's files, gs195 script
    "MAP_SKY_WORLD_MAP_5": "bd5c3c003ef3e00a2f2c9cfa1679779afff843a1",  # EoS S01P01A's level-5 panel (--crop-chunks 0 28 21 14)
    "MAP_SKY_GUILD_B2F_CH12": "eda0a70be4c3b31d4ac155d8cb7729725c0979eb",  # MAP_SKY_GUILD_B2F's files, gs193 script
    "MAP_SKY_GUILD_B1F_CH12": "1ad9c2bad3bf2edd2c14d505526de3c3c05f4329",  # MAP_SKY_GUILD_B1F's files, gs193 script
    "MAP_SKY_GUILD_CREW_ROOM_CH12": "fc916132cd6ae20d776da4882b1184c4d45155d0",  # MAP_SKY_GUILD_CREW_ROOM's files, gs193 script
    "MAP_SKY_UNDERGROUND_LAKE_CH12": "c0582dc7c39ee59aeee3cd5b76a126f70e185c09",  # MAP_SKY_UNDERGROUND_LAKE's files, gs193 script
    "MAP_SKY_WORLD_MAP_CH9": "6c4591e801207dd8aad810c6e2534d531ba78044",  # MAP_SKY_WORLD_MAP's files, gs189 script
    "MAP_SKY_WORLD_MAP_PEAK": "6c4591e801207dd8aad810c6e2534d531ba78044",  # MAP_SKY_WORLD_MAP's files, gs208 script
    "MAP_SKY_MOONLIT_SEA": "a48461208fb1cc88f15c361f9299444459dd2fe2",  # chapter 18
    "MAP_SKY_SHORE_NIGHT": "2f570dbfed549be7a1facd5027c66da3b5bae4e1",  # chapter 18
    "MAP_SKY_SHORE_NIGHT_CH19": "2f570dbfed549be7a1facd5027c66da3b5bae4e1",  # chapter 19
    "MAP_SKY_BRINE_PATTERN": "5ce9237a59f5d33109e569c7995855d765620735",  # chapter 18
    "MAP_SKY_BRINE_PATTERN_CH19": "5ce9237a59f5d33109e569c7995855d765620735",  # chapter 19
    "MAP_SKY_BRINE_ALTAR": "3c3330f7a4f6be69786c6b6c388a1055f1d1cdec",  # chapter 18
    "MAP_SKY_BRINE_CAVE_MOUTH": "6130c5a6f37e652b8065c7e123f468e6ace063a5",  # chapter 18
    "MAP_SKY_LOWER_BRINE_STOP": "2fcc2d2ef407ebf76c71d9ce5e7218142d6dba24",  # EoS D26P21A: rest stop, drawn with its dungeon tileset (--dungeon)
    "MAP_SKY_BRINE_PIT_WAY": "58624be134f60032ee72b2a591378db4c40903c1",  # chapter 18
    "MAP_SKY_BRINE_PIT_ARENA": "ff0583cd5ea502735b639b753365080b81c44ccf",  # chapter 18
    "MAP_SKY_LAPRAS_SHORE": "afcebdb574cd69ae2e67d8d3955e66a19aa55f95",  # chapter 18
    "MAP_SKY_BEACH_DUSK_CH18B": "4d9006dbbf6bbeda9d33d2b28791f9ba22b83609",  # chapter 18
    "MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH18B": "76e98d5357a793f5c84c9cc145c16c5ed71f6d12",  # chapter 18
    "MAP_SKY_GUILD_B2F_CH18B": "eda0a70be4c3b31d4ac155d8cb7729725c0979eb",  # chapter 18
    "MAP_SKY_NIGHT_SEA_CH19": "92b81bf5a9ee6234be1ee3e1ce47a4b2764a8c7f",  # chapter 19
    "MAP_SKY_DAY_SEA_CH19": "89b6a40d5d0e95b0fb4c0404c80a25eb131d6bbf",  # chapter 19
    "MAP_SKY_LAPRAS_SIDE_CH19": "ac63c272dade51f819867a835ff726dfc403df8c",  # chapter 19
    "MAP_SKY_CALM_SEA_CH19": "9d43fa97b5e585dd84a5c5b3c2f7128a4c97c824",  # chapter 19
    "MAP_SKY_HIDDEN_LAND_FAR_CH19": "152ac64cfe4e53a937a701553190c1112a4bbe4f",  # chapter 19
    "MAP_SKY_HIDDEN_LAND_CLIFF_CH19": "a4235a13f65942c552e1e3dbddd0b64eca630b7c",  # chapter 19
    "MAP_SKY_SEA_HORIZON_CH19": "682c705343f8f3bbe7fdd456672298ff35e488bd",  # chapter 19
    "MAP_SKY_HIDDEN_LAND": "3f7c3e7880d20e945788f2fbba417ba4d647596d",  # chapter 19
    "MAP_SKY_TEMPORAL_TOWER": "06192ea48f9f49ae6c508d25597221efe2957714",  # chapter 19
    "MAP_SKY_TEMPORAL_TOWER_MID": "11c5b2ee4b5c5c67975263200b65530ba9366028",  # chapter 19
    "MAP_SKY_TEMPORAL_TOWER_UP": "4070338aecd682c34b1ee52ddafc73feef6e33c5",  # chapter 19
    "MAP_SKY_TEMPORAL_TOWER_PEAK": "e8d713fa7d89acd39d95281ffcabd27176b397d3",  # chapter 19
    "MAP_SKY_TEMPORAL_SUMMIT": "1808520e8356d84ec490f3bafcb8a3f1d2640afe",  # chapter 19
    "MAP_SKY_GUILD_ENTRANCE_NIGHT_CH19": "f3116e65eee6df33633f2a77d95088ca54b11cd2",  # chapter 19
    "MAP_SKY_GUILD_B2F_NIGHT_CH19": "2c835a0418c72fe00ef0decf37a2ae6c1469df5f",  # chapter 19
    # chapters 20 and 21 (the _CH20 / _CH21 ones are aliases of another map's files)
    "MAP_SKY_RAINBOW_STONESHIP": "e29570f96f909caf148849c779ed32960b5ea327",
    "MAP_SKY_TEMPORAL_APPROACH": "55f3e8cdfb9fc3d34771d816913a82fa5f453b3b",
    "MAP_SKY_PINNACLE_APPROACH": "42a862188d61d6d496e0a2a3b6baec13aea1e360",
    "MAP_SKY_CLOUD_SEA_CH20_1": "1ea92ae2ab91a227db85d4a3c25469bb8c8218cd",
    "MAP_SKY_CLOUD_SEA_CH20_2": "b7ec6da9a57930eb4ebfe78c212f4e13bc74e232",
    "MAP_SKY_TOWER_CLOUDS_CH20": "80d5677ded934bd560b0e8df41c73a24db0190e1",
    "MAP_SKY_PINNACLE_FIELD": "fbd9a05bd3b102da841e8ed2ad1649aaaef98dc6",
    "MAP_SKY_PINNACLE_RIDGE": "de999b2ab42b08abfca018a125169d9ab6c90739",
    "MAP_SKY_RETURN_SEA": "f6d6b36f62685927ffdddfe3f904481cfa85f97f",
    "MAP_SKY_RETURN_CLOUDS": "bc87ae120504be859fa0290a5b0a8929687be4bc",
    "MAP_SKY_RETURN_SHORE": "9f2d82c6c56a3337a383e02e56bf4f4d0782a6fa",
    "MAP_SKY_RETURN_FALLS": "7a36b85e37d96f24d881427b4c836bd84140e607",
    "MAP_SKY_RETURN_TOWER": "c40f0a49e5045aaf835d4427a658ef054bde03c1",
    "MAP_SKY_RETURN_SKY": "fd9ccab2c6a5403f0d410f979c7e6446b738dceb",
    "MAP_SKY_RETURN_ISLE": "017ed1d1b3e09bed2b26a82f3878545bd6a6315f",
    "MAP_SKY_TEMPORAL_SUMMIT_CH20": "1808520e8356d84ec490f3bafcb8a3f1d2640afe",
    "MAP_SKY_DUSK_FOREST_CLEARING_CH20": "3f2e5e7d4e885b50a2b7503e7df4f785fcf95181",
    "MAP_SKY_TEMPORAL_TOWER_PEAK_CH20": "e8d713fa7d89acd39d95281ffcabd27176b397d3",
    "MAP_SKY_MT_BRISTLE_PEAK_CH20": "097954be6f699df81c779ca7831cce3c448250ea",
    "MAP_SKY_PINNACLE_APPROACH_CH21": "42a862188d61d6d496e0a2a3b6baec13aea1e360",
    "MAP_SKY_TREASURE_TOWN_SQUARE_CH21": "fa5d27ae13a7c5874652021403e0fe7b63997839",
    "MAP_SKY_TREASURE_TOWN_WEST_CH21": "81af7d918c8e50932d55ec39108b37d91c6d2bc8",
    "MAP_SKY_TOWER_CLOUDS_CH21": "80d5677ded934bd560b0e8df41c73a24db0190e1",
    "MAP_SKY_CLOUD_SEA_CH20_2_CH21": "b7ec6da9a57930eb4ebfe78c212f4e13bc74e232",
    "MAP_SKY_CLOUD_SEA_CH20_1_CH21": "1ea92ae2ab91a227db85d4a3c25469bb8c8218cd",
    "MAP_SKY_GUILD_ENTRANCE_DAY_CH21": "a151dc60957ebd7ba9e657310acd78b296880141",
    "MAP_SKY_GUILD_ENTRANCE_CH21": "1b00d96b3ee21c83806269c43fbf5b2486df2e60",
    "MAP_SKY_BEACH_DUSK_CH21": "4d9006dbbf6bbeda9d33d2b28791f9ba22b83609",
    "MAP_SKY_KRABBY_BUBBLES_CH21": "c49f4b9eb2267b37cb57b1a2ef5b2aa71aa50116",
    "MAP_SKY_KRABBY_SUNSET_CH21": "e04c17a38a6f0feec9fdf0900b96d8356bb721c0",
    "MAP_SKY_GUILD_B1F_CH21": "1ad9c2bad3bf2edd2c14d505526de3c3c05f4329",
    "MAP_SKY_WATERFALL_CH21": "cbb02831ed7544f33a342fd03c61c3ae5dc4b5fc",
    "MAP_SKY_GUILD_CREW_ROOM_NIGHT_CH21": "76e98d5357a793f5c84c9cc145c16c5ed71f6d12",
    "MAP_SKY_STEAM_CAVE_PEAK_CH21": "895c38b4caba014e2f22e039939d04a9abac1a1c",
    "MAP_SKY_FOGBOUND_LAKE_TIME_GEAR_CH21": "4af3e7cca6d030e19b1df3216323d2bf59ced976",
    "MAP_SKY_STOCKADE_CH21": "c0ced6651e258b171df506efa32a5c276a1d2152",
    "MAP_SKY_FUTURE_CAPTIVES_CH21": "ce00f50bbe54dfd713b8f155b4d5a3d7c4ac73c0",
    "MAP_SKY_GUILD_WIGGLYTUFF_CH21": "a2439888ee8aa22c87a13ccfeb85f15aed0362d6",
    "MAP_SKY_QUICKSAND_CAVE_WAY_IN_CH21": "fc2e60b70a50a3ae3725c54b26715e09366c760d",
    "MAP_SKY_CRYSTAL_CROSSING_CH21": "c872be258377277ad3ac650989f34561f1a67aa1",
    "MAP_SKY_FUTURE_HIDEOUT_CH21": "9e7f81ca15266a64679049f36574ffc20dfd240c",
    "MAP_SKY_TEMPORAL_SUMMIT_CH21": "1808520e8356d84ec490f3bafcb8a3f1d2640afe",
    # the graduation exam (documentation/Features/SkyGraduation.md)
    "MAP_SKY_MYSTIFYING_FOREST": "a5bc017d250156b78cb39dc64fde775b7971066d",
    "MAP_SKY_MYSTIFYING_CLEARING": "fb605d6952d79c89470f3ba8d8ff45e5208a984d",
    "MAP_SKY_MYSTIFYING_DEPTHS": "0e22343507b5bac08cd3bc0bc3690a133d0cc1b1",
    "MAP_SKY_LUMINOUS_SPRING": "729d8ef666581563838ba277cb4d418391270848",
    "MAP_SKY_LUMINOUS_SPRING_2": "52bf9c4e8e04804ec6bdc0bbce56281fe330fe93",
    "MAP_SKY_GUILD_B2F_GRAD": "eda0a70be4c3b31d4ac155d8cb7729725c0979eb",
    "MAP_SKY_TREASURE_TOWN_SQUARE_GRAD": "fa5d27ae13a7c5874652021403e0fe7b63997839",
    "MAP_SKY_BLUFF_INSIDE_GRAD": "f0266bf504a05b55b38d4aa3368ec0946494e6d5",
    "MAP_SKY_BLUFF_VIEW_GRAD": "dcd039a9069438959e2e04b3f661594b86cdc9ec",
    "MAP_SKY_FUTURE_VIEW_GRAD": "6a2d6a3ad11d365486f963cff48ddea4f6e6d401",
    # Sky Peak (documentation/Features/SkyPeak.md)
    "MAP_SKY_SHAYMIN_WAY": "b5a2cca51cfa51b91b4ff11d53c711b550d86a84",
    "MAP_SKY_SHAYMIN_PEAK_SKY": "db5689f7e6419f8571a0e7e0ff33c51d67a8f98f",
    "MAP_SKY_SHAYMIN_PEAK_NIGHT": "b03f561896431f2abe9b869ac63f746bfae0d44e",
    "MAP_SKY_SHAYMIN_VILLAGE": "ae4a88304c425bb0dcc0a30dd5032e7786de7c57",
    "MAP_SKY_WORLD_MAP_6": "1938981bac281a98d6079677fea3a822f1c076c8",
    "MAP_SKY_WORLD_MAP_7": "efad8ef1ebd0e19ac37e5c91d81f1367df43691c",
    "MAP_SKY_WORLD_MAP_8": "4c2b8c65719513db019292cdef9102954691b9dd",
    "MAP_SKY_BLIZZARD_ENTRY": "f9ffe7d545df49d761022d1e4df192d6dcee50a6",
    "MAP_SKY_CREVICE_PIT": "5121de9f1ae5fb9076a3defc2a55b7d53d52cdf8",
    "MAP_SKY_SURROUNDED_END": "f9c4f363b10f77d6d50d44a401c15b8176451693",
    "MAP_SKY_MIRACLE_REST": "00f2bbbef8e423f4cd2c5d90ddebb56e88de9f14",
    "MAP_SKY_MIRACLE_DEPTHS": "a931549118e37f2daf8c014188d44e2dd756ff1b",
    "MAP_SKY_CREVICE_REST": "4da909ba9ea27f2dc894c5458652db821b914374",
    "MAP_SKY_PEAK_STATION_1": "f3380f59253e284eb2562b8d1d501b89f0b075ee",
    "MAP_SKY_PEAK_STATION_2": "20cb82ac102f94aaeb838675cf9f818e2cbbdaa7",
    "MAP_SKY_PEAK_STATION_3": "1ad43fced14d6c101e3f0fe3a770102857175ed8",
    "MAP_SKY_PEAK_STATION_4": "1ad43fced14d6c101e3f0fe3a770102857175ed8",
    "MAP_SKY_PEAK_STATION_5": "d5f55ecc624cb1a19a793e8d7d106c74b0763f8a",
    "MAP_SKY_PEAK_STATION_6": "a4713bbfc2dfe8ff7e3d85edab85f4a20397d491",
    "MAP_SKY_PEAK_STATION_7": "ee3bb883986474bc8fe097c6bc6be1715ef34aba",
    "MAP_SKY_PEAK_STATION_8": "2483670badf0a4603c27e39242984f9d853e7f11",
    "MAP_SKY_PEAK_SUMMIT_WAY": "4ca79d16e1921eb14c7d3358f119631475b7ff27",
    "MAP_SKY_PEAK_SUMMIT_GROUND": "118f043e6109950b2b6b673a4028543324118201",
    "MAP_SKY_PEAK_SUMMIT_SLUDGE": "28e04ae929cac5c7c3653db2cc28df6bdbc7ab35",
    "MAP_SKY_PEAK_HAZE": "23e7356cad5332db4778530e1ede4879d75cf7df",  # weather layer: a 120x64 cut of EoS w03a, tinted (tools/make_sky_haze.py)
    "MAP_SKY_GUILD_B2F_PEAK": "eda0a70be4c3b31d4ac155d8cb7729725c0979eb",  # MAP_SKY_GUILD_B2F_CH3's files, gs208 script
    "MAP_SKY_BEACH_DAY_PEAK": "53315bf6d8248b1c1a8f9c384056ce18cc620e84",  # MAP_SKY_BEACH_DAY's files, gs208 script
    "MAP_SKY_BEACH_DUSK_PEAK": "4d9006dbbf6bbeda9d33d2b28791f9ba22b83609",  # MAP_SKY_BEACH_DUSK's files, gs208 script
    "MAP_SKY_BLUFF_NIGHT_PEAK": "918078094d8d50f861e59fa8115bd144f84198fc",  # MAP_SKY_BLUFF_INSIDE_NIGHT's files, gs208 script
    "MAP_SKY_SHARPEDO_BLUFF_PEAK": "3ca2a23e0922abab3a8d7bcbf426306c8533ea07",  # MAP_SKY_SHARPEDO_BLUFF's files, gs208 script
    "MAP_SKY_CROSSROADS_PEAK": "da304da2ab7aa2612d5dd7cbc57ab576a87dec26",
    "MAP_SKY_SPINDA_CAFE_PEAK": "71513e7a87d49938f2621eb2f19148fb9f54696f",
    "MAP_SKY_BLUFF_INSIDE_PEAK": "f0266bf504a05b55b38d4aa3368ec0946494e6d5",
}

STREAM_MAX_TILES = 4096  # GROUND_STREAM_MAX_SOURCE_TILES (sky build), 12-bit ids


def sky_maps(root):
    """{MAP_SKY_X: (unk0, bpl, bpc, bma, [bpa...]) } from the map tables."""
    # the #ifdef SKY_STORY blocks at the tables' ends (Red has MAP_SKY_TOWER)
    files = (root / "src" / "map_files_table.c").read_text()
    files = files[files.rindex("#ifdef SKY_STORY"):]
    conv = (root / "src" / "ground_map_conversion_table.c").read_text()
    conv = conv[conv.rindex("#ifdef SKY_STORY"):]
    entries = {}
    for m in re.finditer(r"\[MAP_FILE_ID_(SKY_\w+)\] = \{(.*?)\n    \},", files, re.S):
        body = m.group(2)
        get = lambda k: re.search(rf'\.{k}FileName = "(\w+)"', body).group(1)
        bpas = re.findall(r'"(\w+)"', re.search(r"\.bpaFileNames = \{([^}]*)\}", body).group(1))
        entries[m.group(1)] = (get("bpl"), get("bpc"), get("bma"), bpas)
    out = {}
    for m in re.finditer(r"\[MAP_(SKY_\w+)\] = \{(.*?)\n    \},", conv, re.S):
        unk0 = int(re.search(r"\.unk0 = (\d+)", m.group(2)).group(1))
        fid = re.search(r"\.mapFileTableId = MAP_FILE_ID_(SKY_\w+)", m.group(2)).group(1)
        out["MAP_" + m.group(1)] = (unk0,) + entries[fid]
    return out


# Maps whose camera only takes set places (their scenes SKY_CAMERA_SET them): the
# tile budget holds for those views, in pixels
FIXED_VIEWS = {
    "MAP_SKY_DIALGA_BLAST": [(x, y) for x in (40, 352, 664) for y in (32, 64, 72, 304, 544)],  # m19b1007
    # chapters 20 and 21's flights: the scenes' cameras stay put (SKY_CAMERA_SET)
    "MAP_SKY_CLOUD_SEA_CH20_2": [(x - 120 + dx, y - 80 + dy) for x, y in ((332, 144),) for dx in (-8, 0, 8) for dy in (-8, 0, 8)],
    "MAP_SKY_CLOUD_SEA_CH20_2_CH21": [(x - 120 + dx, y - 80 + dy) for x, y in ((332, 144),) for dx in (-8, 0, 8) for dy in (-8, 0, 8)],
    "MAP_SKY_TOWER_CLOUDS_CH20": [(x - 120 + dx, y - 80 + dy) for x, y in ((212, 168),) for dx in (-8, 0, 8) for dy in (-8, 0, 8)],
    "MAP_SKY_TOWER_CLOUDS_CH21": [(x - 120 + dx, y - 80 + dy) for x, y in ((212, 176), (180, 176),) for dx in (-8, 0, 8) for dy in (-8, 0, 8)],
}


def window_max(root, bpc, bma, n_tiles, views=None):
    """The most distinct tiles a 32x24-tile window (both layers) shows: what
    one stream remap must fit into the VRAM slots."""
    from skytemple_files.common.types.file_types import FileType
    data = (root / "data" / "map_bg" / f"{bpc}.bpc").read_bytes()
    n_chunks = struct.unpack_from("<8h", data, 0)[7]
    off = 16 + (n_tiles - 1) * 32
    chunks = [[0] * 9] + [list(struct.unpack_from("<9H", data, off + i * 18)) for i in range(n_chunks - 1)]
    m = FileType.BMA.deserialize((root / "data" / "map_bg" / f"{bma}.bma").read_bytes())
    W, H = m.map_width_chunks * 3, m.map_height_chunks * 3
    grids = []
    for layer in [m.layer0, m.layer1][:m.number_of_layers]:
        g = [[0] * W for _ in range(H)]
        for ci, c in enumerate(layer):
            cx, cy = ci % m.map_width_chunks, ci // m.map_width_chunks
            for k, e in enumerate(chunks[c]):
                g[cy * 3 + k // 3][cx * 3 + k % 3] = e & 0xFFF
        grids.append(g)
    best = 0
    places = [(y // 8, x // 8) for x, y in views] if views else [
        (ty, tx) for ty in range(max(1, m.map_height_camera - 19))
        for tx in range(max(1, m.map_width_camera - 29))]
    for ty, tx in places:
        s = set()
        for g in grids:
            for row in g[ty:ty + 24]:
                s.update(row[tx:tx + 32])
        s.discard(0)
        best = max(best, len(s))
    return best


@check("tools", "Every MAP_SKY_* map: registered (station script), files linked, within the tile "
       "budget (streamed: one view fits the VRAM slots), renders as checked against EoS")
def sky_map_files(t):
    root = Path(t.env["root"])
    sys.path.insert(0, str(root / "tools"))
    import convert_eos_ground_map as conv
    maps = sky_maps(root)
    files_c = (root / "src" / "ground_map_files_sky.c").read_text()
    linked = set(re.findall(r'const u8 gFile(\w+)\[\]', files_c))
    table = (root / "src" / "ground_files_table.c").read_text()
    in_table = set(re.findall(r'\{ "(E\w+)", &gFile\1, \}', table))
    # a duplicate file: its entry uses the kept symbol (tools/dedupe_ground_maps.py;
    # the build checks the two are still identical)
    aliased = {n for n in re.findall(r'\{ "(E\w+)", &gFile\w+, \}, /\* alias:', table)}
    linked |= aliased
    in_table |= aliased
    scripts = (root / "src" / "map_script_table.c").read_text()
    problems, notes = [], []
    for name, (unk0, bpl, bpc, bma, bpas) in maps.items():
        before = len(problems)
        if not re.search(rf"\[{name}\] = &gGroundScript_gs\d+,", scripts):
            problems.append(f"{name}: no gMapScriptTable entry")
        for f in [bpl, bpc, bma] + bpas:
            if f not in linked or f not in in_table:
                problems.append(f"{name}: {f} not linked (ground_map_files_sky.c) or not in gGroundFiles")
        if len(problems) > before:
            continue
        if not (root / "data" / "map_bg" / f"{bpc}.bpc").exists():
            # a map made at build time from baserom.nds, built without it
            notes.append(f"{name[8:]} (needs baserom.nds)")
            continue
        hdr = struct.unpack_from("<8h", (root / "data" / "map_bg" / f"{bpc}.bpc").read_bytes(), 0)
        n_tiles, anim = hdr[2], sum(hdr[3:7])
        layers = 2 if unk0 == 6 else 1
        # a one-layer map registered as dual (unk0 6) draws black in game
        bma_layers = struct.unpack_from("<H", (root / "data" / "map_bg" / f"{bma}.bma").read_bytes(), 6)[0]
        if bma_layers != layers:
            problems.append(f"{name}: unk0 {unk0} draws {layers} layer(s), the map has {bma_layers}")
        slots = 1024 if layers == 2 else 0x380
        # tiles stored compressed unpack straight to VRAM: they must all fit
        if f'data/map_bg_lz/{bpc}.bpc.tlz"' in files_c and n_tiles > slots:
            problems.append(f"{name}: {n_tiles} tiles stored compressed, {slots} slots (link the raw .bpc)")
        if n_tiles > slots:
            view = window_max(root, bpc, bma, n_tiles, FIXED_VIEWS.get(name))
            if n_tiles > STREAM_MAX_TILES or view > slots - 1 or anim:
                problems.append(f"{name}: streamed, {n_tiles} tiles, {view} in one view, {anim} animated")
            kind = f"{n_tiles} streamed ({view} in a view)"
        else:
            if n_tiles + anim > slots:
                problems.append(f"{name}: {n_tiles} + {anim} animated tiles > {slots}")
            kind = f"{n_tiles}" + (f"+{anim}" if anim else "")
        n_pals = struct.unpack_from("<H", (root / "data" / "map_bg" / f"{bpl}.bpl").read_bytes(), 0)[0]
        if layers == 1 and n_pals > conv.SINGLE_LAYER_PALETTES:
            problems.append(f"{name}: {n_pals} palettes, a one-layer map loads {conv.SINGLE_LAYER_PALETTES} (the rest white)")
        img = conv.render_rt_image(bpl, bpc[:-1], bma[:-1], tuple(bpas))
        sha = hashlib.sha1(img.tobytes()).hexdigest()
        want = RENDER_SHA1.get(name)
        if want != sha:
            problems.append(f"{name}: render sha1 {sha[:12]}, expected {want[:12] if want else 'none recorded'}")
        notes.append(f"{name[8:]} {kind}")
    expect(not problems, "\n      ".join(problems))
    return f"{len(maps)} maps: " + ", ".join(notes)
