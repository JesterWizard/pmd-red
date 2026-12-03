#ifndef GUARD_SKY_CG_GALLERY_H
#define GUARD_SKY_CG_GALLERY_H

/* Explorers of Sky demake: the CG Gallery (src/sky_cg_gallery.c), the story's
 * CGs (events/sky/cutaways.cfg) to look at from the top menu. */

/* Main menu screen id (top menu > Other > CG Gallery). */
#define MENU_SKY_CG_GALLERY 63

struct SkyCgGalleryEntry
{
    const u8 *name;
    u8 cg;          /* the CG's id: gSkyCutaways[cg] */
};

void CreateSkyCgGalleryMenu(void);
void CleanSkyCgGalleryMenu(void);
u32 UpdateSkyCgGalleryMenu(void);

#endif /* GUARD_SKY_CG_GALLERY_H */
