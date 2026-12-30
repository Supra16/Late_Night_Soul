#include "global.h"
#include "event_data.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "random.h"
#include "script.h"
#include "string_util.h"
#include "todd_gifts.h"
#include "constants/flags.h"
#include "constants/moves.h"
#include "constants/species.h"

#define TODD_OT_ID 0x544F4444

static const u8 sToddStoredOT[] = _("Thamill");
static const u8 sToddFullOT[] = _("T. Thamill");

static const struct
{
    enum Species species;
    enum Move move;
    u8 nickname[POKEMON_NAME_LENGTH + 1];
} sSigningBonuses[] =
{
    {SPECIES_FEEBAS, MOVE_ORIGIN_PULSE, _("Mavis")},
    {SPECIES_DARUMAKA, MOVE_PRECIPICE_BLADES, _("Damage")},
    {SPECIES_BELLSPROUT, MOVE_DRAGON_ASCENT, _("Shmurda")},
};

static void SetSigningBonusMoves(struct Pokemon *mon, enum Move signatureMove)
{
    GiveMonInitialMoveset(mon);
    if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_FEEBAS)
        GiveMoveToMon(mon, MOVE_TACKLE);
    if (GiveMoveToMon(mon, signatureMove) == MON_HAS_MAX_MOVES)
        DeleteFirstMoveAndGiveMoveToMon(mon, signatureMove);
}

void Todd_GiveSigningBonus(struct ScriptContext *ctx)
{
    u32 choice = gSpecialVar_Result;
    struct Pokemon mon;
    u8 otGender = MALE;

    Script_RequestEffects(SCREFF_V1 | SCREFF_SAVE);
    gSpecialVar_Result = MON_CANT_GIVE;
    if (choice >= ARRAY_COUNT(sSigningBonuses))
        return;

    CreateMonWithIVs(&mon, sSigningBonuses[choice].species, 12, Random32(),
                     OTID_STRUCT_PRESET(TODD_OT_ID), USE_RANDOM_IVS);
    SetMonData(&mon, MON_DATA_OT_NAME, sToddStoredOT);
    SetMonData(&mon, MON_DATA_OT_GENDER, &otGender);
    SetMonData(&mon, MON_DATA_NICKNAME, sSigningBonuses[choice].nickname);
    SetSigningBonusMoves(&mon, sSigningBonuses[choice].move);

    StringCopy(gStringVar1, sSigningBonuses[choice].nickname);
    gSpecialVar_Result = GiveScriptedMonToPlayer(&mon, PARTY_SIZE);
}

static bool32 RepairBonusMon(struct Pokemon *mon)
{
    if (GetMonData(mon, MON_DATA_OT_ID) != TODD_OT_ID || GetMonData(mon, MON_DATA_MOVE2) != MOVE_NONE)
        return FALSE;

    for (u32 i = 0; i < ARRAY_COUNT(sSigningBonuses); i++)
    {
        if (GetMonData(mon, MON_DATA_SPECIES) != sSigningBonuses[i].species
         || GetMonData(mon, MON_DATA_MOVE1) != sSigningBonuses[i].move)
            continue;

        SetBoxMonIVs(&mon->box, USE_RANDOM_IVS);
        SetSigningBonusMoves(mon, sSigningBonuses[i].move);
        CalculateMonStats(mon);
        return TRUE;
    }

    return FALSE;
}

void Todd_RepairSavedSigningBonus(void)
{
    if (!FlagGet(FLAG_TODD_BONUS_CLAIMED) || FlagGet(FLAG_TODD_STATS_REPAIRED))
        return;

    for (u32 i = 0; i < PARTY_SIZE; i++)
        RepairBonusMon(&gParties[B_TRAINER_PLAYER][i]);

    for (u32 box = 0; box < TOTAL_BOXES_COUNT; box++)
    {
        for (u32 slot = 0; slot < IN_BOX_COUNT; slot++)
        {
            struct BoxPokemon *boxMon = GetBoxedMonPtr(box, slot);
            if (GetBoxMonData(boxMon, MON_DATA_OT_ID) == TODD_OT_ID)
            {
                struct Pokemon mon;
                BoxMonToMon(boxMon, &mon);
                if (RepairBonusMon(&mon))
                    *boxMon = mon.box;
            }
        }
    }

    FlagSet(FLAG_TODD_STATS_REPAIRED);
}

const u8 *Todd_GetDisplayOTName(u32 otId, const u8 *otName)
{
    // The box format stores at most seven characters for an OT.
    if (otId == TODD_OT_ID && StringCompare(otName, sToddStoredOT) == 0)
        return sToddFullOT;

    return otName;
}
