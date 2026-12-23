#include "global.h"
#include "globaldata.h"
#include "monster_gfx.h"
#ifdef SKY_STORY
#include "sky_sprite_keep.h" /* the sprites the story cannot show (tools/sky_sprite_keep.py) */
#endif

#ifndef SKY_DROP_ax_larvitar
#include "data/ax/larvitar.h"
#endif
#ifndef SKY_DROP_ax_pupitar
#include "data/ax/pupitar.h"
#endif
#ifndef SKY_DROP_ax_tyranitar
#include "data/ax/tyranitar.h"
#endif
#ifndef SKY_DROP_ax_lugia
#include "data/ax/lugia.h"
#endif
#ifndef SKY_DROP_ax_hooh
#include "data/ax/hooh.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxCelebisky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_celebi
#include "data/ax/celebi.h"
#endif
#endif
#ifndef SKY_STORY /* the sky build uses gAxTreeckosky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_treecko
#include "data/ax/treecko.h"
#endif
#endif
#ifndef SKY_STORY /* the sky build uses gAxGrovylesky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_grovyle
#include "data/ax/grovyle.h"
#endif
#endif
#ifndef SKY_DROP_ax_sceptile
#include "data/ax/sceptile.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxTorchicsky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_torchic
#include "data/ax/torchic.h"
#endif
#endif
