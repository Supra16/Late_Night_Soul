#ifndef GUARD_LNS_TRAINER_CUSTOM_H
#define GUARD_LNS_TRAINER_CUSTOM_H

// Late Night Soul: per-boss battle customizations, keyed by the opposing trainer.

// Lets a specific trainer's Pokémon battle with an ability its species can't normally
// have (the engine otherwise falls back to a legal one). Called wherever the engine
// (re)assigns gBattleMons[battler].ability.
void LNS_TryApplyTrainerAbilityOverride(enum BattlerId battler);

// The "is reacting to <trainer>'s Mega Ring!" message, with the trainer's own key item
// (e.g. Sid's Binoculars). Returns NULL to use the default message.
const u8 *LNS_GetMegaReactingString(enum BattlerId battler);

// Replaces "You are challenged by <trainer>!" for specific trainers. Returns NULL to
// use the default.
const u8 *LNS_GetTrainerIntroString(u32 trainerId);

#endif // GUARD_LNS_TRAINER_CUSTOM_H
