// CInventoryComponent unit: gives the inventory one more of a kind of tank (or tank shard), adding it to the
// amount its dictionary holds.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntDictionary.h"
#include "base/global/CStrId.h"
#include "game/CInventoryComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkItemProperties.h"
#include "types.h"

using base::global::CRntDictionary;
using base::global::CStrId;

struct UnkInventory_l143a94 {
    u8 pad_0x0[0x40];
    CRntDictionary<CStrId, f32*> amounts;  // 0x40
};
static_assert(__builtin_offsetof(UnkInventory_l143a94, amounts.buckets) == 0x50, "");

// The item's qualified id, built on first use.
static inline const CGameBBPropID& ItemId_l143a94(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), CStrId::Empty());
    return qid;
}

// The amount held of an item, 0 when the dictionary has none.
static inline f32 Amount_l143a94(UnkInventory_l143a94* self, const CGameBBPropID& item) {
    f32* const* amount = self->amounts.Find(item.id);
    if (!amount || !*amount)
        return 0.0f;
    return **amount;
}

static inline void AddOne_l143a94(UnkInventory_l143a94* self, UnkPropertyEx<>& item) {
    const CGameBBPropID& id = ItemId_l143a94(item);
    fn_7101142a28(reinterpret_cast<UnkInventory*>(self), id, Amount_l143a94(self, id) + 1.0f, true, true, false, 1.0f);
}

void fn_7101143a94(UnkInventory_l143a94* self, u64 kind) {
    switch (kind) {
    case 0:
        AddOne_l143a94(self, g_unk_717275a2d8);  // ITEM_ENERGY_TANK_SHARDS
        break;
    case 1:
        AddOne_l143a94(self, g_unk_717275a318);  // ITEM_ENERGY_TANKS
        break;
    case 2:
        AddOne_l143a94(self, g_unk_717275a398);  // ITEM_MISSILE_PLUS_TANKS
        break;
    case 3:
        AddOne_l143a94(self, g_unk_717275a358);  // ITEM_MISSILE_TANKS
        break;
    case 4:
        AddOne_l143a94(self, g_unk_717275a3d8);  // ITEM_POWER_BOMB_TANKS
        break;
    }
}
