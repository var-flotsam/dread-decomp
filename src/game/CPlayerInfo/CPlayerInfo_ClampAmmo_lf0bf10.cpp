// CPlayerInfo unit (tools/tu_map.py unit 2592): records whether the player owns the gravity suit and clamps
// the current missile and power bomb counts to their maximums.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CInventoryComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU2553.h"
#include "types.h"

struct UnkPlayerInfo_lf0bf10 {
    u8 pad_0x0[0x8e];
    bool has_gravity_suit;  // 0x8e
};

// The item's qualified id, built on first use.
static inline const CGameBBPropID& ItemId_lf0bf10(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

static inline void SetItemAmount_lf0bf10(UnkInventory* inventory, UnkPropertyEx<>& item, f32 amount) {
    fn_7101142a28(inventory, ItemId_lf0bf10(item), true, true, true, amount, 0.0f);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100f0bf10(UnkPlayerInfo_lf0bf10* self) {
    UnkActor* player = reinterpret_cast<UnkActor*>(fn_7100dec788(g_unk_7101d47310));
    if (!player)
        return;
    UnkInventory* inventory = player->field_0x270;
    if (!inventory)
        return;
    self->has_gravity_suit = fn_71011428bc(inventory, ItemId_lf0bf10(g_unk_717275a458));  // ITEM_GRAVITY_SUIT

    f32 max_missiles = fn_7101142928(inventory, ItemId_lf0bf10(g_unk_717275a218));  // ITEM_WEAPON_MISSILE_MAX
    f32 missiles = fn_7101142928(inventory, ItemId_lf0bf10(g_unk_717275a1d8));      // ITEM_WEAPON_MISSILE_CURRENT
    if (missiles > max_missiles)
        SetItemAmount_lf0bf10(inventory, g_unk_717275a1d8, max_missiles);

    f32 max_bombs = fn_7101142928(inventory, ItemId_lf0bf10(g_unk_717275a298));  // ITEM_WEAPON_POWER_BOMB_MAX
    f32 bombs = fn_7101142928(inventory, ItemId_lf0bf10(g_unk_717275a258));      // ITEM_WEAPON_POWER_BOMB_CURRENT
    if (bombs > max_bombs)
        SetItemAmount_lf0bf10(inventory, g_unk_717275a258, max_bombs);
}
