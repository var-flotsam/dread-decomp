// CMissileBaseGun's unit (tools/tu_map.py): the amount, as an integer, of the gun's ammo item
// (+0x1880) in the player's inventory (fn_7100df55e4 of the game manager); 0 without an inventory
// or with the empty id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CInventoryComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "types.h"

struct UnkInventory;

struct UnkMissileBaseGun_b45a2 {
    u8 pad_0x0[0x1880];
    CGameBBPropID ammo;
};

s32 fn_710084f828(UnkMissileBaseGun_b45a2* self) {
    auto* inventory = static_cast<UnkInventory*>(fn_7100df55e4(g_unk_7101d47310));
    if (!inventory)
        return 0;
    if (self->ammo.id.data == &g_string_pool->empty)
        return 0;
    return static_cast<s32>(fn_7101142928(inventory, self->ammo));
}
