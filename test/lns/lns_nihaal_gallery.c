#include "global.h"
#include "test/test.h"
#include "nihaal_gallery.h"
#include "overworld.h"
#include "event_data.h"
#include "constants/event_objects.h"
#include "constants/event_object_movement.h"
#include "constants/flags.h"

extern const u8 SPECIAL_NihaalGallery_StartCamera;
extern const u8 SPECIAL_NihaalGallery_PrepareTownActors;
extern const u8 SPECIAL_NihaalGallery_ClearTownCast;
extern const u8 SPECIAL_NihaalGallery_StartNihaalExit;
extern const u8 SPECIAL_NihaalGallery_StartPlayerExit;
extern const u8 SPECIAL_NihaalGallery_RestorePlayerCamera;
extern const u8 SPECIAL_NihaalGallery_HideBystander;
extern u16 (*const gSpecials[])(void);
extern const u8 NihaalGallery_EventScript_Remote[];

TEST("LNS: Scenic Gallery actors have distinct appended IDs and correct graphics")
{
    const struct MapHeader *map = Overworld_GetMapHeaderByGroupAndId(
        MAP_GROUP(MAP_OLDALE_TOWN), MAP_NUM(MAP_OLDALE_TOWN));
    EXPECT_EQ(map->events->objectEventCount, 8);
    EXPECT_EQ(LOCALID_OLDALE_RETIRED_GIRL, 1);
    EXPECT_EQ(map->events->objectEvents[0].flagId, FLAG_HIDE_OLDALE_GIRL);
    EXPECT_EQ(LOCALID_FOOTPRINTS_MAN, 3);
    EXPECT_EQ(LOCALID_OLDALE_RIVAL, 4);
    EXPECT_EQ(LOCALID_SCENIC_GALLERY_NIHAAL, 5);
    EXPECT_EQ(LOCALID_SCENIC_GALLERY_OPERATIVE, 6);
    EXPECT_EQ(LOCALID_SCENIC_GALLERY_DUGTRIO, 7);
    EXPECT_EQ(LOCALID_SCENIC_GALLERY_JT, 8);
    for (u32 i = 4; i < 8; i++)
    {
        EXPECT_EQ(map->events->objectEvents[i].localId, i + 1);
        EXPECT_EQ(map->events->objectEvents[i].flagId, FLAG_NIHAAL_GALLERY_HIDE_CAST);
        EXPECT(map->events->objectEvents[i].localId != LOCALID_CAMERA);
        EXPECT(map->events->objectEvents[i].localId != LOCALID_PLAYER);
    }
    EXPECT_EQ(map->events->objectEvents[5].graphicsId, OBJ_EVENT_GFX_MAGMA_MEMBER_M);
    EXPECT_EQ(map->events->objectEvents[6].graphicsId, OBJ_EVENT_GFX_SPECIES(DUGTRIO));
    EXPECT_EQ((uintptr_t)map->events->objectEvents[4].script, (uintptr_t)NihaalGallery_EventScript_Remote);
}

TEST("LNS: Scenic Gallery specials resolve to native functions not script labels")
{
    EXPECT_EQ((uintptr_t)gSpecials[(uintptr_t)&SPECIAL_NihaalGallery_StartCamera], (uintptr_t)NihaalGallery_StartCamera);
    EXPECT_EQ((uintptr_t)gSpecials[(uintptr_t)&SPECIAL_NihaalGallery_PrepareTownActors], (uintptr_t)NihaalGallery_PrepareTownActors);
    EXPECT_EQ((uintptr_t)gSpecials[(uintptr_t)&SPECIAL_NihaalGallery_ClearTownCast], (uintptr_t)NihaalGallery_ClearTownCast);
    EXPECT_EQ((uintptr_t)gSpecials[(uintptr_t)&SPECIAL_NihaalGallery_StartNihaalExit], (uintptr_t)NihaalGallery_StartNihaalExit);
    EXPECT_EQ((uintptr_t)gSpecials[(uintptr_t)&SPECIAL_NihaalGallery_StartPlayerExit], (uintptr_t)NihaalGallery_StartPlayerExit);
    EXPECT_EQ((uintptr_t)gSpecials[(uintptr_t)&SPECIAL_NihaalGallery_RestorePlayerCamera], (uintptr_t)NihaalGallery_RestorePlayerCamera);
    EXPECT_EQ((uintptr_t)gSpecials[(uintptr_t)&SPECIAL_NihaalGallery_HideBystander], (uintptr_t)NihaalGallery_HideBystander);
}

TEST("LNS: Scenic actor preparation refuses other maps without changing quest state")
{
    s8 num = gSaveBlock1Ptr->location.mapNum, group = gSaveBlock1Ptr->location.mapGroup;
    bool32 hide = FlagGet(FLAG_NIHAAL_GALLERY_HIDE_CAST);
    bool32 done = FlagGet(FLAG_NIHAAL_GALLERY_DONE);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_LITTLEROOT_TOWN);
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_LITTLEROOT_TOWN);
    EXPECT(!NihaalGallery_StartCamera());
    EXPECT(!NihaalGallery_StartNihaalExit());
    EXPECT(!NihaalGallery_StartPlayerExit());
    EXPECT(!NihaalGallery_PrepareTownActors());
    NihaalGallery_ClearTownCast();
    EXPECT_EQ(FlagGet(FLAG_NIHAAL_GALLERY_HIDE_CAST), hide);
    EXPECT_EQ(FlagGet(FLAG_NIHAAL_GALLERY_DONE), done);
    gSaveBlock1Ptr->location.mapNum = num;
    gSaveBlock1Ptr->location.mapGroup = group;
}

TEST("LNS: Nihaal runs a full gym exit route around each talking position")
{
    const struct MapHeader *house = Overworld_GetMapHeaderByGroupAndId(
        MAP_GROUP(MAP_LITTLEROOT_TOWN_MAYS_HOUSE_1F), MAP_NUM(MAP_LITTLEROOT_TOWN_MAYS_HOUSE_1F));
    static const s16 players[][2] = {{8,2},{8,4},{7,3},{9,3},{8,5}};
    u8 floor[NIHAAL_EXIT_CELLS], movement[NIHAAL_EXIT_CELLS + 1];
    EXPECT_EQ(house->mapLayout->width, NIHAAL_EXIT_WIDTH);
    EXPECT_EQ(house->mapLayout->height, NIHAAL_EXIT_HEIGHT);
    for (u32 i = 0; i < NIHAAL_EXIT_CELLS; i++)
        floor[i] = !(house->mapLayout->map[i] & 0xC00);
    for (u32 p = 0; p < ARRAY_COUNT(players); p++)
    {
        s16 x = 8, y = 3;
        u16 count = NihaalGallery_PlanExit(floor, x, y, players[p][0], players[p][1],
            FALSE, movement, ARRAY_COUNT(movement));
        EXPECT(count >= 10); // Nine rows to the actual door, not three staged steps.
        if (count == 0)
            continue;
        for (u32 i = 0; i + 1 < count; i++)
        {
            switch (movement[i])
            {
            case MOVEMENT_ACTION_WALK_FAST_DOWN: y++; break;
            case MOVEMENT_ACTION_WALK_FAST_UP: y--; break;
            case MOVEMENT_ACTION_WALK_FAST_LEFT: x--; break;
            case MOVEMENT_ACTION_WALK_FAST_RIGHT: x++; break;
            default: EXPECT(FALSE); break;
            }
            EXPECT(x >= 0 && x < NIHAAL_EXIT_WIDTH && y >= 0 && y < NIHAAL_EXIT_HEIGHT);
            EXPECT(floor[y * NIHAAL_EXIT_WIDTH + x]);
            EXPECT(x != players[p][0] || y != players[p][1]);
        }
        EXPECT_EQ(x, 8);
        EXPECT_EQ(y, 12);
        EXPECT_EQ(movement[count - 1], MOVEMENT_ACTION_STEP_END);
    }
}

TEST("LNS: player exit starts at the real checkpoint position and uses running steps")
{
    u8 floor[NIHAAL_EXIT_CELLS], movement[NIHAAL_EXIT_CELLS + 1];
    for (u32 i = 0; i < ARRAY_COUNT(floor); i++)
        floor[i] = TRUE;
    u16 count = NihaalGallery_PlanExit(floor, 8, 5, -1, -1, TRUE, movement, ARRAY_COUNT(movement));
    EXPECT_EQ(count, 8);
    for (u32 i = 0; i + 1 < count; i++)
        EXPECT_EQ(movement[i], MOVEMENT_ACTION_PLAYER_RUN_DOWN);
    EXPECT_EQ(movement[count - 1], MOVEMENT_ACTION_STEP_END);
}

TEST("LNS: gym exit planner handles blocked paths and short buffers safely")
{
    u8 floor[NIHAAL_EXIT_CELLS] = {0};
    u8 movement[3] = {0xAB, 0xAB, 0xAB};
    floor[3 * NIHAAL_EXIT_WIDTH + 8] = TRUE;
    floor[12 * NIHAAL_EXIT_WIDTH + 8] = TRUE;
    EXPECT_EQ(NihaalGallery_PlanExit(floor, 8, 3, -1, -1, FALSE, movement, 2), 0);
    EXPECT_EQ(movement[0], MOVEMENT_ACTION_STEP_END);
    EXPECT_EQ(movement[2], 0xAB);
    for (u32 i = 0; i < ARRAY_COUNT(floor); i++)
        floor[i] = TRUE;
    EXPECT_EQ(NihaalGallery_PlanExit(floor, 8, 3, -1, -1, FALSE, movement, 2), 0);
    EXPECT_EQ(movement[2], 0xAB);
    EXPECT_EQ(NihaalGallery_PlanExit(floor, -1, 3, -1, -1, FALSE, movement, 2), 0);
    EXPECT_EQ(NihaalGallery_PlanExit(floor, 8, 3, -1, -1, FALSE, movement, 0), 0);
}

TEST("LNS: retired Scenic bystander is hidden in legacy cached templates")
{
    struct ObjectEventTemplate saved = gSaveBlock1Ptr->objectEventTemplates[0];
    s8 num = gSaveBlock1Ptr->location.mapNum, group = gSaveBlock1Ptr->location.mapGroup;
    bool32 hidden = FlagGet(FLAG_HIDE_OLDALE_GIRL);
    gSaveBlock1Ptr->objectEventTemplates[0] = (struct ObjectEventTemplate){
        .localId = LOCALID_OLDALE_RETIRED_GIRL, .x = 16, .y = 11, .flagId = 0,
    };
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_OLDALE_TOWN);
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_OLDALE_TOWN);
    FlagClear(FLAG_HIDE_OLDALE_GIRL);
    NihaalGallery_HideBystander();
    EXPECT(FlagGet(FLAG_HIDE_OLDALE_GIRL));
    EXPECT_EQ(gSaveBlock1Ptr->objectEventTemplates[0].flagId, FLAG_HIDE_OLDALE_GIRL);
    EXPECT_EQ(gSaveBlock1Ptr->objectEventTemplates[0].localId, 1);
    gSaveBlock1Ptr->objectEventTemplates[0] = saved;
    gSaveBlock1Ptr->location.mapNum = num;
    gSaveBlock1Ptr->location.mapGroup = group;
    if (!hidden)
        FlagClear(FLAG_HIDE_OLDALE_GIRL);
}

TEST("LNS: retired yard recovery matches only the removed map slot")
{
    EXPECT(NihaalGallery_IsRetiredYard(1, 14));
    EXPECT(!NihaalGallery_IsRetiredYard(1, 13));
    EXPECT(!NihaalGallery_IsRetiredYard(0, 14));
    EXPECT(!NihaalGallery_IsRetiredYard(MAP_GROUP(MAP_OLDALE_TOWN), MAP_NUM(MAP_OLDALE_TOWN)));
    EXPECT_EQ((uintptr_t)Overworld_GetMapHeaderByGroupAndId(1, 14),
        (uintptr_t)Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_OLDALE_TOWN), MAP_NUM(MAP_OLDALE_TOWN)));
}
