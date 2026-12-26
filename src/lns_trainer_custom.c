#include "global.h"
#include "battle.h"
#include "battle_controllers.h"
#include "battle_setup.h"
#include "battle_util.h"
#include "event_data.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "random.h"
#include "lns_trainer_custom.h"
#include "constants/abilities.h"
#include "constants/flags.h"
#include "constants/maps.h"
#include "constants/opponents.h"
#include "constants/species.h"

bool32 LNS_IsFireStationMap(void)
{
    const struct WarpData *location = &gSaveBlock1Ptr->location;

    return location->mapGroup == MAP_GROUP(MAP_MAUVILLE_CITY_GYM)
        && (location->mapNum == MAP_NUM(MAP_MAUVILLE_CITY_GYM)
         || location->mapNum == MAP_NUM(MAP_MAUVILLE_CITY_GYM_CREW_QUARTERS));
}

bool32 LNS_IsAdhyaBattle(void)
{
    return !(gBattleTypeFlags & (BATTLE_TYPE_TRAINER | BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED_LINK))
        && LNS_IsFireStationMap()
        && GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_SPECIES) == SPECIES_RATICATE_ALOLA;
}

// Late Night Soul: per-boss battle customizations, keyed by the opposing trainer.

// Ability overrides: one row per custom ability, matched on trainer and species.
struct TrainerAbilityOverride
{
    u16 trainerId;
    u16 species;
    enum Ability ability;
};

static const struct TrainerAbilityOverride sTrainerAbilityOverrides[] =
{
    // Gym 2: SID uses Brawly's trainer slot.
    { TRAINER_BRAWLY_1, SPECIES_SLAKING, ABILITY_WONDER_GUARD },
};

// Mega Evolution key items: the trainer's own stand-in for the Mega Ring.
struct TrainerMegaKeyItem
{
    u16 trainerId;
    const u8 *reactingString;
};

static const struct TrainerMegaKeyItem sTrainerMegaKeyItems[] =
{
    // Gym 2: SID's Binoculars (his ornithology gear), idea from Supra.
    { TRAINER_BRAWLY_1, COMPOUND_STRING("{B_ATK_NAME_WITH_PREFIX}'s {B_LAST_ITEM} is reacting to {B_ATK_TRAINER_NAME}'s Binoculars!") },
};

// The opposing trainer who owns this battler, or TRAINER_NONE for the player's side
// and wild battles.
static u32 GetOpposingTrainerId(enum BattlerId battler)
{
    if (!(gBattleTypeFlags & BATTLE_TYPE_TRAINER) || IsOnPlayerSide(battler))
        return TRAINER_NONE;
    if (GetBattlerTrainer(battler) == B_TRAINER_OPPONENT_B)
        return TRAINER_BATTLE_PARAM.opponentB;
    return TRAINER_BATTLE_PARAM.opponentA;
}

void LNS_TryApplyTrainerAbilityOverride(enum BattlerId battler)
{
    u32 i, trainerId = GetOpposingTrainerId(battler);

    if (trainerId == TRAINER_NONE)
        return;
    for (i = 0; i < ARRAY_COUNT(sTrainerAbilityOverrides); i++)
    {
        if (sTrainerAbilityOverrides[i].trainerId == trainerId
         && sTrainerAbilityOverrides[i].species == gBattleMons[battler].species)
        {
            gBattleMons[battler].ability = sTrainerAbilityOverrides[i].ability;
            return;
        }
    }
}

const u8 *LNS_GetMegaReactingString(enum BattlerId battler)
{
    u32 i, trainerId = GetOpposingTrainerId(battler);

    if (trainerId == TRAINER_NONE)
        return NULL;
    for (i = 0; i < ARRAY_COUNT(sTrainerMegaKeyItems); i++)
    {
        if (sTrainerMegaKeyItems[i].trainerId == trainerId)
            return sTrainerMegaKeyItems[i].reactingString;
    }
    return NULL;
}

// Saksham lab: ALYSSA (CINDY_2's slot) and NICOLE (KAYLEE's slot) both think SAKSHAM
// asked them to play WORD HUNT. In their double battle against the player they only
// attack each other: while the partner stands, a random usable single-target attack
// aimed at her; once she's down, a move that targets the user (their HONE CLAWS),
// so the player's Pokémon are never hit.
static const u16 sInfightingTrainers[] = { TRAINER_CINDY_2, TRAINER_KAYLEE };

static bool32 IsInfightingTrainer(enum BattlerId battler)
{
    u32 i, trainerId = GetOpposingTrainerId(battler);

    if (trainerId == TRAINER_NONE || !IsDoubleBattle())
        return FALSE;
    for (i = 0; i < ARRAY_COUNT(sInfightingTrainers); i++)
    {
        if (sInfightingTrainers[i] == trainerId)
            return TRUE;
    }
    return FALSE;
}

bool32 LNS_TryChooseInfightingMove(enum BattlerId battler, u32 *moveIndex, enum BattlerId *target)
{
    enum BattlerId partner = GetPartnerBattler(battler);
    bool32 attackPartner = IsBattlerAlive(partner);
    u32 i, count = 0, unusable;
    u8 options[MAX_MON_MOVES];

    if (!IsInfightingTrainer(battler))
        return FALSE;
    unusable = CheckMoveLimitations(battler, 0, MOVE_LIMITATIONS_ALL);
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        enum Move move = gBattleMons[battler].moves[i];

        if (move == MOVE_NONE || (unusable & (1u << i)))
            continue;
        if (attackPartner ? (!IsBattleMoveStatus(move) && GetMoveTarget(move) == TARGET_SELECTED)
                          : (GetMoveTarget(move) == TARGET_USER))
            options[count++] = i;
    }
    if (count == 0)
        return FALSE;
    *moveIndex = options[Random() % count];
    *target = attackPartner ? partner : battler;
    return TRUE;
}


// Gym Tester runs only: the tester NPC is removed for release, so real players
// never have this flag and always face SID's full team.
void LNS_TryShortenTestParty(struct Pokemon *party, u16 trainerNum)
{
    u32 i;

    // Saksham lab prototype: every trainer sends out only their first Pokémon,
    // so test runs through the lab stay fast.
    if (gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_SAKSHAM_LAB_PROTO)
     && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_SAKSHAM_LAB_PROTO))
    {
        for (i = 1; i < PARTY_SIZE; i++)
            ZeroMonData(&party[i]);
        return;
    }
    if (trainerNum != TRAINER_BRAWLY_1 || !FlagGet(FLAG_GYM2_TESTER_TEAM_GIVEN))
        return;
    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&party[i], MON_DATA_SPECIES) == SPECIES_ALTARIA)
            break;
    }
    if (i == PARTY_SIZE)
        return;
    if (i != 0)
        party[0] = party[i];
    for (i = 1; i < PARTY_SIZE; i++)
        ZeroMonData(&party[i]);
}

void LNS_MoveLastPartyMonToFront(void)
{
    u32 i, last = CalculatePlayerPartyCount();
    struct Pokemon mon;

    if (last < 2)
        return;
    last--;
    mon = gParties[B_TRAINER_PLAYER][last];
    for (i = last; i > 0; i--)
        gParties[B_TRAINER_PLAYER][i] = gParties[B_TRAINER_PLAYER][i - 1];
    gParties[B_TRAINER_PLAYER][0] = mon;
}

// Moves every party Pokémon to the PC, keeping any that don't fit if the PC is full.
void LNS_SendPartyToPC(void)
{
    u32 i;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];

        if (GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE && CopyMonToPC(mon) == MON_GIVEN_TO_PC)
            ZeroMonData(mon);
    }
    CompactPartySlots();
    CalculatePlayerPartyCount();
}
