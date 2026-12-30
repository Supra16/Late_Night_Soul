#ifndef GUARD_LNS_TRAINER_CUSTOM_H
#define GUARD_LNS_TRAINER_CUSTOM_H

// Late Night Soul: per-boss battle customizations, keyed by the opposing trainer.

bool32 LNS_IsFireStationMap(void);
bool32 LNS_IsAdhyaBattle(void);
bool32 LNS_IsTitosDeliMap(void);
bool32 LNS_IsTitosLudicoloBattle(void);
void TitosDeli_PreparePair(struct ScriptContext *ctx);

// Lets a specific trainer's Pokémon battle with an ability its species can't normally
// have (the engine otherwise falls back to a legal one). Called wherever the engine
// (re)assigns gBattleMons[battler].ability.
void LNS_TryApplyTrainerAbilityOverride(enum BattlerId battler);

// The "is reacting to <trainer>'s Mega Ring!" message, with the trainer's own key item
// (e.g. Sid's Binoculars). Returns NULL to use the default message.
const u8 *LNS_GetMegaReactingString(enum BattlerId battler);

// Saksham lab: ALYSSA and NICOLE attack each other, never the player. For their battlers
// it picks the move and target (a single-target attack on the partner, or a self-targeting
// move once the partner has fainted) and returns TRUE; otherwise FALSE and the AI decides.
bool32 LNS_TryChooseInfightingMove(enum BattlerId battler, u32 *moveIndex, enum BattlerId *target);

// Saksham lab: the insult-pair index for this battler's next infighting attack, or -1
// when the battler isn't one of ALYSSA/NICOLE attacking their standing partner.
s32 LNS_GetInfightingInsultIndex(enum BattlerId battler);

// Battle-script hook: plays the ALYSSA/NICOLE insult pair for the current attack.
void LNS_TryInfightingInsults(void);

// Advances to the next insult pair (called by the hook after NICOLE's reply).
void LNS_AdvanceInfightingInsults(void);

// Saksham lab: TRUE when the battler is SAKSHAM's Sakbot (SPECIES_ROTOM_SAKSHAM).
bool32 LNS_IsSakshamRotomSendOut(enum BattlerId battler);

// Saksham lab: plays Sakbot's one-time send-out line before it enters battle.
void LNS_TrySakshamRotomSendOutFainted(void);
void LNS_TrySakshamRotomSendOutAttacker(void);

// Saksham lab: keeps Sakbot as SAKSHAM's final Pokémon when switching in.
u32 LNS_AdjustSakshamSwitchIn(enum BattlerId battler, u32 chosenMonId, s32 lastId, enum BattlerId battlerIn1, enum BattlerId battlerIn2);

// Playtest shortcut: after the Gym Tester has been used, SID fields only his ace
// (the Mega Altaria), so a test run reaches the post-battle scene fast.
void LNS_TryShortenTestParty(struct Pokemon *party, u16 trainerNum);

// Gym Tester: moves the last Pokémon in the player's party to the front.
void LNS_MoveLastPartyMonToFront(void);

// Gym Tester: moves the whole party to the PC (SAKSHAM LAB gives a fresh one-mon team).
void LNS_SendPartyToPC(void);

#endif // GUARD_LNS_TRAINER_CUSTOM_H
