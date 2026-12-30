// GUI::CHUD's unit (tools/tu_map.py unit 2751): refreshes the Aeion gauge from the player's inventory,
// rehooks the HUD's listener to the player's current item set and, when an Aeion id is held, updates the
// item display.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/DeferredSet.h"
#include "base/global/CStrId.h"
#include "game/CInventoryComponent.h"
#include "game/GUI/CHUD.h"
#include "game/GUI/UnkAeionIdList_ovb0017.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkTU2553.h"
#include "types.h"

using base::global::StringPoolEntry;

struct UnkInventory;

struct UnkClone_fn_71011e7f2c;
struct UnkClone_fn_71011e8720;
extern template void base::DeferredSet<UnkClone_fn_71011e7f2c>::Remove(UnkClone_fn_71011e7f2c*);
extern template void base::DeferredSet<UnkClone_fn_71011e8720>::Add(UnkClone_fn_71011e8720*);

// The ids the Aeion gauge reacts to, built by fn_71011df1b0 on first use.
struct UnkAeionIdEntry_ovb0017 {
    StringPoolEntry* id;
    u64 field_0x8;
};

void fn_71011cfd34(char* p0, f32 f0);

struct UnkHudItemSet_l1e2cac {
    u8 pad_0x0[0x40];
    f32 field_0x40;  // the Aeion's maximum
    f32 field_0x44;  // the Aeion
    u8 pad_0x48[0x10];
    base::DeferredSet<UnkClone_fn_71011e8720> set;  // 0x58
};

struct UnkHudItemOwner_l1e2cac {
    u8 pad_0x0[0x10];
    UnkHudItemSet_l1e2cac* items;  // 0x10
};

struct UnkHudItemHolder_l1e2cac {
    u8 pad_0x0[0xe8];
    UnkHudItemOwner_l1e2cac* owner;  // 0xe8
};

struct UnkHudGauge_l1e2cac {
    u8 pad_0x0[0x10];
    UnkGuiDisplayObject* target;  // 0x10
};

struct UnkHudItemView_l1e2cac {
    u8 pad_0x0[0x10];
    char* target;  // 0x10
};

// A callback bound to the HUD, registered in a set while `set` is not null.
struct UnkHudListener_l1e2cac {
    base::DeferredSet<UnkClone_fn_71011e7f2c>* set;
    void* object;
    void (*function)();
};

struct UnkHud_l1e2cac {
    u8 pad_0x0[0x2d8];
    UnkHudGauge_l1e2cac* aeion;  // 0x2d8
    UnkHudItemView_l1e2cac* item;  // 0x2e0
    u8 pad_0x2e8[0x98];
    UnkHudListener_l1e2cac listener;  // 0x380
};
static_assert(__builtin_offsetof(UnkHud_l1e2cac, listener) == 0x380, "layout");

// The change: the Aeion and its maximum, and whether it comes without its sound.
struct UnkAeionChange_l1e2de0 {
    f32 value;
    f32 max;
    bool silent;
};
struct UnkHud_l1e2de0;
bool fn_71011e2de0(UnkHud_l1e2de0* self, UnkAeionChange_l1e2de0 change);

void fn_71011e2cac(UnkHud_l1e2cac* self) {
    auto* player = reinterpret_cast<UnkActor*>(fn_7100dec788(g_unk_7101d47310));
    if (!player)
        return;
    fn_71011df1b0();
    bool found = false;
    UnkAeionIdEntry_ovb0017* end = g_unk_7172a10040.data + g_unk_7172a10040.count;
    for (UnkAeionIdEntry_ovb0017* e = g_unk_7172a10040.data; e != end; ++e)
        found |= fn_71011428bc(player->field_0x270, *reinterpret_cast<const CGameBBPropID*>(e));
    if (self->aeion && self->aeion->target)
        fn_71011cdce8(self->aeion->target, found);
    if (!player->field_0x2e0 || !static_cast<UnkHudItemHolder_l1e2cac*>(player->field_0x2e0)->owner)
        return;
    UnkHudItemSet_l1e2cac* items = static_cast<UnkHudItemHolder_l1e2cac*>(player->field_0x2e0)->owner->items;
    if (!items)
        return;
    UnkHudListener_l1e2cac& listener = self->listener;
    if (listener.set) {
        listener.set->Remove(reinterpret_cast<UnkClone_fn_71011e7f2c*>(&listener));
        listener.set = nullptr;
    }
    listener.set = reinterpret_cast<base::DeferredSet<UnkClone_fn_71011e7f2c>*>(&items->set);
    items->set.Add(reinterpret_cast<UnkClone_fn_71011e8720*>(&listener));
    if (found) {
        fn_71011cfd34(self->item ? self->item->target : nullptr, 0.0f);
        fn_71011e2de0(reinterpret_cast<UnkHud_l1e2de0*>(self), {items->field_0x44, items->field_0x40, true});
    }
}
