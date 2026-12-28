// behaviortree::CHyperDashAttackAction's unit (tools/tu_map.py unit 662): the destructor (listener, string id,
// string, then the base's fn_7100393ea0) and the lookup of the CChozoCommanderGroundAttack the action works
// with.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/global/CRntString.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityGhostAura.h"
#include "game/UnkTU2702.h"
#include "game/behaviortree/CBaseAction.h"
#include "game/behaviortree/CHyperDashAttackAction.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

// A listener holding a weak handle to what it listens to; it unregisters on destruction.
struct UnkHyperDashListener_ovb0095 {
    void** vtable;
    u8 pad_0x8[0x10];
    WeakHandle* link;  // 0x18

    ~UnkHyperDashListener_ovb0095() {
        vtable = &g_unk_7101a22d48[2];
        if (WeakHandle* l = link) {
            if (UnkWeakTarget* target = l->target) {
                fn_710117b3f0(target, this);
                l = link;
            }
            if (l && --l->ref_count == 0)
                l->vf_0x10();
        }
    }
};

struct UnkHyperDashAction_ovb0095 {
    void** vtable;
    u8 pad_0x8[0x28];
    base::global::CRntString sAttack;
    base::UnkStrIdMember field_0x60;
    u8 pad_0x68[0x20];
    UnkHyperDashListener_ovb0095 listener;  // 0x88
};
static_assert(__builtin_offsetof(UnkHyperDashAction_ovb0095, listener) == 0x88, "layout");

// behaviortree::CHyperDashAttackAction's destructor: its listener (+0x88), the string id at +0x60 and
// the string at +0x30, then the base's destructor fn_7100393ea0.
void fn_710044b4cc(UnkHyperDashAction_ovb0095* self) {
    self->vtable = &g_unk_7101a36838[2];
    self->listener.~UnkHyperDashListener_ovb0095();
    self->field_0x60.~UnkStrIdMemberOf();
    CRntString_Destroy(&self->sAttack);
    fn_7100393ea0(self);
}

using base::reflection::ReflectedObject;

struct UnkScorpiusAI_b69a4;

struct UnkHyperDashActor_ovb0095 {
    u8 pad_0x0[0x240];
    ReflectedObject* ai;  // 0x240
};

struct UnkHyperDashAI_ovb0095 {
    u8 pad_0x0[0x1148];
    ReflectedObject* attack;  // 0x1148
};

struct UnkHyperDashNode_ovb0095 {
    u8 pad_0x0[0x18];
    UnkHyperDashActor_ovb0095* actor;  // 0x18
    u8 pad_0x20[0x10];
    const char* attack_name;  // 0x30
};

static inline ReflectedObject* AsGroundAttack(ReflectedObject* attack) {
    if (!attack)
        return nullptr;
    return fn_710009d50c(attack->refl_GetDynamicClass(), fn_710042b82c()) ? attack : nullptr;
}

// The CChozoCommanderGroundAttack the action works with: the owner's CChozoCommanderAIComponent attack
// named at +0x30 (fn_7101109df4), or its current one (+0x1148) when no name is set.
ReflectedObject* CHyperDashAttackAction_GetNamedOrCurrentAttack(UnkHyperDashNode_ovb0095* self) {
    ReflectedObject* ai = nullptr;
    if (self->actor) {
        if (ReflectedObject* component = self->actor->ai)
            ai = fn_710009d50c(component->refl_GetDynamicClass(), fn_710044e708()) ? component : nullptr;
    }
    if (self->attack_name && self->attack_name[0])
        return AsGroundAttack(static_cast<ReflectedObject*>(
            fn_7101109df4(reinterpret_cast<UnkScorpiusAI_b69a4*>(ai), &self->attack_name)));
    if (!ai)
        return nullptr;
    return AsGroundAttack(reinterpret_cast<UnkHyperDashAI_ovb0095*>(ai)->attack);
}
