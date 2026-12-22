#include "global.h"
#include "globaldata.h"
#include "monster_gfx.h"
#ifdef SKY_STORY
#include "sky_sprite_keep.h" /* the sprites the story cannot show (tools/sky_sprite_keep.py) */
#endif

#ifndef SKY_DROP_ax_makuhita
#include "data/ax/makuhita.h"
#endif
#ifndef SKY_DROP_ax_hariyama
#include "data/ax/hariyama.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxAzurillsky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_azurill
#include "data/ax/azurill.h"
#endif
#endif
#ifndef SKY_DROP_ax_nosepass
#include "data/ax/nosepass.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxSkittysky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_skitty
#include "data/ax/skitty.h"
#endif
#endif
#ifndef SKY_DROP_ax_delcatty
#include "data/ax/delcatty.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxSableyesky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_sableye
#include "data/ax/sableye.h"
#endif
#endif
#ifndef SKY_DROP_ax_mawile
#include "data/ax/mawile.h"
#endif
#ifndef SKY_DROP_ax_aron
#include "data/ax/aron.h"
#endif
#ifndef SKY_DROP_ax_lairon
#include "data/ax/lairon.h"
#endif
