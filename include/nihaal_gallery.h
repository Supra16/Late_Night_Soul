#ifndef GUARD_NIHAAL_GALLERY_H
#define GUARD_NIHAAL_GALLERY_H

u16 NihaalGallery_StartCamera(void);
u16 NihaalGallery_StartNihaalExit(void);
u16 NihaalGallery_StartPlayerExit(void);
void NihaalGallery_RestorePlayerCamera(void);
#define NIHAAL_EXIT_WIDTH 17
#define NIHAAL_EXIT_HEIGHT 13
#define NIHAAL_EXIT_CELLS (NIHAAL_EXIT_WIDTH * NIHAAL_EXIT_HEIGHT)
u16 NihaalGallery_PlanExit(const u8 *floor, s16 x, s16 y, s16 blockX, s16 blockY,
    bool32 player, u8 *movement, u16 capacity);
void NihaalGallery_HideBystander(void);
u16 NihaalGallery_PrepareTownActors(void);
void NihaalGallery_ClearTownCast(void);
bool32 NihaalGallery_IsRetiredYard(u16 group, u16 num);

#endif
