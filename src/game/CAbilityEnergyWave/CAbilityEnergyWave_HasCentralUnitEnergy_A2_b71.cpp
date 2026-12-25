// CAbilityEnergyWave's unit (tools/tu_map.py unit 429): whether the ability is in state 4 (the state at
// +0xb4, or while it is 7 the current state object's id at +0x20/+0x10) and the owner's inventory (+0xc0,
// +0x30, +0x270) holds the item ITEM_CENTRAL_UNIT_ENERGY (fn_71011428bc), as
// src/game/CSamusGunComponent/CSamusGunComponent_EnergyKey_b52.cpp tests it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CInventoryComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkItemProperties.h"
#include "game/CAbilityLayout.h"
#include "types.h"

struct UnkInventory;

static inline const CGameBBPropID& GetQualifiedId_A2_b71(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

struct UnkEnergyWaveOwner_A2_b71 {
    u8 pad_0x0[0x270];
    UnkInventory* inventory;  // 0x270
};

bool fn_7100304bd4(CAbilityEnergyWave* self) {
    s32 id = self->state;
    if (id == 7) {
        if (!self->state_holder)
            return false;
        id = self->state_holder->state;
    }
    if (id == 4) {
        UnkInventory* inventory = self->component->Owner<UnkEnergyWaveOwner_A2_b71>()->inventory;
        if (fn_71011428bc(inventory, GetQualifiedId_A2_b71(g_unk_717275ac18)))
            return true;
    }
    return false;
}
