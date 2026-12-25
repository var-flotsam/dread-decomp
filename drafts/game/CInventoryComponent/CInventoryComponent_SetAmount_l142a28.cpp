// CInventoryComponent unit (tools/tu_map.py unit 2710): sets the amount of one item. It stores the amount, writes it to
// the game blackboard, tells the player's gun listeners, and, for an amount above zero, reports an item that
// item_is_ability (+0x90) holds (ITEM_METROIDNIZATION aside) to the report board.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkNoArg.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/CBossAIComponent.h"
#include "game/CInventoryComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkRecord_7101147868.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2569.h"
#include "game/UnkTypedValue.h"
#include "types.h"

using base::global::CRntDictionary;
using base::global::CRntSmallDictionary;
using base::global::CRntVector;
using base::global::CStrId;
using base::global::StringPoolEntry;

extern CStrId g_unk_7172a09388 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172a09390 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172a09398 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172a093a0 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172a093a8 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172a093b0 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172a093b8 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172a093c0 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172a093c8 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172a093d0 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172a093d8 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172a093e0 __attribute__((visibility("hidden")));

// The item's index, -1 for an id it does not know. It only compares ids, and does not use the component.
s64 CInventoryComponent_GetItemIndex(UnkNoArg self, const CStrId& id) __attribute__((pure));

struct UnkInventory_7101143db0;
s64 CInventoryComponent_GetTankCount(UnkInventory_7101143db0* self, u64 kind);
s64 fn_7101143a94(UnkInventory_7101143db0* self, u64 kind);

// As CGunComponent_DispatchEvent_l841f60.cpp declares them.
struct UnkGunEvent_l841f60 {
    CStrId id;
    u32 field_0x8;
    u8 field_0xc;
};
struct UnkGunDispatcher_l841f60;
void fn_7100841f60(UnkGunDispatcher_l841f60* self, UnkGunEvent_l841f60 event);

struct UnkItemGameManager_l142a28 {
    u8 pad_0x0[0x1ba8];
    u8 dispatcher[1];  // 0x1ba8
};

// The items reported: true for one reported as an ability, false for one reported as an item.
struct UnkKnownItems_l142a28 : CRntSmallDictionary<CStrId, bool> {
    bool Contains(const CStrId& id) const { return Find(id) != End(); }

    // The flag of an item the dictionary contains.
    bool IsAbility(const CStrId& id) const {
        u64 index = 0;
        for (; index < count; ++index)
            if (keys[index] == id)
                break;
        return values[index];
    }
};

struct UnkInventoryOwner_l142a28 {
    u8 pad_0x0[0x3d2];
    bool reports_items;  // 0x3d2
};

struct UnkInventory_l142a28 {
    u8 pad_0x0[0x30];
    UnkInventoryOwner_l142a28* owner;  // 0x30
    u8 pad_0x38[0x8];
    CRntDictionary<CStrId, f32*> amounts;     // 0x40
    CStrId section;                           // 0x88: the blackboard section the amounts are kept in
    UnkKnownItems_l142a28 item_is_ability;    // 0x90
};
static_assert(__builtin_offsetof(UnkInventory_l142a28, section) == 0x88, "layout");
static_assert(__builtin_offsetof(UnkInventory_l142a28, item_is_ability) == 0x90, "layout");

// The report board (0x30 bytes): the records and a flag.
struct UnkReportBoard_l142a28 {
    CRntVector<UnkRecord_7101147868> records{0xf};
    bool enabled = true;  // 0x28
};

// The board, created on first use.
static inline UnkReportBoard_l142a28* Board() {
    UnkSettings_b0158* board = g_unk_71726bc568;
    if (!board) {
        board = reinterpret_cast<UnkSettings_b0158*>(new (AllocateObject(0x30, 0x3f)) UnkReportBoard_l142a28());
        g_unk_71726bc568 = board;
    }
    return reinterpret_cast<UnkReportBoard_l142a28*>(board);
}


// The amount kept for an item, added at zero when there is none.
static inline f32* AmountFor(UnkInventory_l142a28* self, const CStrId& id) {
    f32** found = self->amounts.Find(id);
    if (found && *found)
        return *found;
    f32* amount = new (AllocateObject(sizeof(f32), 5)) f32(0.0f);
    self->amounts.Insert(id, amount);
    return amount;
}

// Writes an amount to a section of the blackboard, unless the section has no name.
static inline void StoreAmount(CBlackboard* blackboard, const CStrId& section, const CGameBBPropID& name, f32 value) {
    if (section == CStrId::Empty())
        return;
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<f32>();
            v.value = &value;
            fn_7100332c80(s, reinterpret_cast<UnkPropertyName*>(const_cast<CGameBBPropID*>(&name)), &v);
        }
    }
}

static inline u32 FloatBits(f32 value) {
    u32 bits;
    __builtin_memcpy(&bits, &value, sizeof(bits));
    return bits;
}

// Tells the gun's listeners an item's new amount.
static inline void NotifyAmount(UnkItemGameManager_l142a28* manager, const CGameBBPropID& item, f32 old,
                                f32 amount) {
    UnkGunEvent_l841f60 event{item.id, FloatBits(amount), old < amount};
    fn_7100841f60(reinterpret_cast<UnkGunDispatcher_l841f60*>(&manager->dispatcher), event);
}

// A counted copy of an item's id, passed by value to the lookups below.
struct UnkItemIdArg_l142a28 {
    StringPoolEntry* data;

    UnkItemIdArg_l142a28(const CStrId& id) {
        data = id.data;
        if (&g_string_pool->empty != data)
            ++data->ref_count;
    }
    ~UnkItemIdArg_l142a28() { reinterpret_cast<CStrId*>(this)->Reset(); }

    const CStrId& Id() const { return *reinterpret_cast<const CStrId*>(this); }
    bool operator==(const CStrId& other) const { return data == other.data; }
};

static inline s64 ItemIndex(UnkItemIdArg_l142a28 id) { return CInventoryComponent_GetItemIndex(UnkNoArg(), id.Id()); }

// The kind of tank CInventoryComponent_GetTankCount counts, -1 for an item that is none.
static inline s64 TankKind(UnkItemIdArg_l142a28 id, f32 extra) {
    if (id == g_unk_7172a093a8)
        return extra > 2.0f ? 2 : 3;
    if (id == g_unk_7172a093b0)
        return 4;
    if (id == g_unk_7172a093b8)
        return 1;
    if (id == g_unk_7172a093c0)
        return 0;
    return -1;
}

// The most tanks of the item's kind the game holds, -1 for an item that is none.
static inline s64 TankTotal(UnkItemIdArg_l142a28 id, f32 extra) {
    if (id.Id() == g_unk_7172a093a8)
        return extra > 2.0f ? 11 : 75;
    if (id.Id() == g_unk_7172a093b0)
        return 13;
    if (id.Id() == g_unk_7172a093b8)
        return 8;
    if (id.Id() == g_unk_7172a093c0)
        return 16;
    return -1;
}

void fn_7101142a28(UnkInventory* inventory, const CGameBBPropID& item, bool a, bool b, bool c, f32 amount, f32 extra) {
    auto* self = reinterpret_cast<UnkInventory_l142a28*>(inventory);
    f32* value = AmountFor(self, item.id);
    f32 old = *value;
    *value = amount;

    if (b) {
        UnkGameManager* manager = g_unk_7101d47310;
        if (!manager->field_0x968.field_0xe8)
            StoreAmount(&manager->field_0x968, self->section, item, amount);
    }
    if (a && reinterpret_cast<UnkPlayer*>(self->owner) == fn_7100dec788(g_unk_7101d47310))
        NotifyAmount(reinterpret_cast<UnkItemGameManager_l142a28*>(g_unk_7101d47310), item, old, amount);

    if (!c || !Board()->enabled || !self->owner->reports_items)
        return;
    bool known = self->item_is_ability.Contains(item.id);
    if (!(amount > 0.0f) || !known)
        return;

    bool is_ability = self->item_is_ability.IsAbility(item.id);
    CRntVector<UnkRecord_7101147868> records(0xf);
    if (is_ability) {
        s64 index = ItemIndex(item.id);
        if (index >= 0) {
            fn_71003af880(&records, UnkRecord_7101147868(g_unk_7172a093a0, index));
            fn_7100ec4454(reinterpret_cast<UnkReporter_lec4454*>(Board()), 2, g_unk_7172a093d8, g_unk_7172a093e0,
                          reinterpret_cast<CRntVector<UnkReportEntry_lec4454>*>(&records));
        }
    } else {
        s64 kind = TankKind(item.id, extra);
        fn_71003af880(&records, UnkRecord_7101147868(g_unk_7172a09388, kind));
        s64 total = TankTotal(item.id, extra);
        fn_71003af880(&records, UnkRecord_7101147868(g_unk_7172a09390, total));
        fn_7101143a94(reinterpret_cast<UnkInventory_7101143db0*>(self), kind);
        fn_71003af880(&records,
                      UnkRecord_7101147868(g_unk_7172a09398,
                                           CInventoryComponent_GetTankCount(
                                               reinterpret_cast<UnkInventory_7101143db0*>(self), kind)));
        fn_7100ec4454(reinterpret_cast<UnkReporter_lec4454*>(Board()), 3, g_unk_7172a093c8, g_unk_7172a093d0,
                      reinterpret_cast<CRntVector<UnkReportEntry_lec4454>*>(&records));
    }
    records.Free();
}
