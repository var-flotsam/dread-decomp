// CSpecialEnergyComponent unit (tools/tu_map.py): fn_7100a1f998 sets the maximum special energy, writes it
// to the player's inventory (ITEM_MAX_SPECIAL_ENERGY) and tells the energy listeners.
// Names and layouts are placeholders.
#include "base/UnkCloneHelpers.h"
#include "base/DeferredSet.h"
#include "base/global/CStrId.h"
#include "game/CInventoryComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkPlayer.h"
#include "game/UnkTU2553.h"
#include "types.h"

using base::DeferredCallback;
using base::DeferredSet;

// What the energy listeners receive: the energy, its maximum and a flag.
struct UnkSpecialEnergyEvent_ovb0043 {
    f32 energy;
    f32 max;
    bool field_0x8;
};

void fn_7100a20438(DeferredSet<DeferredCallback<UnkSpecialEnergyEvent_ovb0043>>* s,
                   const UnkSpecialEnergyEvent_ovb0043* event);

struct UnkLifeComponent;

struct UnkSpecialEnergyComponent_la1f998 {
    u8 pad_0x0[0x30];
    UnkPlayer* actor;
    u8 pad_0x38[0x8];
    f32 max;
    f32 energy;
    u8 pad_0x48[0x10];
    DeferredSet<DeferredCallback<UnkSpecialEnergyEvent_ovb0043>> listeners;
};
static_assert(__builtin_offsetof(UnkSpecialEnergyComponent_la1f998, listeners) == 0x58, "");

static inline const CGameBBPropID& ItemId_la1f998(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100a1f998(UnkLifeComponent* life, f32 max) {
    UnkSpecialEnergyComponent_la1f998* self = reinterpret_cast<UnkSpecialEnergyComponent_la1f998*>(life);
    f32 high = self->max + 1e-05f;
    f32 low = self->max - 1e-05f;
    if (!(max <= high && max >= low)) {
        self->max = max;
        UnkPlayer* player = fn_7100dec788(g_unk_7101d47310);
        if (!player)
            player = self->actor;
        if (player) {
            if (UnkInventory* inventory = player->inventory)
                fn_7101142a28(inventory, ItemId_la1f998(g_unk_717275a158), true, true, true, self->max, 0.0f);
        }
        UnkSpecialEnergyEvent_ovb0043 event;
        event.energy = self->energy;
        event.max = self->max;
        event.field_0x8 = true;
        fn_7100a20438(&self->listeners, &event);
    }
}
