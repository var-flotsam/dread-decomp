// CIngameMenu (unit 1681): whether an item is still the best of its line, that is, the inventory holds
// none of the items that supersede it (beams, missiles, suits, jumps); true without an inventory.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNoArg.h"
#include "base/global/CStrId.h"
#include "game/CInventoryComponent.h"
#include "game/GUI/CIngameMenu.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU2553.h"
#include "types.h"

using base::global::CStrId;

// The item's qualified id, built on first use.
static inline CGameBBPropID& ItemId(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), g_empty_str_id);
    return qid;
}

static inline bool Has(UnkInventory* inventory, UnkPropertyEx<>& item) {
    return fn_71011428bc(inventory, ItemId(item));
}

// Whether the inventory holds an item that supersedes this one.
static inline bool IsSuperseded(UnkInventory* inventory, const CStrId& item) {
    if (item == ItemId(g_unk_717275a5d8).id) {  // wide beam
        return Has(inventory, g_unk_717275a6d8) || Has(inventory, g_unk_717275a658) || Has(inventory, g_unk_717275a718);
    } else if (item == ItemId(g_unk_717275a6d8).id) {  // plasma beam
        return Has(inventory, g_unk_717275a658) || Has(inventory, g_unk_717275a718);
    } else if (item == ItemId(g_unk_717275a658).id) {  // wave beam
        return Has(inventory, g_unk_717275a718);
    } else if (item == ItemId(g_unk_717275a758).id) {  // super missile
        return Has(inventory, g_unk_717275a798);
    } else if (item == ItemId(g_unk_717275a498).id) {  // varia suit
        return Has(inventory, g_unk_717275a458) || Has(inventory, g_unk_717275a418);
    } else if (item == ItemId(g_unk_717275a458).id) {  // gravity suit
        return Has(inventory, g_unk_717275a418);
    } else if (item == ItemId(g_unk_717275a898).id) {  // double jump
        return Has(inventory, g_unk_717275a958);
    }
    return false;
}

bool fn_7100b30928(UnkNoArg, const CStrId& item) {
    UnkInventory* inventory = static_cast<UnkInventory*>(fn_7100df55e4(g_unk_7101d47310));
    if (!inventory)
        return true;

    if (IsSuperseded(inventory, item))
        return false;
    return true;
}
