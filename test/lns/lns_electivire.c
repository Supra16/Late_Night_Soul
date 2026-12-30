#include "global.h"
#include "test/battle.h"
#include "test/overworld_script.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "event_data.h"
#include "item.h"
#include "data.h"
#include "constants/form_change_types.h"

extern u16 LateNightFindOriginalStarter(void);

TEST("LNS: Mega Electivire has unique IDs and a standard plus-100 stat budget")
{
    const struct SpeciesInfo *base = &gSpeciesInfo[SPECIES_ELECTIVIRE];
    const struct SpeciesInfo *mega = &gSpeciesInfo[SPECIES_ELECTIVIRE_MEGA];
    EXPECT_EQ(SPECIES_ELECTIVIRE_MEGA, 1576);
    EXPECT_EQ(ITEM_ELECTIVIRITE, 884);
    EXPECT(mega->isMegaEvolution);
    EXPECT_EQ((u32)mega->natDexNum, (u32)base->natDexNum);
    EXPECT_EQ(mega->types[0], TYPE_ELECTRIC);
    EXPECT_EQ(mega->baseHP, base->baseHP);
    EXPECT_EQ(mega->backPicSize, MON_COORDS_SIZE(64, 64));
    EXPECT_EQ(mega->backPicYOffset, 0);
    EXPECT_EQ(mega->baseHP + mega->baseAttack + mega->baseDefense + mega->baseSpAttack + mega->baseSpDefense + mega->baseSpeed,
        base->baseHP + base->baseAttack + base->baseDefense + base->baseSpAttack + base->baseSpDefense + base->baseSpeed + 100);
}

TEST("LNS: Electivirite activates only Electivire and Mega Electivire reverts")
{
    struct FormChangeContext ctx = {
        .method = FORM_CHANGE_BATTLE_MEGA_EVOLUTION_ITEM,
        .currentSpecies = SPECIES_ELECTIVIRE,
        .heldItem = ITEM_ELECTIVIRITE,
    };
    EXPECT_EQ(GetFormChangeTargetSpecies_Internal(ctx), SPECIES_ELECTIVIRE_MEGA);
    ctx.heldItem = ITEM_NONE;
    EXPECT_EQ(GetFormChangeTargetSpecies_Internal(ctx), SPECIES_ELECTIVIRE);
    ctx.heldItem = ITEM_ELECTIVIRITE;
    ctx.currentSpecies = SPECIES_ELECTABUZZ;
    EXPECT_EQ(GetFormChangeTargetSpecies_Internal(ctx), SPECIES_ELECTABUZZ);
    ctx.currentSpecies = SPECIES_ELECTIVIRE_MEGA;
    ctx.method = FORM_CHANGE_END_BATTLE;
    EXPECT_EQ(GetFormChangeTargetSpecies_Internal(ctx), SPECIES_ELECTIVIRE);
    ctx.method = FORM_CHANGE_FAINT;
    EXPECT_EQ(GetFormChangeTargetSpecies_Internal(ctx), SPECIES_ELECTIVIRE);
    EXPECT_EQ(gItemsInfo[ITEM_ELECTIVIRITE].holdEffect, HOLD_EFFECT_MEGA_STONE);
}

TEST("LNS: scientist's real gift helper gives Lv100 Electivire holding Electivirite")
{
    ZeroPlayerPartyMons();
    ResetPokemonStorageSystem();
    RUN_OVERWORLD_SCRIPT(
        call LateNight_EventScript_GiveElectivireMon;
    );
    EXPECT_EQ(CalculatePlayerPartyCount(), 1);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES), SPECIES_ELECTIVIRE);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_LEVEL), 100);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HELD_ITEM), ITEM_ELECTIVIRITE);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_MOVE1), MOVE_THUNDER_PUNCH);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_MOVE2), MOVE_ICE_PUNCH);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_MOVE3), MOVE_EARTHQUAKE);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_MOVE4), MOVE_REST);
}

TEST("LNS: scientist's Electivire can go to the PC without replacing a full party")
{
    ZeroPlayerPartyMons();
    ResetPokemonStorageSystem();
    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        RUN_OVERWORLD_SCRIPT(givemon SPECIES_WOBBUFFET, 5;);
    }
    CalculatePlayerPartyCount();
    RUN_OVERWORLD_SCRIPT(
        call LateNight_EventScript_GiveElectivireMon;
    );
    EXPECT_EQ(CalculatePlayerPartyCount(), PARTY_SIZE);
    for (u32 i = 0; i < PARTY_SIZE; i++)
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES), SPECIES_WOBBUFFET);
    EXPECT_EQ(CountStorageNonEggMons(), 1);
    EXPECT_EQ(GetBoxMonDataAt(0, 0, MON_DATA_SPECIES), SPECIES_ELECTIVIRE);
    EXPECT_EQ(GetBoxMonDataAt(0, 0, MON_DATA_HELD_ITEM), ITEM_ELECTIVIRITE);
}

TEST("LNS: the Lv100 scientist gift is not mistaken for an older save's starter")
{
    ZeroPlayerPartyMons();
    RUN_OVERWORLD_SCRIPT(
        call LateNight_EventScript_GiveElectivireMon;
        givemon SPECIES_CUBCHOO, 10;
    );
    EXPECT_EQ(LateNightFindOriginalStarter(), SPECIES_CUBCHOO);
    ZeroPlayerPartyMons();
    RUN_OVERWORLD_SCRIPT(givemon SPECIES_ELEKID, 10;);
    EXPECT_EQ(LateNightFindOriginalStarter(), SPECIES_ELEKID);
    ZeroPlayerPartyMons();
    RUN_OVERWORLD_SCRIPT(givemon SPECIES_TRAPINCH, 10;);
    EXPECT_EQ(LateNightFindOriginalStarter(), SPECIES_TRAPINCH);
}

SINGLE_BATTLE_TEST("LNS: Electivire Mega Evolves in battle with the custom stone")
{
    GIVEN {
        PLAYER(SPECIES_ELECTIVIRE) { Item(ITEM_ELECTIVIRITE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); }
    } SCENE {
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_MEGA_EVOLUTION, player);
    } THEN {
        EXPECT_EQ(player->species, SPECIES_ELECTIVIRE_MEGA);
        EXPECT_EQ(player->ability, ABILITY_DREAMERS_COURAGE);
    }
}

TEST("LNS: Elekid and Electabuzz evolve by level only and Electivire learns Rest on evolution")
{
    const struct Evolution *elekidEvo = GetSpeciesEvolutions(SPECIES_ELEKID);
    const struct Evolution *buzzEvo = GetSpeciesEvolutions(SPECIES_ELECTABUZZ);
    const struct LevelUpMove *learnset = GetSpeciesLevelUpLearnset(SPECIES_ELECTIVIRE);
    bool32 foundEvoRest = FALSE;

    EXPECT_EQ(elekidEvo[0].method, EVO_LEVEL);
    EXPECT_EQ(elekidEvo[0].param, 16);
    EXPECT_EQ(elekidEvo[0].targetSpecies, SPECIES_ELECTABUZZ);
    EXPECT_EQ(elekidEvo[0].params, NULL);
    EXPECT_EQ(elekidEvo[1].method, EVOLUTIONS_END);

    EXPECT_EQ(buzzEvo[0].method, EVO_LEVEL);
    EXPECT_EQ(buzzEvo[0].param, 36);
    EXPECT_EQ(buzzEvo[0].targetSpecies, SPECIES_ELECTIVIRE);
    EXPECT_EQ(buzzEvo[0].params, NULL);
    EXPECT_EQ(buzzEvo[1].method, EVOLUTIONS_END);

    for (u32 i = 0; learnset[i].move != LEVEL_UP_MOVE_END; i++)
    {
        if (learnset[i].level == 0 && learnset[i].move == MOVE_REST)
            foundEvoRest = TRUE;
    }
    EXPECT(foundEvoRest);
}
