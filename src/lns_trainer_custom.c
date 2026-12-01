#include "global.h"
#include "battle.h"
#include "battle_controllers.h"
#include "battle_setup.h"
#include "lns_trainer_custom.h"
#include "constants/abilities.h"
#include "constants/opponents.h"
#include "constants/species.h"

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

// Battle intro messages, replacing "You are challenged by <trainer>!".
struct TrainerIntroMessage
{
    u16 trainerId;
    const u8 *string;
};

static const struct TrainerIntroMessage sTrainerIntroMessages[] =
{
    // Gym 2, gate 1: KIMONO GIRL CAROLINE (Jocelyn's slot).
    { TRAINER_JOCELYN, COMPOUND_STRING("You are EXcommunicated by\n{B_TRAINER1_NAME_WITH_CLASS}!\p") },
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

const u8 *LNS_GetTrainerIntroString(u32 trainerId)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sTrainerIntroMessages); i++)
    {
        if (sTrainerIntroMessages[i].trainerId == trainerId)
            return sTrainerIntroMessages[i].string;
    }
    return NULL;
}
