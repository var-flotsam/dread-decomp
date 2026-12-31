// Picks the hit effect of a melee attack: by attack kind (2, 5 or other) and by the owner's
// suit (from its inventory), or the plain one while it is in some state. Layouts are
// placeholders; the item globals are the item definitions of fn_710107a880.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CInventoryComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkItemProperties.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

// An item's qualified id, built on first use.
static inline const CGameBBPropID& GetQualifiedId(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

struct UnkInventory;

using UnkStateSet = UnkAnimationComponent;

struct UnkOwner_92f204 {
    u8 unk_0x0[0x220];
    UnkStateSet* states;
    u8 unk_0x228[0x48];
    UnkInventory* inventory;
};

struct UnkMelee {
    u8 unk_0x0[0x30];
    UnkOwner_92f204* owner;
};

const CFilePathStrId& fn_710092f204(UnkMelee* self, s32 kind) {
    static const CFilePathStrId s_0("system/fx/hits/melee.bcptl", true);
    static const CFilePathStrId s_1("system/fx/hits/meleesuc.bcptl", true);
    static const CFilePathStrId s_2("system/fx/hits/meleesuc.bcptl", true);
    static const CFilePathStrId s_3("system/fx/hits/melee_gravity.bcptl", true);
    static const CFilePathStrId s_4("system/fx/hits/meleesuc_gravity.bcptl", true);
    static const CFilePathStrId s_5("system/fx/hits/meleesuc_gravity.bcptl", true);
    static const CFilePathStrId s_6("system/fx/hits/melee_gravity.bcptl", true);
    static const CFilePathStrId s_7("system/fx/hits/meleesuc_gravity.bcptl", true);
    static const CFilePathStrId s_8("system/fx/hits/meleesuc_gravity.bcptl", true);
    static const CFilePathStrId s_9("system/fx/hits/melee_varia.bcptl", true);
    static const CFilePathStrId s_10("system/fx/hits/meleesuc_varia.bcptl", true);
    static const CFilePathStrId s_11("system/fx/hits/meleesuc_varia.bcptl", true);
    static const CFilePathStrId s_12("system/fx/hits/melee_power.bcptl", true);
    static const CFilePathStrId s_13("system/fx/hits/meleesuc_power.bcptl", true);
    static const CFilePathStrId s_14("system/fx/hits/meleesuc_power.bcptl", true);
    bool plain = true;
    if (UnkStateSet* states = self->owner->states)
        plain = !fn_710117b348(states, fn_7100c13dd8());
    bool hyper = false, gravity = false, varia = false;
    if (self->owner->inventory) {
        if (fn_71011428bc(self->owner->inventory, GetQualifiedId(g_unk_717275a418)))  // ITEM_HYPER_SUIT
            hyper = gravity = varia = true;
        else if (fn_71011428bc(self->owner->inventory, GetQualifiedId(g_unk_717275a458)))  // ITEM_GRAVITY_SUIT
            gravity = varia = true;
        else
            varia = fn_71011428bc(self->owner->inventory, GetQualifiedId(g_unk_717275a498));  // ITEM_VARIA_SUIT
    }
    switch (kind) {
    case 2:
        if (plain)
            return s_1;
        if (hyper)
            return s_4;
        if (gravity)
            return s_7;
        if (varia)
            return s_10;
        return s_13;
    case 5:
        if (plain)
            return s_2;
        if (hyper)
            return s_5;
        if (gravity)
            return s_8;
        if (varia)
            return s_11;
        return s_14;
    default:
        if (plain)
            return s_0;
        if (hyper)
            return s_3;
        if (gravity)
            return s_6;
        if (varia)
            return s_9;
        return s_12;
    }
}
