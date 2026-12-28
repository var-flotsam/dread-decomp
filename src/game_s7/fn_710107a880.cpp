// lua_bind::GainAllItemsAndPowerUps (name from the binding's registration string): refills two
// values on the player, then gives every item and power-up to the player's inventory.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CInventoryComponent.h"
#include "game/CSpecialEnergyComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU2553.h"
#include "game/UnkPlayer.h"

using base::global::CStrId;

// An item's qualified id, built on first use. Compared as integers, as in fn_7100ae9a10.
static inline const CGameBBPropID& GetQualifiedId(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}


struct UnkInventory;

struct UnkLifeComponent;
void fn_7100a1f998(UnkLifeComponent* life, f32 max);

struct UnkAmmo {
    void** vtable;
    void vf_0x168(f32 value, bool flag) {
        reinterpret_cast<void (*)(UnkAmmo*, f32, bool)>(vtable[0x168 / 8])(this, value, flag);
    }
    void vf_0x170(f32 value) { reinterpret_cast<void (*)(UnkAmmo*, f32)>(vtable[0x170 / 8])(this, value); }
};


namespace lua_bind {
int GainAllItemsAndPowerUps(void* /*lua_State*/) {
    UnkPlayer* player = fn_7100dec788(g_unk_7101d47310);
    if (!player)
        return 0;
    if (UnkLifeComponent* life = reinterpret_cast<UnkLifeComponent*>(fn_7100303054(player))) {
        fn_7100a1f998(life, 2200.0f);
        fn_7100a1fa98(life, false, true, 2200.0f);
    }
    if (UnkAmmo* ammo = player->ammo) {
        ammo->vf_0x170(1099.0f);
        ammo->vf_0x168(1099.0f, true);
    }
    UnkInventory* inventory = player->inventory;
    if (!inventory)
        return 0;
    fn_7101142a28(inventory, GetQualifiedId(g_unk_717275a058), 799.0f, true, true, true, 0.0f);
    fn_7101142a28(inventory, GetQualifiedId(g_unk_717275a118), 799.0f, true, true, true, 0.0f);
    fn_7101142a28(inventory, GetQualifiedId(g_unk_717275a098), 0.0f, true, true, true, 0.0f);
    fn_7101142a28(inventory, GetQualifiedId(g_unk_717275a158), 1000.0f, true, true, true, 0.0f);
    fn_7101142a28(inventory, GetQualifiedId(g_unk_717275a198), 1000.0f, true, true, true, 0.0f);
    fn_7101142a28(inventory, GetQualifiedId(g_unk_717275a1d8), 150.0f, true, true, true, 0.0f);
    fn_7101142a28(inventory, GetQualifiedId(g_unk_717275a218), 150.0f, true, true, true, 0.0f);
    fn_7101142a28(inventory, GetQualifiedId(g_unk_717275a258), 10.0f, true, true, true, 0.0f);
    fn_7101142a28(inventory, GetQualifiedId(g_unk_717275a298), 10.0f, true, true, true, 0.0f);
    fn_7101142a28(inventory, GetQualifiedId(g_unk_717275a418), 1.0f, true, true, true, 0.0f);
    fn_7101142a28(inventory, GetQualifiedId(g_unk_717275a458), 1.0f, true, true, true, 0.0f);
    fn_7101142a28(inventory, GetQualifiedId(g_unk_717275a498), 1.0f, true, true, true, 0.0f);
    fn_7101142a28(inventory, GetQualifiedId(g_unk_717275a4d8), 1.0f, true, true, true, 0.0f);
    fn_7101142a28(inventory, GetQualifiedId(g_unk_717275a518), 1.0f, true, true, true, 0.0f);
    fn_7101142a28(inventory, GetQualifiedId(g_unk_717275a558), 1.0f, true, true, true, 0.0f);
    fn_7101142a28(inventory, GetQualifiedId(g_unk_717275a598), 1.0f, true, true, true, 0.0f);
    fn_7101142a28(inventory, GetQualifiedId(g_unk_717275a5d8), 1.0f, true, true, true, 0.0f);
    fn_7101142a28(inventory, GetQualifiedId(g_unk_717275a618), 1.0f, true, true, true, 0.0f);
    fn_7101142a28(inventory, GetQualifiedId(g_unk_717275a658), 1.0f, true, true, true, 0.0f);
    fn_7101142a28(inventory, GetQualifiedId(g_unk_717275a698), 1.0f, true, true, true, 0.0f);
    fn_7101142a28(inventory, GetQualifiedId(g_unk_717275a6d8), 1.0f, true, true, true, 0.0f);
    fn_7101142a28(inventory, GetQualifiedId(g_unk_717275a758), 1.0f, true, true, true, 0.0f);
    fn_7101142a28(inventory, GetQualifiedId(g_unk_717275a798), 1.0f, true, true, true, 0.0f);
    fn_7101142a28(inventory, GetQualifiedId(g_unk_717275a7d8), 1.0f, true, true, true, 0.0f);
    fn_7101142a28(inventory, GetQualifiedId(g_unk_717275ab98), 1.0f, true, true, true, 0.0f);
    fn_7101142a28(inventory, GetQualifiedId(g_unk_717275a858), 1.0f, true, true, true, 0.0f);
    fn_7101142a28(inventory, GetQualifiedId(g_unk_717275a898), 1.0f, true, true, true, 0.0f);
    fn_7101142a28(inventory, GetQualifiedId(g_unk_717275a8d8), 1.0f, true, true, true, 0.0f);
    fn_7101142a28(inventory, GetQualifiedId(g_unk_717275a918), 1.0f, true, true, true, 0.0f);
    fn_7101142a28(inventory, GetQualifiedId(g_unk_717275a958), 1.0f, true, true, true, 0.0f);
    fn_7101142a28(inventory, GetQualifiedId(g_unk_717275a998), 1.0f, true, true, true, 0.0f);
    fn_7101142a28(inventory, GetQualifiedId(g_unk_717275a9d8), 1.0f, true, true, true, 0.0f);
    fn_7101142a28(inventory, GetQualifiedId(g_unk_717275aa18), 1.0f, true, true, true, 0.0f);
    fn_7101142a28(inventory, GetQualifiedId(g_unk_717275aa58), 1.0f, true, true, true, 0.0f);
    fn_7101142a28(inventory, GetQualifiedId(g_unk_717275aa98), 1.0f, true, true, true, 0.0f);
    fn_7101142a28(inventory, GetQualifiedId(g_unk_717275aad8), 1.0f, true, true, true, 0.0f);
    fn_7101142a28(inventory, GetQualifiedId(g_unk_717275ab58), 1.0f, true, true, true, 0.0f);
    fn_7100dffd48(g_unk_7101d47310);
    return 0;
}
}  // namespace lua_bind
