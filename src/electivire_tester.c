#include "global.h"
#include "electivire_tester.h"
#include "event_object_movement.h"
#include "overworld.h"
#include "constants/event_objects.h"

void ElectivireTester_EnsureObject(void)
{
    u8 id;
    u8 slot, localId;
    const struct ObjectEventTemplate *template;
    if (gSaveBlock1Ptr->location.mapGroup != MAP_GROUP(MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_1F))
        return;
    if (gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_1F))
    {
        slot = 8;
        localId = LOCALID_HOME_ELECTIVIRE_TESTER;
    }
    else if (gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F))
    {
        slot = 18;
        localId = LOCALID_BEDROOM_ELECTIVIRE_TESTER;
    }
    else
        return;
    if (gMapHeader.events->objectEventCount <= slot)
        return;
    template = &gMapHeader.events->objectEvents[slot];
    if (template->localId != localId)
        return;
    // Append only the new slot; retain all old NPC positions in existing saves.
    gSaveBlock1Ptr->objectEventTemplates[slot] = *template;
    if (TryGetObjectEventIdByLocalIdAndMap(localId,
        gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup, &id))
        TrySpawnObjectEvent(localId,
            gSaveBlock1Ptr->location.mapNum, gSaveBlock1Ptr->location.mapGroup);
}
