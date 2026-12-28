// Unit 811: reads an item id from the component's settings object, and when it names the ice missile or the
// power bomb, grants the item's tank, then hands the id to the inventory, ability and menu services.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CBossAIComponent.h"
#include "game/CInventoryComponent.h"
#include "game/GUI/CIngameMenu.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkRecord_7101147868.h"
#include "game/UnkStrIdHandle.h"
#include "game/UnkTU2553.h"
#include "types.h"

struct UnkSubject_l558394 {
    u8 pad_0x0[0x618];
    base::global::CStrId item;  // 0x618
};

struct UnkSelf_l558394 {
    u8 pad_0x0[0x29ee0];
    UnkSubject_l558394* field_0x29ee0;
};

// The report board (0x30 bytes): the records and a flag.
struct UnkReportBoard_l558394 {
    base::global::CRntVector<UnkRecord_7101147868> records{0xf};
    bool flag_0x28 = true;
};

static inline UnkReportBoard_l558394* Board() {
    UnkReportBoard_l558394* board = reinterpret_cast<UnkReportBoard_l558394*>(g_unk_71726bc568);
    if (!board) {
        board = new (AllocateObject(0x30, 0x3f)) UnkReportBoard_l558394();
        g_unk_71726bc568 = reinterpret_cast<UnkSettings_b0158*>(board);
    }
    return board;
}

// An item's qualified id, built on first use.
static inline const CGameBBPropID& ItemId_l558394(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

static inline f32 ItemAmount_l558394(UnkInventory* inventory, UnkPropertyEx<>& item) {
    return fn_7101142928(inventory, ItemId_l558394(item));
}

static inline bool SameId_l558394(const base::global::CStrId& a, const base::global::CStrId& b) { return a.data == b.data; }

// Fills the tank to the amount its maximum holds.
static inline void Refill_l558394(UnkInventory* inventory, UnkPropertyEx<>& current, UnkPropertyEx<>& max) {
    fn_7101142a28(inventory, ItemId_l558394(current), ItemAmount_l558394(inventory, max), true, true, true, 0.0f);
}

void fn_7100558394(UnkSelf_l558394* self) {
    UnkStrIdHandle handle(self->field_0x29ee0->item);
    if (handle.id.data != &g_string_pool->empty) {
        UnkInventory* inventory = reinterpret_cast<UnkInventory*>(fn_7100df55e4(g_unk_7101d47310));
        fn_71011437bc(inventory, handle);
        if (SameId_l558394(handle.id, ItemId_l558394(g_unk_717275a798).id))  // ITEM_WEAPON_ICE_MISSILE
            Refill_l558394(inventory, g_unk_717275a1d8, g_unk_717275a218);
        if (SameId_l558394(handle.id, ItemId_l558394(g_unk_717275a818).id)) {  // ITEM_WEAPON_POWER_BOMB
            Board()->flag_0x28 = false;
            fn_7101142a28(inventory, ItemId_l558394(g_unk_717275a298), ItemAmount_l558394(inventory, g_unk_717275a298) + 2.0f, true, true,
                          true, 0.0f);
            Refill_l558394(inventory, g_unk_717275a258, g_unk_717275a298);
            Board()->flag_0x28 = true;
        }
        ItemId_l558394(g_unk_717275aa58);  // ITEM_OPTIC_CAMOUFLAGE
        fn_7100b30454(fn_7100deac84(g_unk_7101d47310), handle);
        fn_7100301860(static_cast<CAbilityComponent*>(fn_7100df5440(g_unk_7101d47310)), handle);
    }
}
