// CAbilityGhostAura unit (tools/tu_map.py, unit 430): while the gravity suit is owned or the game forces it and the
// sub-area manager allows it, starts the ability (fn_71002fa070) when it is idle and charged.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/global/CRntVector.h"
#include "game/CAbility.h"
#include "game/CAbilityGhostAura.h"
#include "game/CInventoryComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2577.h"
#include "types.h"

struct UnkTunable;
struct UnkGhostAura_b66a2;

// CAbilityGhostAura::CTunableAbilityGhostAura (src/reflection/CAbilityGhostAura.cpp).

struct UnkManager {
    u8 unk_0x0[0x110];
    u32 ready;
};

struct UnkGhostAuraTunables_l30bcdc {
    u8 pad_0x0[0xa5];
    bool field_0xa5;
    u8 pad_0xa6[0x2];
    bool field_0xa8;
};

static inline const UnkGhostAuraTunables_l30bcdc& Tunables() {
    return reinterpret_cast<const UnkGhostAuraTunables_l30bcdc&>(g_tunable_ability_ghost_aura);
}

struct UnkGhostAuraMeter_l30bcdc {
    u8 pad_0x0[0x40];
    f32 max;    // 0x40
    f32 value;  // 0x44
};

struct UnkGhostAuraMeterHolder_l30bcdc {
    u8 pad_0x0[0x10];
    UnkGhostAuraMeter_l30bcdc* meter;  // 0x10
};

struct UnkGhostAuraActor_l30bcdc {
    u8 pad_0x0[0x270];
    UnkInventory* inventory;  // 0x270
};

struct UnkGhostAuraLink_l30bcdc {
    u8 pad_0x0[0x30];
    UnkGhostAuraActor_l30bcdc* actor;  // 0x30
    u8 pad_0x38[0xb0];
    UnkGhostAuraMeterHolder_l30bcdc* meters;  // 0xe8
};

struct UnkGhostAuraSubState_l30bcdc {
    u8 pad_0x0[0x10];
    s32 state;
};

struct UnkGhostAura_l30bcdc {
    u8 pad_0x0[0x20];
    UnkGhostAuraSubState_l30bcdc* sub;  // 0x20
    u8 pad_0x28[0x8c];
    s32 abilityState;  // 0xb4
    u8 pad_0xb8[0x8];
    UnkGhostAuraLink_l30bcdc* link;  // 0xc0
    u8 pad_0xc8[0x380];
    s32 state;  // 0x448
    u8 pad_0x44c[0x8];
    s32 count;  // 0x454
    u8 pad_0x458[0x24];
    f32 charge;  // 0x47c
    u8 pad_0x480[0x1a];
    bool field_0x49a;
    bool field_0x49b;
    u8 pad_0x49c[0x5];
    bool field_0x4a1;

    bool IsInState4() const {
        s32 current = abilityState;
        if (current == 7) {
            if (!sub)
                return false;
            current = sub->state;
        }
        return current == 4;
    }

    bool HasCharge() const { return charge > 0.0f && count > 0; }

    bool IsMeterFull() const {
        UnkGhostAuraMeterHolder_l30bcdc* meters = link->meters;
        if (!meters)
            return false;
        UnkGhostAuraMeter_l30bcdc* meter = meters->meter;
        if (!meter)
            return false;
        return meter->value >= meter->max;
    }
};
static_assert(__builtin_offsetof(UnkGhostAura_l30bcdc, field_0x4a1) == 0x4a1, "layout");

static inline bool CanStart(UnkGhostAura_l30bcdc* self) {
    return fn_710030bf8c(reinterpret_cast<UnkGhostAura_b66a2*>(self));
}

static inline void Start(UnkGhostAura_l30bcdc* self) {
    fn_71002fa070(reinterpret_cast<UnkSmAbility3_A2_b63*>(self));
}

// An item's qualified id, built on first use.
static inline const CGameBBPropID& ItemId(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

static inline UnkManager* SubAreaManager() {
    UnkManager* manager = g_unk_7101d47360;
    if (!manager) {
        manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }
    return manager;
}

void fn_710030bcdc(UnkGhostAura_l30bcdc* self) {
    UnkInventory* inventory = self->link->actor->inventory;
    if (inventory && !fn_71011428bc(inventory, ItemId(g_unk_717275a458))) {  // ITEM_GRAVITY_SUIT
        UnkGameManager* game = g_unk_7101d47310;
        if (game->field_0xc8 != 0 || game->field_0x10c)
            return;
    }
    if (self->field_0x4a1)
        return;
    if (SubAreaManager()->ready != 1 && SubAreaManager()->ready != 0)
        return;

    if (self->state == 0) {
        if (Tunables().field_0xa5 && self->IsInState4() && (self->HasCharge() || self->IsMeterFull()) &&
            CanStart(self)) {
            Start(self);
        } else if (self->IsInState4() && CanStart(self) && self->IsMeterFull() &&
                   (self->field_0x49b || self->HasCharge())) {
            Start(self);
        }
    }
    if (Tunables().field_0xa8 && self->field_0x49a && (self->field_0x49b || self->HasCharge())) {
        if (self->state == 0 && (self->HasCharge() || self->IsMeterFull()) && CanStart(self))
            Start(self);
    }
}
