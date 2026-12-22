#include "global.h"
#include "globaldata.h"
#include "monster_gfx.h"
#ifdef SKY_STORY
#include "sky_sprite_keep.h" /* the sprites the story cannot show (tools/sky_sprite_keep.py) */
#endif

#ifndef SKY_DROP_ax_cradily
#include "data/ax/cradily.h"
#endif
#ifndef SKY_DROP_ax_anorith
#include "data/ax/anorith.h"
#endif
#ifndef SKY_DROP_ax_armaldo
#include "data/ax/armaldo.h"
#endif
#ifndef SKY_DROP_ax_feebas
#include "data/ax/feebas.h"
#endif
#ifndef SKY_DROP_ax_milotic
#include "data/ax/milotic.h"
#endif
#ifndef SKY_DROP_ax_castform
#include "data/ax/castform.h"
#endif
#ifndef SKY_DROP_ax_castformsnowy
#include "data/ax/castformsnowy.h"
#endif
#ifndef SKY_DROP_ax_castformsunny
#include "data/ax/castformsunny.h"
#endif
#ifndef SKY_DROP_ax_castformrainy
#include "data/ax/castformrainy.h"
#endif
#ifndef SKY_STORY /* the sky build uses gAxKecleonsky (monster_gfx_sky.c) */
#ifndef SKY_DROP_ax_kecleon
#include "data/ax/kecleon.h"
#endif
#endif
