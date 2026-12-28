#ifndef GUARD_ELECTIVIRE_BACK_RENDER_H
#define GUARD_ELECTIVIRE_BACK_RENDER_H

#include "sprite.h"

#define ELECTIVIRE_BACK_MAX_COPIES 4

bool32 ElectivireBack_MakeWideOam(const struct Sprite *sprite,
    const struct OamMatrix *original, u8 matrixId,
    struct OamData *draw, struct OamMatrix *matrix);
bool32 ElectivireBack_TryBuildRenderOam(const struct Sprite *sprite,
    u32 usedMatrices, u8 *matrixId, struct OamData *draw, struct OamMatrix *matrix);
void AnimTask_ElectivireMegaSwap(u8 taskId);

#endif
