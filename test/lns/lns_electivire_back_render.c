#include "global.h"
#include "test/battle.h"
#include "electivire_back_render.h"
#include "main.h"
#include "sprite.h"
#include "battle_anim.h"
#include "battle_gfx_sfx_util.h"
#include "task.h"

TEST("LNS: wide Mega back doubles both axes and preserves the animated center")
{
    struct Sprite sprite = {0};
    struct OamData draw;
    struct OamMatrix original = {.a = 256, .b = 0, .c = 0, .d = 256}, matrix;
    sprite.oam.shape = ST_OAM_SQUARE;
    sprite.oam.size = ST_OAM_SIZE_3;
    sprite.oam.x = 32;
    sprite.oam.y = 48;
    sprite.oam.tileNum = 100;
    sprite.oam.paletteNum = 3;
    sprite.centerToCornerVecX = -32;
    sprite.centerToCornerVecY = -32;
    EXPECT(ElectivireBack_MakeWideOam(&sprite, &original, 31, &draw, &matrix));
    EXPECT_EQ(matrix.a, 128);
    EXPECT_EQ(matrix.d, 128);
    EXPECT_EQ(matrix.b, 0);
    EXPECT_EQ(matrix.c, 0);
    EXPECT_EQ((u32)draw.affineMode, ST_OAM_AFFINE_DOUBLE);
    EXPECT_EQ((u32)draw.matrixNum, 31);
    EXPECT_EQ((u32)draw.x, 0);
    EXPECT_EQ((u32)draw.y, 16);
    EXPECT_EQ((u32)draw.tileNum, 100);
    EXPECT_EQ((u32)draw.paletteNum, 3);
    EXPECT_EQ(original.a, 256);
    EXPECT_EQ((u32)sprite.oam.x, 32);
    // Rebuilding the next frame does not compound the scale.
    EXPECT(ElectivireBack_MakeWideOam(&sprite, &original, 31, &draw, &matrix));
    EXPECT_EQ(matrix.a, 128);
}

TEST("LNS: wide Mega back retains rotation and rejects invalid draw bounds")
{
    struct Sprite sprite = {0};
    struct OamData draw;
    struct OamMatrix original = {.a = 0, .b = -256, .c = 256, .d = 0}, matrix;
    sprite.oam.shape = ST_OAM_SQUARE;
    sprite.oam.size = ST_OAM_SIZE_3;
    EXPECT(ElectivireBack_MakeWideOam(&sprite, &original, 0, &draw, &matrix));
    EXPECT_EQ(matrix.b, -128);
    EXPECT_EQ(matrix.c, 128);
    EXPECT(!ElectivireBack_MakeWideOam(&sprite, &original, 32, &draw, &matrix));
    sprite.oam.size = ST_OAM_SIZE_2;
    EXPECT(!ElectivireBack_MakeWideOam(&sprite, &original, 0, &draw, &matrix));
}

SINGLE_BATTLE_TEST("LNS: Mega front is modestly enlarged on its platform while the back stays large")
{
    GIVEN {
        FORCE_MOVE_ANIM(TRUE);
        PLAYER(SPECIES_ELECTIVIRE) { Item(ITEM_ELECTIVIRITE); }
        OPPONENT(SPECIES_ELECTIVIRE) { Item(ITEM_ELECTIVIRITE); }
    } WHEN {
        TURN {
            MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA);
            MOVE(opponent, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA);
        }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_MEGA_EVOLUTION, player);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_MEGA_EVOLUTION, opponent);
    } THEN {
        u8 id, b = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT);
        u8 enemy = GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);
        struct OamData draw;
        struct OamMatrix matrix;
        const struct Sprite *sprite = &gSprites[gBattlerSpriteIds[b]];
        EXPECT(ElectivireBack_TryBuildRenderOam(sprite, 0, &id, &draw, &matrix));
        EXPECT_EQ(matrix.d, 128); // Accepted 2x back is unchanged.
        EXPECT(!ElectivireBack_TryBuildRenderOam(sprite, 0xFFFFFFFF, &id, &draw, &matrix));
        EXPECT_EQ(gBattleSpritesDataPtr->battlerData[b].loadedSpecies, SPECIES_ELECTIVIRE_MEGA);
        EXPECT_EQ(gBattleSpritesDataPtr->battlerData[enemy].loadedSpecies, SPECIES_ELECTIVIRE_MEGA);
        EXPECT(ElectivireBack_TryBuildRenderOam(&gSprites[gBattlerSpriteIds[enemy]], 0, &id, &draw, &matrix));
        EXPECT_EQ((u32)draw.affineMode, ST_OAM_AFFINE_DOUBLE);
        EXPECT_EQ(matrix.d, 204); // Approximately 1.25x, not 2x.
        // Compare the feet against the unscaled sprite's platform baseline.
        // Allow one pixel for the GBA's fixed-point affine rounding.
        const struct Sprite *front = &gSprites[gBattlerSpriteIds[enemy]];
        s32 drawnFeet = (s8)draw.y + 64 + 30 * 256 / matrix.d;
        s32 platformFeet = front->y + front->y2 + 30;
        EXPECT(drawnFeet >= platformFeet - 1);
        EXPECT(drawnFeet <= platformFeet + 1);
        // The real OAM-building path must output a 128px bounding box without
        // changing the live sprite/animation matrix.
        BuildOamBuffer();
        bool32 found = FALSE;
        for (u32 i = 0; i < 128; i++)
            if (gMain.oamBuffer[i].tileNum == sprite->oam.tileNum
             && gMain.oamBuffer[i].paletteNum == sprite->oam.paletteNum
             && gMain.oamBuffer[i].affineMode == ST_OAM_AFFINE_DOUBLE)
                found = TRUE;
        EXPECT(found);
        FORCE_MOVE_ANIM(FALSE);
    }
}

SINGLE_BATTLE_TEST("LNS: normal Electivire never enlarges before its artwork swap")
{
    GIVEN {
        PLAYER(SPECIES_ELECTIVIRE);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
    } THEN {
        u8 b = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT), id;
        struct OamData draw;
        struct OamMatrix matrix;
        struct Sprite *sprite = &gSprites[gBattlerSpriteIds[b]];
        EXPECT_EQ(gBattleSpritesDataPtr->battlerData[b].loadedSpecies, SPECIES_ELECTIVIRE);
        // Battle logic changes form before the animation changes the tiles.
        gBattleMons[b].species = SPECIES_ELECTIVIRE_MEGA;
        EXPECT(!ElectivireBack_TryBuildRenderOam(sprite, 0, &id, &draw, &matrix));
        // The actual tile swap, not the logical species, enables enlargement.
        gBattleSpritesDataPtr->battlerData[b].loadedSpecies = SPECIES_ELECTIVIRE_MEGA;
        EXPECT(ElectivireBack_TryBuildRenderOam(sprite, 0, &id, &draw, &matrix));
        gBattleSpritesDataPtr->battlerData[b].behindSubstitute = TRUE;
        EXPECT(!ElectivireBack_TryBuildRenderOam(sprite, 0, &id, &draw, &matrix));
        gBattleSpritesDataPtr->battlerData[b].behindSubstitute = FALSE;
        gBattleSpritesDataPtr->battlerData[b].loadedSpecies = SPECIES_ELECTIVIRE;
        gBattleMons[b].species = SPECIES_ELECTIVIRE;
    }
}
