// UnkTU794 (unit 794): whether an AI may act now. Checks its owner's state, its attack and grab parts, a
// timer and the shared AI manager, then the target's movement and items and a few tunable switches.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkAtExit.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CAttackComponent.h"
#include "game/CGrabComponent.h"
#include "game/CInventoryComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkItemProperties.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU39.h"
#include "game/UnkTU794.h"
#include "game/UnkTU811.h"
#include "game_s2/UnkChargeComponent.h"
#include "types.h"

struct UnkBossOwner_b49;

// As src/lifted/lifted_09e.cpp defines it.
f32 fn_71009ecf14(char* p0);
// As src/game/CAIManager/CTunableAIManager/CTunableAIManager_IsSet_ldaaae0.cpp defines it.
struct UnkTunableManager_ldaaae0;
bool fn_7100daaae0(UnkTunableManager_ldaaae0* self, u32 index);

struct UnkUnit794_A3_b70;

struct UnkLifeEntry_l500790 {
    u8 pad_0x0[0x50];
    f32 value;  // 0x50
};
UnkLifeEntry_l500790* fn_710086c830(UnkDoorLifePart_b56* part, const base::global::CStrId* key);

struct UnkTunables_l500790 {
    u8 pad_0x0[0x7c];
    bool field_0x7c;
    bool field_0x7d;
    bool field_0x7e;
    bool field_0x7f;
    u8 pad_0x80[0x38];
    f32 field_0xb8;
};

static inline const UnkTunables_l500790& Tunables() {
    return reinterpret_cast<const UnkTunables_l500790&>(g_tunable_emmy_ai_component);
}

struct UnkOwner_l500790;

struct UnkOwnerVtable_l500790 {
    u8 pad_0x0[0x2f8];
    bool (*field_0x2f8)(UnkOwner_l500790* self);
    u8 pad_0x300[0x7e0 - 0x300];
    bool (*field_0x7e0)(UnkOwner_l500790* self);
};

struct UnkOwner_l500790 {
    UnkOwnerVtable_l500790* vtable;
    u8 pad_0x8[0x27720 - 0x8];
    bool field_0x27720;
    u8 pad_0x27721[0x29418 - 0x27721];
    u8 timer[0x29ef0 - 0x29418];  // 0x29418
    s32 field_0x29ef0;
    u8 pad_0x29ef4[0x29f26 - 0x29ef4];
    bool field_0x29f26;

    UnkEmmyAIView* View() { return reinterpret_cast<UnkEmmyAIView*>(this); }
};
static_assert(__builtin_offsetof(UnkOwner_l500790, field_0x29f26) == 0x29f26, "layout");

struct UnkSelf_l500790 {
    UnkOwner_l500790* owner;
    UnkActor* actor;
};

static inline UnkManager_71726af468* Manager() {
    UnkManager_71726af468* manager = g_unk_71726af468;
    if (!manager) {
        manager = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(manager);
        g_unk_71726af468 = manager;
    }
    return manager;
}

// An item's qualified id, built on first use.
static inline const CGameBBPropID& ItemId(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

// The checks on the target and the tunable switches: nonzero when the AI may act.
static inline int MayAct(UnkSelf_l500790* self) {
    UnkActor* target = fn_7100d7c990(self->actor);
    if (target) {
        void* movement = target->field_0x208;
        if (movement && fn_71009e8524(movement) &&
            fn_71009ecf14(static_cast<char*>(movement)) > Tunables().field_0xb8 &&
            !fn_7100d7b184(reinterpret_cast<UnkBossOwner_b49*>(self->actor))) {
            UnkInventory* inventory = target->field_0x270;
            if (!inventory || fn_71011428bc(inventory, ItemId(g_unk_717275a958)))  // ITEM_SPACE_JUMP
                return 1;
        }
    }

    if (!self->owner->field_0x27720) {
        if (!Tunables().field_0x7f || self->owner->field_0x29ef0 != 0)
            return 0;
        UnkDoorLifePart_b56* part = fn_71005012bc(reinterpret_cast<UnkDoorLifeOwner_b56*>(self->actor));
        if (part) {
            UnkLifeEntry_l500790* entry = fn_710086c830(part, &GameManagerIdTable().field_0x18c0);
            if (entry && entry->value > 0.0f)
                return 0;
        }
    }
    int can_act;
    if (Tunables().field_0x7c) {
        can_act = 1;
        // Keeps the fixed answer tested again below, as the original does.
        asm("" : "+r"(can_act));
    } else {
        can_act = !fn_7100543b30(self->owner->View());
    }
    if (can_act && !Tunables().field_0x7d)
        can_act = !fn_71005436e8(reinterpret_cast<UnkEmmyAIComponent_b46a1*>(self->owner));
    return can_act;
}

// CLEANUP(steering): barrier: keeps the switch's fixed answer (+0x7c, in MayAct) tested again after it is set
bool fn_7100500790(UnkUnit794_A3_b70* unit) {
    auto* self = reinterpret_cast<UnkSelf_l500790*>(unit);
    if (!self->owner->vtable->field_0x7e0(self->owner))
        return false;
    if (!Tunables().field_0x7e && self->owner->vtable->field_0x2f8(self->owner))
        return false;
    if (fn_710054ad2c(self->owner->View()))
        return false;
    if (self->actor->field_0x278 && fn_7101136308(self->actor->field_0x278))
        return false;
    if (self->actor->field_0x260 && fn_710113d83c(self->actor->field_0x260))
        return false;
    UnkOwner_l500790* owner = self->owner;
    if (fn_710002fb70(owner->timer))
        return false;
    if (owner->field_0x29f26)
        return false;
    if (fn_7100daaae0(reinterpret_cast<UnkTunableManager_ldaaae0*>(Manager()), 0))
        return false;
    return MayAct(self) != 0;
}
