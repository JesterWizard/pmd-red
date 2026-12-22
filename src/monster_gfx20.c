#include "global.h"
#include "globaldata.h"
#include "monster_gfx.h"
#ifdef SKY_STORY
#include "sky_sprite_keep.h" /* the sprites the story cannot show (tools/sky_sprite_keep.py) */
#endif

#ifndef SKY_DROP_ax_sunkern
#include "data/ax/sunkern.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxSunflorasky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_sunflora
#include "data/ax/sunflora.h"
#endif
#endif
#ifndef SKY_DROP_ax_yanma
#include "data/ax/yanma.h"
#endif
#ifndef SKY_DROP_ax_wooper
#include "data/ax/wooper.h"
#endif
#ifndef SKY_DROP_ax_quagsire
#include "data/ax/quagsire.h"
#endif
#ifndef SKY_DROP_ax_espeon
#include "data/ax/espeon.h"
#endif
#ifndef SKY_DROP_ax_umbreon
#include "data/ax/umbreon.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxMurkrowsky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_murkrow
#include "data/ax/murkrow.h"
#endif
#endif
#ifndef SKY_DROP_ax_slowking
#include "data/ax/slowking.h"
#endif
#ifndef SKY_DROP_ax_misdreavus
#include "data/ax/misdreavus.h"
#endif
