#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "fieldmap.h"
#include "field_player_avatar.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/maps.h"
#include "constants/rgb.h"
#include "constants/songs.h"

#define MAGNEMITE_LOCAL_ID 2
#define ELECTRIC_TAG 0x7E20
#define FIRE_INTERVAL 120
#define BEAM_DURATION 24
#define MAX_BEAM_SEGMENTS 20

extern const u8 TeerthProjector_EventScript_BeamHit[];

static void Task_MagnemiteChallenge(u8 taskId);
static EWRAM_DATA u8 sBeamSprites[MAX_BEAM_SEGMENTS] = {0};
static EWRAM_DATA u8 sBeamCount = 0;

// Each 16-pixel section joins the next to make a wider continuous beam.
static const u32 sElectricTiles[] =
{
    0x00000000, 0x11111111, 0x22222222, 0x22222222,
    0x22222222, 0x22222222, 0x22222222, 0x22222222,
    0x00000000, 0x11111111, 0x22222222, 0x22222222,
    0x22222222, 0x22222222, 0x22222222, 0x22222222,
    0x22222222, 0x22222222, 0x22222222, 0x22222222,
    0x22222222, 0x11111111, 0x00000000, 0x00000000,
    0x22222222, 0x22222222, 0x22222222, 0x22222222,
    0x22222222, 0x11111111, 0x00000000, 0x00000000,
    0x22222210, 0x22222210, 0x22222210, 0x22222210,
    0x22222210, 0x22222210, 0x22222210, 0x22222210,
    0x01222222, 0x01222222, 0x01222222, 0x01222222,
    0x01222222, 0x01222222, 0x01222222, 0x01222222,
    0x22222210, 0x22222210, 0x22222210, 0x22222210,
    0x22222210, 0x22222210, 0x22222210, 0x22222210,
    0x01222222, 0x01222222, 0x01222222, 0x01222222,
    0x01222222, 0x01222222, 0x01222222, 0x01222222,
};
static const u16 sElectricPalette[16] =
{
    RGB(0, 0, 0), RGB(31, 25, 0), RGB(31, 31, 24),
};
static const struct SpriteSheet sElectricSheet = {sElectricTiles, sizeof(sElectricTiles), ELECTRIC_TAG};
static const struct SpritePalette sElectricPal = {sElectricPalette, ELECTRIC_TAG};
static const union AnimCmd sAnimHorizontal[] = {ANIMCMD_FRAME(0, 1), ANIMCMD_END};
static const union AnimCmd sAnimVertical[] = {ANIMCMD_FRAME(4, 1), ANIMCMD_END};
static const union AnimCmd *const sBeamAnims[] = {sAnimHorizontal, sAnimVertical};
static const struct OamData sBeamOam =
{
    .shape = SPRITE_SHAPE(16x16),
    .size = SPRITE_SIZE(16x16),
};
static const struct SpriteTemplate sElectricSprite =
{
    .tileTag = ELECTRIC_TAG,
    .paletteTag = ELECTRIC_TAG,
    .oam = &sBeamOam,
    .anims = sBeamAnims,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static s16 DistanceMagnitude(s16 value)
{
    return value < 0 ? -value : value;
}

static void ClearBeam(void)
{
    while (sBeamCount != 0)
    {
        u8 spriteId = sBeamSprites[--sBeamCount];
        if (spriteId < MAX_SPRITES && gSprites[spriteId].inUse)
            DestroySprite(&gSprites[spriteId]);
    }
}

static void EndChallenge(u8 taskId)
{
    ClearBeam();
    FreeSpriteTilesByTag(ELECTRIC_TAG);
    FreeSpritePaletteByTag(ELECTRIC_TAG);
    DestroyTask(taskId);
}

void StopTeerthMagnemiteChallenge(void)
{
    u8 taskId = FindTaskIdByFunc(Task_MagnemiteChallenge);
    if (taskId != TASK_NONE)
        EndChallenge(taskId);
}

void StartTeerthMagnemiteChallenge(void)
{
    if (FuncIsActiveTask(Task_MagnemiteChallenge))
        return;
    sBeamCount = 0;
    LoadSpriteSheet(&sElectricSheet);
    LoadSpritePalette(&sElectricPal);
    CreateTask(Task_MagnemiteChallenge, 80);
}

// data[1] is the remaining beam lifetime, data[2..3] its cardinal direction.
static void Task_MagnemiteChallenge(u8 taskId)
{
    struct Task *task = &gTasks[taskId];
    struct ObjectEvent *object;
    struct Sprite *mon, *player;
    u8 objectId;

    if (gSaveBlock1Ptr->location.mapGroup != MAP_GROUP(MAP_TEERTH_PROJECTOR)
     || gSaveBlock1Ptr->location.mapNum != MAP_NUM(MAP_TEERTH_PROJECTOR)
     || FlagGet(FLAG_TEERTH_PROJECTOR_FIXED))
    {
        EndChallenge(taskId);
        return;
    }
    if (ScriptContext_IsEnabled())
        return;
    if (TryGetObjectEventIdByLocalIdAndMap(MAGNEMITE_LOCAL_ID,
                                           MAP_NUM(MAP_TEERTH_PROJECTOR),
                                           MAP_GROUP(MAP_TEERTH_PROJECTOR),
                                           &objectId))
        return;
    object = &gObjectEvents[objectId];
    if (object->spriteId >= MAX_SPRITES || gPlayerAvatar.spriteId >= MAX_SPRITES
     || !gSprites[gPlayerAvatar.spriteId].inUse)
        return;
    mon = &gSprites[object->spriteId];
    player = &gSprites[gPlayerAvatar.spriteId];

    if (task->data[0] < FIRE_INTERVAL)
        task->data[0]++;
    if (task->data[1] == 0 && task->data[0] >= FIRE_INTERVAL)
    {
        s16 dx = player->x + player->x2 - mon->x - mon->x2;
        s16 dy = player->y + player->y2 - mon->y - mon->y2;
        task->data[0] = 0;
        task->data[2] = 0;
        task->data[3] = 0;
        if (DistanceMagnitude(dx) > DistanceMagnitude(dy))
            task->data[2] = dx < 0 ? -1 : 1;
        else
            task->data[3] = dy < 0 ? -1 : 1;
        task->data[1] = BEAM_DURATION;
        PlaySE(SE_M_THUNDERBOLT);
    }

    if (task->data[1] != 0)
    {
        s16 dx = task->data[2], dy = task->data[3];
        s16 x = mon->x + mon->x2, y = mon->y + mon->y2;
        u8 count = 0;
        for (u8 tile = 1; tile <= MAX_BEAM_SEGMENTS; tile++)
        {
            s16 mapX = object->currentCoords.x + dx * tile;
            s16 mapY = object->currentCoords.y + dy * tile;
            if (MapGridGetCollisionAt(mapX, mapY) || GetMapBorderIdAt(mapX, mapY) == CONNECTION_INVALID)
                break;
            {
                s16 distance = tile * 16;
                s16 bx = x + dx * distance, by = y + dy * distance;
                struct Sprite *beam;
                if (count == sBeamCount)
                {
                    u8 spriteId = CreateSprite(&sElectricSprite, bx, by, 0);
                    if (spriteId >= MAX_SPRITES)
                        break;
                    sBeamSprites[sBeamCount++] = spriteId;
                    StartSpriteAnim(&gSprites[spriteId], dy != 0);
                    gSprites[spriteId].coordOffsetEnabled = mon->coordOffsetEnabled;
                    gSprites[spriteId].oam.priority = 1;
                }
                beam = &gSprites[sBeamSprites[count++]];
                beam->x = bx;
                beam->y = by;
                if (DistanceMagnitude(bx - player->x - player->x2) < 12
                 && DistanceMagnitude(by - player->y - player->y2) < 12)
                {
                    EndChallenge(taskId);
                    ScriptContext_SetupScript(TeerthProjector_EventScript_BeamHit);
                    return;
                }
            }
        }
        while (sBeamCount > count)
            DestroySprite(&gSprites[sBeamSprites[--sBeamCount]]);
        if (--task->data[1] == 0)
            ClearBeam();
    }
}
