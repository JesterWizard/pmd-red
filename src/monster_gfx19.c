#include "global.h"
#include "globaldata.h"
#include "monster_gfx.h"
#ifdef SKY_STORY
#include "sky_sprite_keep.h" /* the sprites the story cannot show (tools/sky_sprite_keep.py) */
#endif

#ifndef SKY_DROP_ax_ampharos
#include "data/ax/ampharos.h"
#endif
#ifndef SKY_DROP_ax_bellossom
#ifndef SKY_STORY /* the sky build uses gAxBellossomsky (monster_gfx_sky.c) */
#include "data/ax/bellossom.h"
#endif
#endif
#ifndef SKY_STORY /* the sky build uses gAxMarillsky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_marill
#include "data/ax/marill.h"
#endif
#endif
#ifndef SKY_DROP_ax_azumarill
#include "data/ax/azumarill.h"
#endif
#ifndef SKY_DROP_ax_sudowoodo
#include "data/ax/sudowoodo.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxPolitoedsky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_politoed
#include "data/ax/politoed.h"
#endif
#endif
#ifndef SKY_DROP_ax_hoppip
#include "data/ax/hoppip.h"
#endif
#ifndef SKY_DROP_ax_skiploom
#include "data/ax/skiploom.h"
#endif
#ifndef SKY_DROP_ax_jumpluff
#include "data/ax/jumpluff.h"
#endif
#ifndef SKY_DROP_ax_aipom
#include "data/ax/aipom.h"
#endif
