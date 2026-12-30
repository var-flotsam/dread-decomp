// GUI::CHUD (unit 2751): the ids the Aeion gauge reacts to (ITEM_OPTIC_CAMOUFLAGE, ITEM_GHOST_AURA, ITEM_SONAR),
// built on first use, the gauge's refresh from the player's inventory, its reset when one of the ids changes and
// the bound callback that forwards a change to the reset.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <initializer_list>

#include "base/DeferredSet.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CInventoryComponent.h"
#include "game/CSpecialEnergyComponent.h"
#include "game/GUI/CHUD.h"
#include "game/GUI/UnkAeionIdList_ovb0017.h"
#include "game/GUI/UnkAeionIdStorage.h"
#include "game/UnkActor.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU2553.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPoolEntry;

struct UnkPlayer;
struct UnkLifeComponent;

// A string id with a value (base::global::CRntVector's element in fn_71011df420).
struct UnkHudIdValue_ovb0017 {
    CStrId id;
    u64 value;

    // The value is copied bitwise: the original reloads the array's count and the string pool
    // after storing it.
    UnkHudIdValue_ovb0017(const UnkHudIdValue_ovb0017& other) : id(other.id) {
        value = other.value;
    }
};

using UnkHudIdValueVector_ovb0017 = base::global::CRntVector<UnkHudIdValue_ovb0017>;

void fn_71011df420(UnkHudIdValueVector_ovb0017* self, std::initializer_list<UnkHudIdValue_ovb0017> items,
                   u32 step, base::IAllocator* allocator, u32 flags);

inline UnkAeionIdStorage_l1df1b0::UnkAeionIdStorage_l1df1b0(std::initializer_list<UnkHudIdValue_ovb0017> items) {
    fn_71011df420(reinterpret_cast<UnkHudIdValueVector_ovb0017*>(array), items, 10, nullptr, 0xf);
}

// The item's qualified id (built on first use), read as a list element: the id and its source.
static inline const UnkHudIdValue_ovb0017& ItemId(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), CStrId::Empty());
    return reinterpret_cast<const UnkHudIdValue_ovb0017&>(qid);
}

// Statics of this TU that aren't reconstructed: padding that puts the descriptors at
// their original offsets in the TU's merged globals (see layout_gap in gen_reflection.py).
namespace {
alignas(8) char unk_statics_0[0x20];
char unk_statics_anchor;
}  // namespace
// CLEANUP(steering): padding: the unit's unwritten 0x20 bytes of statics between the list's guard and the list
void refl_UnkStaticsUse_71011df1b0(void** out) {
    out[0] = unk_statics_0;
    out[1] = &unk_statics_anchor;
}

// CLEANUP(steering): padding: the unit's unwritten 0x20 bytes of statics between the list's guard and the list
UnkAeionIdList_ovb0017& fn_71011df1b0() {
    static UnkAeionIdStorage_l1df1b0 s_ids{
        {ItemId(g_unk_717275aa58), ItemId(g_unk_717275aad8), ItemId(g_unk_717275ab58)}};
    return reinterpret_cast<UnkAeionIdList_ovb0017&>(s_ids);
}

// The ids the Aeion gauge reacts to, built by fn_71011df1b0 on first use.
struct UnkAeionIdEntry_ovb0017 {
    StringPoolEntry* id;
    u64 field_0x8;
};

struct UnkClone_fn_71011e7f2c;
struct UnkClone_fn_71011e8720;
extern template void base::DeferredSet<UnkClone_fn_71011e7f2c>::Remove(UnkClone_fn_71011e7f2c*);
extern template void base::DeferredSet<UnkClone_fn_71011e8720>::Add(UnkClone_fn_71011e8720*);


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

// CLEANUP(steering): padding: the unit's unwritten 0x20 bytes of statics between the list's guard and the list
void fn_71011e2cac(UnkHud_l1e2cac* self) {
    auto* player = reinterpret_cast<UnkActor*>(fn_7100dec788(g_unk_7101d47310));
    if (!player)
        return;
    const UnkAeionIdList_ovb0017& ids = fn_71011df1b0();
    bool found = false;
    UnkAeionIdEntry_ovb0017* end = ids.data + ids.count;
    for (UnkAeionIdEntry_ovb0017* e = ids.data; e != end; ++e)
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

// A HUD item: its event slot (vtable 0x1e8) plays the named animation event.
struct UnkHudItem_ovb0017 {
    void** vtable;
    void SendEvent(const char* event, bool flag) {
        reinterpret_cast<void (*)(UnkHudItem_ovb0017*, const char*, bool)>(vtable[0x1e8 / 8])(this, event,
                                                                                              flag);
    }
};

struct UnkHudHandle_ovb0017 {
    u8 unk_0x0[0x10];
    UnkHudItem_ovb0017* target;
};

struct UnkHud_ovb0017 {
    u8 unk_0x0[0x258];
    bool field_0x258;
    u8 unk_0x259[0x6f];
    UnkHudHandle_ovb0017* field_0x2c8;  // the minimap
    u8 unk_0x2d0[0x8];
    UnkHudHandle_ovb0017* aeion;  // 0x2d8
};
static_assert(__builtin_offsetof(UnkHud_ovb0017, aeion) == 0x2d8, "UnkHud_ovb0017 layout");

// A blackboard change as the HUD's bound callbacks get it: the property's id, a value and a flag.
struct UnkHudEvent_ovb0017 {
    CStrId id;
    u32 field_0x8;
    bool field_0xc;
};

// The player's special energy (Aeion) component, as src/game/CSpecialEnergyComponent sees it.
struct UnkSpecialEnergy_ovb0017 {
    u8 unk_0x0[0x40];
    f32 max;
    f32 value;
    u8 unk_0x48;
    bool recovery_enabled;
    u8 unk_0x4a[0x6];
    f32 fast_time;
    f32 slow_time;
};
struct UnkSpecialEnergyHolder_ovb0017 {
    u8 unk_0x0[0x10];
    UnkSpecialEnergy_ovb0017* energy;
};
struct UnkPlayerComponents_ovb0017 {
    u8 unk_0x0[0xe8];
    UnkSpecialEnergyHolder_ovb0017* special_energy;
};
static inline UnkPlayerComponents_ovb0017* PlayerComponents() {
    return static_cast<UnkPlayerComponents_ovb0017*>(
        reinterpret_cast<UnkActor*>(fn_7100dec788(g_unk_7101d47310))->field_0x2e0);
}

static inline UnkSpecialEnergy_ovb0017* PlayerSpecialEnergy() {
    UnkPlayerComponents_ovb0017* components = PlayerComponents();
    if (!components || !components->special_energy)
        return nullptr;
    return components->special_energy->energy;
}

// The item's qualified id, built on first use.
static inline CGameBBPropID& GetQualifiedId(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

// A change to one of the Aeion ids resets the gauge; a change to ITEM_OPTIC_CAMOUFLAGE also stops
// the energy's recovery. Returns whether it was that.
// CLEANUP(steering): padding: the unit's unwritten 0x20 bytes of statics between the list's guard and the list
u32 CHUD_ResetAeionGaugeOnItemChange(UnkHud_ovb0017* self, UnkHudEvent_ovb0017 event) {
    if (!event.field_0xc)
        return false;
    const UnkAeionIdList_ovb0017& ids = fn_71011df1b0();
    u8 found = 0;
    for (UnkAeionIdEntry_ovb0017* e = ids.data; e != ids.data + ids.count; ++e)
        found |= event.id.data == e->id;
    if (!found)
        return false;
    if (!self->aeion || !self->aeion->target)
        return false;
    self->aeion->target->SendEvent("OnAeionDefault", false);
    fn_71011cdce8(reinterpret_cast<UnkGuiDisplayObject*>(self->aeion ? self->aeion->target : nullptr), true);
    const CGameBBPropID& camouflage = GetQualifiedId(g_unk_717275aa58);
    if (event.id.data != camouflage.id.data)
        return false;
    UnkSpecialEnergy_ovb0017* energy = PlayerSpecialEnergy();
    if (!energy)
        return false;
    fn_7100a1fa98(reinterpret_cast<UnkLifeComponent*>(energy), false, true, 0.0f);
    energy->recovery_enabled = false;
    return true;
}

// The bound callback for fn_71011e463c (the event is copied for it).
// CLEANUP(steering): padding: the unit's unwritten 0x20 bytes of statics between the list's guard and the list
u32 CHUD_ForwardChangeToAeionGaugeReset(UnkHud_ovb0017* self, const UnkHudEvent_ovb0017* event) {
    return CHUD_ResetAeionGaugeOnItemChange(self, *event);
}
