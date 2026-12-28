#include "global.h"
#include "electivire_back_render.h"
#include "battle.h"
#include "battle_util.h"
#include "battle_anim.h"
#include "battle_gfx_sfx_util.h"
#include "main.h"
#include "task.h"

bool32 ElectivireBack_MakeWideOam(const struct Sprite *sprite,
    const struct OamMatrix *original, u8 matrixId,
    struct OamData *draw, struct OamMatrix *matrix)
{
    if (matrixId >= OAM_MATRIX_COUNT || sprite->oam.shape != ST_OAM_SQUARE
     || sprite->oam.size != ST_OAM_SIZE_3)
        return FALSE;
    *draw = sprite->oam;
    // Double-size affine bounding box, centered on the same animated origin.
    draw->x = sprite->oam.x - sprite->centerToCornerVecX - 64;
    draw->y = sprite->oam.y - sprite->centerToCornerVecY - 64;
    draw->affineMode = ST_OAM_AFFINE_DOUBLE;
    draw->matrixNum = matrixId;
    // GBA matrices map screen pixels back to texture pixels: half the inverse
    // matrix means a uniform 2x draw, preserving rotations/flips and aspect.
    matrix->a = original->a / 2;
    matrix->b = original->b / 2;
    matrix->c = original->c / 2;
    matrix->d = original->d / 2;
    return TRUE;
}

bool32 ElectivireBack_TryBuildRenderOam(const struct Sprite *sprite,
    u32 usedMatrices, u8 *matrixId, struct OamData *draw, struct OamMatrix *matrix)
{
    u32 b, i;
    struct OamMatrix original;
    if (!gMain.inBattle || gBattleStruct == NULL || gBattleSpritesDataPtr == NULL
     || gBattleSpritesDataPtr->battlerData == NULL
     || (sprite->subspriteTables && sprite->subspriteMode != SUBSPRITES_OFF))
        return FALSE;
    for (b = 0; b < gBattlersCount && b < MAX_BATTLERS_COUNT; b++)
    {
        if (gBattlerSpriteIds[b] < MAX_SPRITES
         && sprite == &gSprites[gBattlerSpriteIds[b]]
         && !gBattleSpritesDataPtr->battlerData[b].behindSubstitute
         && gBattleSpritesDataPtr->battlerData[b].loadedSpecies == SPECIES_ELECTIVIRE_MEGA)
            break;
    }
    if (b >= gBattlersCount || b >= MAX_BATTLERS_COUNT)
        return FALSE;
    // Borrow a matrix only in this frame's output. Never allocate a permanent
    // matrix or change live animation matrices; fall back if all 32 are busy.
    for (i = 0; i < OAM_MATRIX_COUNT; i++)
        if (!(usedMatrices & (1u << i)))
            break;
    if (i == OAM_MATRIX_COUNT)
        return FALSE;
    if (sprite->oam.affineMode & ST_OAM_AFFINE_ON_MASK)
        original = gOamMatrices[sprite->oam.matrixNum];
    else
        original = (struct OamMatrix){
            .a = (sprite->oam.matrixNum & 8) ? -256 : 256,
            .b = 0, .c = 0,
            .d = (sprite->oam.matrixNum & 16) ? -256 : 256,
        };
    if (!ElectivireBack_MakeWideOam(sprite, &original, i, draw, matrix))
        return FALSE;
    if (!IsOnPlayerSide(b))
    {
        // A modest 1.25x front, not the upper-body back's 2x scale.
        matrix->a = original.a * 4 / 5;
        matrix->b = original.b * 4 / 5;
        matrix->c = original.c * 4 / 5;
        matrix->d = original.d * 4 / 5;
        // Feet are at texture row 62 (30px below center). Enlargement adds
        // about 8px below center; compensate upward to retain the normal
        // opponent-platform baseline instead of pushing the body downward.
        draw->y -= 8;
    }
    *matrixId = i;
    return TRUE;
}

// Unlike the generic swap, do not copy a native-sized mon onto a background.
// Hide across the tile upload and reveal directly at the final rendered size.
void AnimTask_ElectivireMegaSwap(u8 taskId)
{
    struct Sprite *sprite = &gSprites[gBattlerSpriteIds[gBattleAnimAttacker]];
    switch (gTasks[taskId].data[0])
    {
    case 0:
        gTasks[taskId].data[1] = sprite->invisible;
        sprite->invisible = TRUE;
        gTasks[taskId].data[0]++;
        break;
    case 1:
        HandleSpeciesGfxDataChange(gBattleAnimAttacker, gBattleAnimTarget, SPECIES_GFX_CHANGE_FORM_CHANGE);
        gTasks[taskId].data[0]++;
        break;
    case 2:
        sprite->invisible = gTasks[taskId].data[1];
        DestroyAnimVisualTask(taskId);
        break;
    }
}
