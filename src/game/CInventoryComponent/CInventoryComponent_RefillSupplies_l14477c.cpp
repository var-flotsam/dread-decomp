// CInventoryComponent unit (tools/tu_map.py unit 2710): when the owner is the player, shows the amount on the
// HUD and the reserve tank; then tops up the current missiles and power bombs from their maxima and refreshes
// the owner's missile guns.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CGunComponent.h"
#include "game/CInventoryComponent.h"
#include "game/CMissileBaseGun.h"
#include "game/CReserveTankInfo.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU2553.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkHud_3060;
void fn_71011e3060(UnkHud_3060* self, f32 duration);
void fn_71011e3204(UnkHud_3060* self, f32 duration);

struct UnkItemKey_l14477c {
    u8 pad_0x0[0x30];
    u32 hash_a;
    u32 hash_b;
};

struct UnkItemNode_l14477c {
    UnkItemKey_l14477c* key;
    f32** value;
    u8 pad_0x10[0x10];
    UnkItemNode_l14477c* next;
};

struct UnkItemTable_l14477c {
    u8 pad_0x0[0x50];
    UnkItemNode_l14477c** buckets;
    u32 count;
    u32 bucket_count;
};

struct UnkGunRef_l14477c {
    ReflectedObject* gun;
};

struct UnkGunSlot_l14477c {
    UnkGunRef_l14477c* ref;
    u8 pad_0x8[0x20];
};

struct UnkGunList_l14477c {
    UnkGunSlot_l14477c* data;
    u32 count;
};

struct UnkGunOwner_l14477c {
    u8 pad_0x0[0x2a8];
    char* guns;
};

struct UnkItems_l14477c : UnkItemTable_l14477c {
    u8 pad_0x60[0x30 - 0x10 + 0x0];
};

struct UnkSuppliesInventory_l14477c {
    u8 pad_0x0[0x30];
    UnkGunOwner_l14477c* owner;
    u8 pad_0x38[0x50 - 0x38];
    UnkItemNode_l14477c** buckets;
    u32 count;
    u32 bucket_count;
};

struct UnkSuppliesOwner_l14477c {
    u8 pad_0x0[0x270];
    UnkSuppliesInventory_l14477c* items;
};

static inline CGameBBPropID& ItemId_l14477c(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

// The amount stored under an item's id, or null when the inventory holds none.
static inline const f32* FindAmount_l14477c(UnkSuppliesInventory_l14477c* items, const CGameBBPropID& id) {
    auto* key = reinterpret_cast<UnkItemKey_l14477c*>(id.id.data);
    if (items->count == 0)
        return nullptr;
    u32 hash = key->hash_a ^ key->hash_b;
    u32 index = hash % items->bucket_count;
    UnkItemNode_l14477c** slot = &items->buckets[index];
    if (slot == nullptr || *slot == nullptr)
        return nullptr;
    for (UnkItemNode_l14477c* node = *slot; node; node = node->next) {
        if (node->key == key)
            return node->value ? reinterpret_cast<const f32*>(node->value) : nullptr;
    }
    return nullptr;
}

static inline void TopUp_l14477c(UnkSuppliesInventory_l14477c* items, const CGameBBPropID& current,
                                 const CGameBBPropID& max) {
    const f32* amount = FindAmount_l14477c(items, max);
    if (amount && *amount > 0.0f)
        fn_7101142a28(reinterpret_cast<UnkInventory*>(items), current, *amount, true, true, true, 0.0f);
}

void fn_710114477c(UnkSuppliesOwner_l14477c* self, f32 amount) {
    UnkSuppliesInventory_l14477c* items = self->items;
    if (!items)
        return;
    UnkGameManager* mgr = g_unk_7101d47310;
    UnkPlayer* player = fn_7100dec788(mgr);
    if (player && player == reinterpret_cast<UnkPlayer*>(self)) {
        if (amount > 0.0f) {
            auto* hud = reinterpret_cast<UnkHud_3060*>(fn_7100deac84(mgr)->field_0x2d0);
            fn_71011e3060(hud, amount);
            fn_71011e3204(hud, amount);
        }
        auto* info = reinterpret_cast<UnkReserveTankInfo_b49a6*>(reinterpret_cast<char*>(mgr) + 0x1f0);
        if (fn_7100f10960(info))
            fn_7100f10bf4(info);
    }

    const CGameBBPropID& missiles = ItemId_l14477c(g_unk_717275a1d8);
    const CGameBBPropID& max_missiles = ItemId_l14477c(g_unk_717275a218);
    TopUp_l14477c(items, missiles, max_missiles);
    const CGameBBPropID& bombs = ItemId_l14477c(g_unk_717275a258);
    const CGameBBPropID& max_bombs = ItemId_l14477c(g_unk_717275a298);
    TopUp_l14477c(items, bombs, max_bombs);

    char* guns = items->owner->guns;
    if (guns == nullptr)
        return;
    auto* slots = reinterpret_cast<UnkGunList_l14477c*>(fn_7100840884(guns));
    UnkGunSlot_l14477c* end = slots->data + slots->count;
    for (UnkGunSlot_l14477c* slot = slots->data; slot != end; ++slot) {
        ReflectedObject* gun = slot->ref->gun;
        if (gun == nullptr)
            continue;
        if (fn_710009d50c(gun->refl_GetDynamicClass(), fn_710084fd8c()))
            fn_710084f8c4(gun);
    }
}
