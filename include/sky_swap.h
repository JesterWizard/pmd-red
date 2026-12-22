#ifndef GUARD_SKY_SWAP_H
#define GUARD_SKY_SWAP_H

/* src/sky_swap.c: the Croagunk Swap Shop (SPECIAL_TEXT_SKY_SWAP) */

#define SKY_SWAP_FEE 200

bool8 CreateSkySwap(void);
void DestroySkySwap(void);
u32 SkySwapCallback(void);

#endif // GUARD_SKY_SWAP_H
