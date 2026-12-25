#include "global.h"
#include "battle_setup.h"
#include "battle_main.h"
#include "event_data.h"
#include "fieldmap.h"
#include "overworld.h"
#include "test/battle.h"
#include "test/test.h"
#include "constants/items.h"
#include "constants/map_groups.h"
#include "constants/metatile_labels.h"
#include "constants/moves.h"
#include "constants/opponents.h"
#include "constants/vars.h"

static bool32 CrewTileWalkable(u16 x, u16 y)
{
    return MapGridGetCollisionAt(x + MAP_OFFSET, y + MAP_OFFSET) == 0;
}

TEST("LNS: Fire Station restores pump, dispatch and chase routes")
{
    struct MapHeader previousMap = gMapHeader;
    u32 i;

    gMapHeader = *Overworld_GetMapHeaderByGroupAndId(
        MAP_GROUP(MAP_MAUVILLE_CITY_GYM_CREW_QUARTERS), MAP_NUM(MAP_MAUVILLE_CITY_GYM_CREW_QUARTERS));
    ClearTrainerFlag(TRAINER_ANANYA);
    ClearTrainerFlag(TRAINER_ANTRA);
    ClearTrainerFlag(TRAINER_ADHYA);
    VarSet(VAR_TEMP_0, 0);
    VarSet(VAR_TEMP_1, 0);
    VarSet(VAR_TEMP_2, 0);
    VarSet(VAR_TEMP_4, 0);
    VarSet(VAR_TEMP_5, 0);
    VarSet(VAR_TEMP_6, 0);
    VarSet(VAR_TEMP_7, 1);
    VarSet(VAR_TEMP_8, 0);
    InitMap();
    EXPECT(!CrewTileWalkable(3, 33));
    EXPECT(!CrewTileWalkable(11, 31));
    EXPECT(!CrewTileWalkable(7, 28));
    EXPECT(!CrewTileWalkable(7, 21));
    EXPECT(!CrewTileWalkable(7, 18));
    EXPECT(CrewTileWalkable(2, 14));
    EXPECT(!CrewTileWalkable(7, 6));
    EXPECT(!CrewTileWalkable(7, 7));

    VarSet(VAR_TEMP_0, 1);
    InitMap();
    EXPECT(CrewTileWalkable(3, 33));
    EXPECT(CrewTileWalkable(4, 33));
    EXPECT(!CrewTileWalkable(11, 31));

    SetTrainerFlag(TRAINER_ANANYA);
    InitMap();
    for (i = 7; i <= 10; i++)
        EXPECT(!CrewTileWalkable(i, 31));
    EXPECT(CrewTileWalkable(11, 31));
    EXPECT(CrewTileWalkable(12, 31));
    EXPECT(CrewTileWalkable(7, 28));
    EXPECT(CrewTileWalkable(8, 28));
    EXPECT(!CrewTileWalkable(7, 21));

    VarSet(VAR_TEMP_2, 1);
    InitMap();
    EXPECT(CrewTileWalkable(7, 21));
    EXPECT(CrewTileWalkable(8, 21));
    EXPECT(!CrewTileWalkable(7, 18));

    SetTrainerFlag(TRAINER_ANTRA);
    VarSet(VAR_TEMP_2, 0);
    VarSet(VAR_TEMP_5, 3);
    InitMap();
    EXPECT(CrewTileWalkable(7, 21));
    EXPECT(CrewTileWalkable(8, 18));
    EXPECT(CrewTileWalkable(7, 6));
    EXPECT(CrewTileWalkable(7, 7));
    EXPECT(!CrewTileWalkable(2, 14));
    EXPECT(!CrewTileWalkable(3, 16));
    EXPECT(!CrewTileWalkable(7, 4));

    SetTrainerFlag(TRAINER_ADHYA);
    InitMap();
    EXPECT(CrewTileWalkable(7, 4));
    EXPECT(CrewTileWalkable(8, 4));
    EXPECT(CrewTileWalkable(8, 5));
    EXPECT(!CrewTileWalkable(2, 14));
    EXPECT(!CrewTileWalkable(3, 16));
    EXPECT_EQ(MapGridGetMetatileIdAt(11 + MAP_OFFSET, 2 + MAP_OFFSET), METATILE_MauvilleGym_FirePole);
    EXPECT_EQ(MapGridGetMetatileIdAt(13 + MAP_OFFSET, 1 + MAP_OFFSET), 0x288);

    ClearTrainerFlag(TRAINER_ANANYA);
    ClearTrainerFlag(TRAINER_ANTRA);
    ClearTrainerFlag(TRAINER_ADHYA);
    VarSet(VAR_TEMP_0, 0);
    VarSet(VAR_TEMP_4, 0);
    VarSet(VAR_TEMP_5, 0);
    VarSet(VAR_TEMP_6, 0);
    VarSet(VAR_TEMP_7, 0);
    VarSet(VAR_TEMP_8, 0);
    gMapHeader = previousMap;
}

WILD_BATTLE_TEST("LNS: Adhya has smart AI and can survive a hit to Counter in both Fire Station rooms")
{
    u16 map;

    PARAMETRIZE { map = MAP_MAUVILLE_CITY_GYM_CREW_QUARTERS; }
    PARAMETRIZE { map = MAP_MAUVILLE_CITY_GYM; }
    GIVEN {
        gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(map);
        gSaveBlock1Ptr->location.mapNum = MAP_NUM(map);
        PLAYER(SPECIES_MACHAMP) { Level(60); }
        OPPONENT(SPECIES_RATICATE_ALOLA) {
            Level(23);
            MaxHP(20);
            HP(20);
            Item(ITEM_FOCUS_SASH);
            Moves(MOVE_COUNTER, MOVE_QUICK_ATTACK, MOVE_SUPER_FANG, MOVE_CRUNCH);
        }
    } WHEN {
        TURN { MOVE(player, MOVE_BRICK_BREAK); MOVE(opponent, MOVE_COUNTER); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_BRICK_BREAK, player);
        HP_BAR(opponent, hp: 1);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_COUNTER, opponent);
        HP_BAR(player);
    } THEN {
        EXPECT(IsWildMonSmart());
        EXPECT_EQ(opponent->hp, 1);
        EXPECT_EQ(opponent->item, ITEM_NONE);
    }
}
