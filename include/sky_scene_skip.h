#ifndef GUARD_SKY_SCENE_SKIP_H
#define GUARD_SKY_SCENE_SKIP_H

/* START skips a scene (src/sky_scene_skip.c). */
void SkySceneSkip_Poll(void);
s32 SkySceneSkip_Steps(void);
void SkySceneSkip_Input(s32 step);
void SkySceneSkip_Stop(void);

#endif /* GUARD_SKY_SCENE_SKIP_H */
