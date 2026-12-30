#include "global.h"
#include "battle.h"
#include "battle_controllers.h"
#include "battle_setup.h"
#include "battle_util.h"
#include "event_data.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "random.h"
#include "script.h"
#include "lns_trainer_custom.h"
#include "constants/abilities.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/maps.h"
#include "constants/moves.h"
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

bool32 LNS_IsTitosDeliMap(void)
{
    const struct WarpData *location = &gSaveBlock1Ptr->location;

    return location->mapGroup == MAP_GROUP(MAP_TITOS_DELI)
        && location->mapNum == MAP_NUM(MAP_TITOS_DELI);
}

bool32 LNS_IsTitosLudicoloBattle(void)
{
    return !(gBattleTypeFlags & (BATTLE_TYPE_TRAINER | BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED_LINK))
        && (gBattleTypeFlags & BATTLE_TYPE_DOUBLE)
        && LNS_IsTitosDeliMap()
        && GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_SPECIES) == SPECIES_LUDICOLO;
}

void TitosDeli_PreparePair(struct ScriptContext *ctx)
{
    u16 trainerId = gSpecialVar_0x8004;

    if (trainerId < TRAINER_TITOS_GREEN_1 || trainerId > TRAINER_TITOS_RED_3)
        return;

    CreateNPCTrainerPartyFromTrainer(gParties[B_TRAINER_OPPONENT_A], GetTrainerStructFromId(trainerId));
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
    { TRAINER_SUPRA_LEADER, SPECIES_RHYDON, ABILITY_NO_GUARD },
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

extern const u8 BattleScript_SakshamRotomSendOut[];

// Saksham lab: SAKSHAM's final Pokémon, Sakbot (SPECIES_ROTOM_SAKSHAM), gets a
// one-time send-out line before it enters battle.
bool32 LNS_IsSakshamRotomSendOut(enum BattlerId battler)
{
    return (gBattleTypeFlags & BATTLE_TYPE_TRAINER)
        && GetOpposingTrainerId(battler) == TRAINER_FLANNERY_1
        && gBattleMons[battler].species == SPECIES_ROTOM_SAKSHAM;
}

static void TrySakshamRotomPreSendOut(enum BattlerId battler)
{
    // Cmd_callnative is 1 opcode byte + 4-byte function pointer and leaves
    // gBattlescriptCurrInstr pointing at itself; advance before returning or calling.
    gBattlescriptCurrInstr += 5;
    if (!gBattleStruct->sakshamRotomSendOutShown && LNS_IsSakshamRotomSendOut(battler))
    {
        gBattleStruct->sakshamRotomSendOutShown = TRUE;
        gBattleScripting.battler = battler;
        BattleScriptCall(BattleScript_SakshamRotomSendOut);
    }
}

void LNS_TrySakshamRotomSendOutFainted(void)
{
    TrySakshamRotomPreSendOut(gBattlerFainted);
}

void LNS_TrySakshamRotomSendOutAttacker(void)
{
    TrySakshamRotomPreSendOut(gBattlerAttacker);
}

u32 LNS_AdjustSakshamSwitchIn(enum BattlerId battler, u32 chosenMonId, s32 lastId, enum BattlerId battlerIn1, enum BattlerId battlerIn2)
{
    struct Pokemon *party;
    u32 i;

    if (!(gBattleTypeFlags & BATTLE_TYPE_TRAINER)
        || GetOpposingTrainerId(battler) != TRAINER_FLANNERY_1
        || chosenMonId >= (u32)lastId)
        return chosenMonId;

    party = GetBattlerParty(battler);
    if (GetMonData(&party[chosenMonId], MON_DATA_SPECIES) != SPECIES_ROTOM_SAKSHAM)
        return chosenMonId;

    for (i = 0; i < (u32)lastId; i++)
    {
        if (i == chosenMonId)
            continue;
        if (GetMonData(&party[i], MON_DATA_SPECIES) == SPECIES_ROTOM_SAKSHAM)
            continue;
        if (IsValidForBattle(&party[i]) && i != gBattlerPartyIndexes[battlerIn1] && i != gBattlerPartyIndexes[battlerIn2])
            return i;
    }
    return chosenMonId;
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
{    enum BattlerId partner = GetPartnerBattler(battler);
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

#define LNS_INFIGHTING_INSULT_COUNT 12

s32 LNS_GetInfightingInsultIndex(enum BattlerId battler)
{
    enum BattlerId partner;

    if (!IsInfightingTrainer(battler))
        return -1;
    partner = GetPartnerBattler(battler);
    if (!IsBattlerAlive(partner) || !IsBattlerAlive(battler))
        return -1;
    // ALYSSA always opens a pair and NICOLE answers in the same turn.
    return (s32)((gBattleStruct->infightingInsultIndex + (GetOpposingTrainerId(battler) == TRAINER_KAYLEE ? LNS_INFIGHTING_INSULT_COUNT : 0)) % (LNS_INFIGHTING_INSULT_COUNT * 2));
}

void LNS_AdvanceInfightingInsults(void)
{
    // Called after NICOLE's reply: move on to the next pair.
    if (GetOpposingTrainerId(gBattlerAttacker) == TRAINER_KAYLEE)
        gBattleStruct->infightingInsultIndex = (gBattleStruct->infightingInsultIndex + 1) % LNS_INFIGHTING_INSULT_COUNT;
}

// Battle-script hook (callnative before BattleScript_Attackstring): ALYSSA and
// NICOLE trade an insult pair while attacking each other, cycling pair by pair.
extern const u8 BattleScript_InfightingInsults[];

void LNS_TryInfightingInsults(void)
{
    gBattlescriptCurrInstr += 5; // Step past this callnative (see TrySakshamRotomPreSendOut).
    if (LNS_GetInfightingInsultIndex(gBattlerAttacker) >= 0)
    {
        gBattleCommunication[MULTISTRING_CHOOSER] = (u16)LNS_GetInfightingInsultIndex(gBattlerAttacker);
        BattleScriptCall(BattleScript_InfightingInsults);
        LNS_AdvanceInfightingInsults();
    }
}


// Gym Tester runs only: the tester NPC is removed for release, so real players
// never have this flag and always face SID's full team.
void LNS_TryShortenTestParty(struct Pokemon *party, u16 trainerNum)
{
    u32 i;

    // Saksham lab prototype: every trainer sends out only their first Pokémon,
    // so test runs through the lab stay fast. SAKSHAM himself always fields
    // his full six-mon team, ending with ROTOM SAKSHAM.
    if (gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_SAKSHAM_LAB_PROTO)
     && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_SAKSHAM_LAB_PROTO)
     && trainerNum != TRAINER_FLANNERY_1)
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

static void MovePartyMonToFront(u32 slot)
{
    struct Pokemon *party = gParties[B_TRAINER_PLAYER];
    struct Pokemon mon = party[slot];

    for (u32 i = slot; i > 0; i--)
        party[i] = party[i - 1];
    party[0] = mon;
}

void LNS_MoveLastPartyMonToFront(void)
{
    u32 count = CalculatePlayerPartyCount();

    if (count > 1)
        MovePartyMonToFront(count - 1);
}

void LNS_LeadWithTestFlygon(struct ScriptContext *ctx)
{
    u32 count = CalculatePlayerPartyCount();

    Script_RequestEffects(SCREFF_V1 | SCREFF_SAVE);
    gSpecialVar_Result = FALSE;
    for (u32 i = 0; i < count; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];

        if (GetMonData(mon, MON_DATA_SPECIES_OR_EGG) == SPECIES_FLYGON
         && GetMonData(mon, MON_DATA_HELD_ITEM) == ITEM_FLYGONITE)
        {
            MovePartyMonToFront(i);
            gSpecialVar_Result = TRUE;
            return;
        }
    }
}

static void LevelSupraTestMon(struct Pokemon *mon, u32 species)
{
    u32 exp = gExperienceTables[gSpeciesInfo[species].growthRate][MAX_LEVEL];
    SetMonData(mon, MON_DATA_EXP, &exp);
    CalculateMonStats(mon);
}

void LNS_LevelSupraTestTeam(struct ScriptContext *ctx)
{
    struct Pokemon *party = gParties[B_TRAINER_PLAYER];
    u32 count = CalculatePlayerPartyCount();

    Script_RequestEffects(SCREFF_V1 | SCREFF_SAVE);
    LevelSupraTestMon(&party[0], SPECIES_FLYGON);
    gSpecialVar_Result = FALSE;
    for (u32 i = 1; i < count; i++)
    {
        struct Pokemon *mon = &party[i];
        if (GetMonData(mon, MON_DATA_SPECIES_OR_EGG) == SPECIES_ARCANINE
         && GetMonData(mon, MON_DATA_MOVE1) == MOVE_FLAMETHROWER
         && GetMonData(mon, MON_DATA_MOVE2) == MOVE_EXTREME_SPEED
         && GetMonData(mon, MON_DATA_MOVE3) == MOVE_CRUNCH
         && GetMonData(mon, MON_DATA_MOVE4) == MOVE_WILL_O_WISP)
        {
            LevelSupraTestMon(mon, SPECIES_ARCANINE);
            gSpecialVar_Result = TRUE;
            return;
        }
    }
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
