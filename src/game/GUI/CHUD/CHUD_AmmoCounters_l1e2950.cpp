// GUI::CHUD (unit 2751): the missile and power bomb counters. On a change of the ammo or its maximum,
// unless the HUD is hidden or the weapon's animation is playing, each shows "current / max" and fires its
// fill and empty events. They share a file because fn_71011e47d0's bytes show both bodies were visible to
// it. Names and layouts are placeholders.
#include <stdio.h>

#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CInventoryComponent.h"
#include "game/GUI/CHUD.h"
#include "game/GUI/CLabel.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2747.h"
#include "types.h"

using base::global::CRntString;
using base::reflection::ReflectedObject;

struct UnkInventory;
using UnkGuiObj = UnkGuiDisplayObject;

// The classes of GUI::CHUD::CMissileAnimation and CBombAnimation (what fn_71011dd568 and fn_71011dd7e0 return).
__attribute__((visibility("hidden"))) extern base::reflection::CClass g_unk_7172a102d8;
__attribute__((visibility("hidden"))) extern base::reflection::CClass g_unk_7172a10410;

// A reference to a display object of the HUD's layout.
struct UnkHudRef_2950 {
    u8 pad_0x0[0x10];
    UnkGuiDisplayObject* target;  // 0x10
};

struct UnkHud_2950;

struct UnkHudVtable_2950 {
    void* slots[0x3d];
    void (*SendEvent)(UnkHud_2950* self, const char* name, bool flag);  // 0x1e8
};

struct UnkHud_2950 {
    UnkHudVtable_2950* vtable;
    u8 pad_0x8[0x22e];
    bool hidden;  // 0x236
    u8 pad_0x237[0x31];
    UnkHudRef_2950* missile_label;  // 0x268
    UnkHudRef_2950* bomb_label;     // 0x270
    u8 pad_0x278[0x8];
    UnkHudRef_2950* missile_icon;  // 0x280
    u8 pad_0x288[0x10];
    UnkHudRef_2950* bomb_icon;  // 0x298
    u8 pad_0x2a0[0xa0];
    ReflectedObject** animations;  // 0x340
    u32 animation_count;  // 0x348
};
static_assert(__builtin_offsetof(UnkHud_2950, bomb_icon) == 0x298, "UnkHud_2950 layout");
static_assert(__builtin_offsetof(UnkHud_2950, animation_count) == 0x348, "UnkHud_2950 layout");

// The item-change message: the changed item's id and whether ammo was added.
struct UnkItemChange_2950 {
    base::global::CStrId item;
    u8 pad_0x8[4];
    bool filled;  // 0xc
};

static inline CGameBBPropID& Qid_2950(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

static inline UnkGuiDisplayObject* Target(UnkHudRef_2950* ref) {
    return ref ? ref->target : nullptr;
}

bool CHUD_UpdateMissileCounterOnItemChange(UnkHud_2950* self, const UnkItemChange_2950* change) {
    if (self->hidden)
        return false;
    ReflectedObject** end = self->animations + self->animation_count;
    for (ReflectedObject** it = self->animations; it != end; ++it) {
        ReflectedObject* animation = *it;
        if (!animation)
            continue;
        const base::reflection::CClass* type = animation->refl_GetDynamicClass();
        // The class getter runs for its registration; the class itself is compared.
        fn_71011dd568();
        if (fn_710009d50c(type, &g_unk_7172a102d8))
            return false;
    }

    if (!(change->item == Qid_2950(g_unk_717275a1d8).id) && !(change->item == Qid_2950(g_unk_717275a218).id))
        return false;
    if (!Target(self->missile_label) || !Target(self->missile_icon))
        return false;
    UnkInventory* inventory = static_cast<UnkInventory*>(fn_7100df55e4(g_unk_7101d47310));
    if (!inventory)
        return false;

    s32 current = fn_71011442a0(inventory, Qid_2950(g_unk_717275a1d8), 0);
    s32 max = fn_71011442a0(inventory, Qid_2950(g_unk_717275a218), 0);
    fn_71011cdce8(Target(self->missile_label), false);
    fn_71011cdce8(Target(self->missile_icon), false);
    if (max >= 1) {
        fn_71011cdce8(Target(self->missile_label), true);
        fn_71011cdce8(Target(self->missile_icon), true);
        char text[16];
        sprintf(text, "%i / %i", current, max);
        UnkGuiDisplayObject* label = Target(self->missile_label);
        fn_71011ec424(label, CRntString(text));
        self->missile_label->target->vf_0x88();
        fn_71011cd5a0(Target(self->missile_label));
    }
    if (change->filled)
        self->vtable->SendEvent(self, "OnMissileFill", false);
    if (current <= 0)
        self->vtable->SendEvent(self, "OnMissileEmpty", false);
    return false;
}

bool fn_71011e42cc(UnkHud_2950* self, const UnkItemChange_2950* change) {
    if (self->hidden)
        return false;
    ReflectedObject** end = self->animations + self->animation_count;
    for (ReflectedObject** it = self->animations; it != end; ++it) {
        ReflectedObject* animation = *it;
        if (!animation)
            continue;
        const base::reflection::CClass* type = animation->refl_GetDynamicClass();
        // The class getter runs for its registration; the class itself is compared.
        fn_71011dd7e0();
        if (fn_710009d50c(type, &g_unk_7172a10410))
            return false;
    }

    if (!(change->item == Qid_2950(g_unk_717275a818).id) && !(change->item == Qid_2950(g_unk_717275a258).id) &&
        !(change->item == Qid_2950(g_unk_717275a298).id))
        return false;
    UnkGuiDisplayObject* label = Target(self->bomb_label);
    UnkGuiDisplayObject* icon = Target(self->bomb_icon);
    if (!label || !icon)
        return false;
    UnkInventory* inventory = static_cast<UnkInventory*>(fn_7100df55e4(g_unk_7101d47310));
    if (!inventory)
        return false;

    s32 current = fn_71011442a0(inventory, Qid_2950(g_unk_717275a258), 0);
    s32 max = fn_71011442a0(inventory, Qid_2950(g_unk_717275a298), 0);
    fn_71011cdce8(label, false);
    fn_71011cdce8(icon, false);
    bool owned = fn_71011428bc(inventory, Qid_2950(g_unk_717275a818));
    if (max < 1 || !owned)
        return false;
    fn_71011cdce8(label, true);
    fn_71011cdce8(icon, true);
    char text[16];
    sprintf(text, "%i / %i", current, max);
    fn_71011ec424(label, CRntString(text));
    label->vf_0x88();
    fn_71011cd5a0(label);
    if (change->filled)
        self->vtable->SendEvent(self, "OnBombFill", false);
    if (current <= 0)
        self->vtable->SendEvent(self, "OnBombEmpty", false);
    return false;
}

// Each takes its message by value, as the refresh below builds one per counter.
static inline void SendMissileChange(UnkHud_2950* self, UnkItemChange_2950 change) {
    CHUD_UpdateMissileCounterOnItemChange(self, &change);
}

static inline void SendBombChange(UnkHud_2950* self, UnkItemChange_2950 change) {
    fn_71011e42cc(self, &change);
}

// Tells the missile counter that the missile maximum changed, with no ammo added.
void fn_71011e2824(UnkHud_2950* self) {
    const base::global::CStrId id = Qid_2950(g_unk_717275a218).id;
    SendMissileChange(self, UnkItemChange_2950{id});
}

// When the game has a player, refreshes both counters with a change of each maximum.
bool fn_71011e47d0(UnkHud_2950* self) {
    if (fn_7100defcd4(g_unk_7101d47310)) {
        {
            base::global::CStrId id = Qid_2950(g_unk_717275a218).id;
            SendMissileChange(self, UnkItemChange_2950{id, {}, true});
        }
        {
            base::global::CStrId id = Qid_2950(g_unk_717275a298).id;
            SendBombChange(self, UnkItemChange_2950{id, {}, true});
        }
    }
    return false;
}

// The missile-change callback: passes a copy of the item-change message to the counter update.
bool fn_71011e7c18(UnkHud_2950* self, const UnkItemChange_2950* change) {
    UnkItemChange_2950 copy = *change;
    CHUD_UpdateMissileCounterOnItemChange(self, &copy);
    return false;
}
// The bomb-change callback: passes a copy of the item-change message to the counter update.
bool fn_71011e7cbc(UnkHud_2950* self, const UnkItemChange_2950* change) {
    UnkItemChange_2950 copy = *change;
    fn_71011e42cc(self, &copy);
    return false;
}
