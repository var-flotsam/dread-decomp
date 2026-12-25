// CPlayerLifeComponent unit: sets the player's life when it differs from the current one, refreshes the low-life
// warning and the tank count, and stores the life in the inventory.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CInventoryComponent.h"
#include "game/CPlayerLifeComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkItemProperties.h"
#include "game/UnkPlayerLife_ovb0049.h"
#include "types.h"

struct UnkLifeState_ovb0000;

void fn_7101160278(UnkLifeState_ovb0000* self, f32 value, bool flag);

static inline const CGameBBPropID& BuiltItemQualifiedId(UnkPropertyEx<>& item) {
    CGameBBPropID& id = ItemQualifiedId(item);
    if (id.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&id, ItemSource(item), base::global::CStrId::Empty());
    return id;
}

static inline bool IsNear(f32 a, f32 b) { return b - 1e-5f <= a && b + 1e-5f >= a; }

void fn_7101165b50(UnkPlayerLife_ovb0049* self, f32 value, bool flag) {
    if (IsNear(self->life, value))
        return;
    fn_7101160278(reinterpret_cast<UnkLifeState_ovb0000*>(self), value, flag);
    fn_7101164cc0(self);
    const s32 tanks = static_cast<s32>(self->life / self->field_0x30c);
    self->field_0x314 = tanks < 0 ? 0 : tanks;
    if (self->actor) {
        if (UnkInventory* inventory = self->actor->inventory)
            fn_7101142a28(inventory, BuiltItemQualifiedId(g_unk_717275a118), true, true, true, self->life, 0.0f);
    }
}
