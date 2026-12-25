// CSamusAlternativeActionPlayerComponent unit (tools/tu_map.py). fn_7100712fe4 tells whether an
// action (its id at +0x30 of the request's +0x0) is allowed: one id needs the power bomb item
// (ITEM_WEAPON_POWER_BOMB) in the owner's inventory (+0x270 of +0x30), another needs it absent;
// anything else, or no inventory, is allowed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CInventoryComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkItemProperties.h"
#include "types.h"

struct UnkInventory;

// An item's qualified id, built on first use (as in src/game/CMeleeComponent/fn_710092f204.cpp).
static inline const CGameBBPropID& GetQualifiedId_b50(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

struct UnkActionDef_b50 {
    u8 pad_0x0[0x30];
    u64 id;
};

struct UnkActionRequest_b50 {
    UnkActionDef_b50* def;
};

struct UnkActionOwner_b50 {
    u8 pad_0x0[0x270];
    UnkInventory* inventory;
};

struct UnkAlternativeAction_b50 {
    u8 pad_0x0[0x30];
    UnkActionOwner_b50* owner;
};

bool fn_7100712fe4(UnkAlternativeAction_b50* self, UnkActionRequest_b50* request) {
    u64 id = request->def->id;
    if (id == 0x53e86f47303934d1ull) {
        if (UnkInventory* inventory = self->owner->inventory)
            return !fn_71011428bc(inventory, GetQualifiedId_b50(g_unk_717275a818));
    } else if (id == 0x144215ae9bdecbe5ull) {
        if (UnkInventory* inventory = self->owner->inventory)
            return fn_71011428bc(inventory, GetQualifiedId_b50(g_unk_717275a818));
    }
    return true;
}
