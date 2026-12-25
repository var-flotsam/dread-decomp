// behaviortree::CHyperDashAttackAction's unit (tools/tu_map.py, unit 662): starts the dash attack `target` when
// the owner is a Chozo commander with an attack player and a target actor, after the attack's own check on a
// query carrying the distance to the target.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkVtableList.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAIAttackComponent.h"
#include "game/CAttack.h"
#include "game/UnkActor.h"
#include "game/UnkTU394.h"
#include "game/behaviortree/CAttackAction.h"
#include "game/behaviortree/CHyperDashAttackAction.h"
#include "game/behaviortree/UnkHyperDashAttackAction_l4496a8.h"
#include "game_s2/UnkRefObject.h"
#include "types.h"

#include <math.h>

// A node of the list below: its link to the next node is at +8.
struct UnkQueryNode_l449bdc {
    u64 field_0x0;
    UnkQueryNode_l449bdc* next;
};

// A list of nodes freed through the allocator.
struct UnkQueryNodeList_l449bdc : base::UnkVtableList<void> {
    ~UnkQueryNodeList_l449bdc() {
        vtable = g_unk_7101a21540 + 0x10;
        UnkQueryNode_l449bdc* n = static_cast<UnkQueryNode_l449bdc*>(head);
        while (n) {
            UnkQueryNode_l449bdc* next = n->next;
            allocator->Free(n);
            n = next;
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
    }
};

// A counted reference released on destruction.
struct UnkQueryRef_l449bdc {
    UnkRefObject* p;
    ~UnkQueryRef_l449bdc() {
        if (p) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};

// The query an attack check takes: built by fn_71002c6f80 from the actor and the parameters.
struct UnkAttackQuery_l449bdc {
    UnkQueryRef_l449bdc ref;
    f32 field_0x8;
    f32 field_0xc;
    u8 pad_0x10[0x18];
    UnkQueryNodeList_l449bdc nodes;  // 0x28

    UnkAttackQuery_l449bdc(UnkActor* actor, void* params) {
        fn_71002c6f80(reinterpret_cast<UnkAttackQuery_ovb0115*>(this), actor, params);
    }
};
static_assert(__builtin_offsetof(UnkAttackQuery_l449bdc, nodes) == 0x28, "layout");

// The attack to start: slot 0x58 checks it against a query.
struct UnkDashAttack_l449bdc {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual bool vf_0x58(UnkAttackQuery_l449bdc* query, u32 mode);
};

struct UnkDashMode_l449bdc {
    u8 pad_0x0[0xec];
    s32 field_0xec;
};

struct UnkCommanderAI_l449bdc {
    u8 pad_0x0[0x1140];
    u32 mode;  // 0x1140
    u8 pad_0x1144[0x24];
    u8 params[0x4a8];  // 0x1168, the attack parameters
    UnkDashMode_l449bdc* field_0x1610;
    u8 pad_0x1618[0x148b8];
    bool field_0x15ed0;
};
static_assert(__builtin_offsetof(UnkCommanderAI_l449bdc, field_0x15ed0) == 0x15ed0, "layout");

// The actor's AI component when it is a CChozoCommanderAIComponent.
static inline UnkCommanderAI_l449bdc* GetCommanderAI(UnkActor* actor) {
    base::reflection::ReflectedObject* ai = static_cast<base::reflection::ReflectedObject*>(actor->field_0x240);
    if (ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_710044e708()))
        return reinterpret_cast<UnkCommanderAI_l449bdc*>(ai);
    return nullptr;
}

bool fn_7100449bdc(UnkHyperDashAttackAction_l4496a8* self, void* target, bool flag) {
    UnkCommanderAI_l449bdc* ai = self->actor ? GetCommanderAI(self->actor) : nullptr;
    void* player = self->actor ? fn_71003729a8(reinterpret_cast<UnkAttackActor_ovb0128*>(self->actor)) : nullptr;
    bool started = false;
    UnkActor* other = self->actor ? fn_7100d7c990(self->actor) : nullptr;
    if (!(ai && player && target && other))
        return started;

    UnkAttackQuery_l449bdc query(self->actor, ai->params);
    if (!flag) {
        f32 distance;
        UnkDashMode_l449bdc* dashMode = ai->field_0x1610;
        if (dashMode && dashMode->field_0xec == 1) {
            distance = fabsf(self->actor->field_0x44 - other->field_0x44);
        } else {
            base::math::CVector3D diff;
            UnkActor* actor = self->actor;
            f32 ox = other->field_0x44, oy = other->field_0x54, oz = other->field_0x64;
            f32 ax = actor->field_0x44, ay = actor->field_0x54, az = actor->field_0x64;
            diff.x = ax - ox;
            diff.y = ay - oy;
            diff.z = az - oz;
            base::math::CVector2D flat;
            fn_710007b430(&flat, &diff);
            distance = __builtin_sqrtf(flat.x * flat.x + flat.y * flat.y);
        }
        query.field_0x8 = query.field_0xc = distance;
    }

    UnkDashAttack_l449bdc* attack = static_cast<UnkDashAttack_l449bdc*>(target);
    if (attack->vf_0x58(&query, ai->mode) &&
        fn_7101134420(reinterpret_cast<UnkCommanderPlayer_b67a2*>(player), target, false, 0, nullptr, -1.0f)) {
        started = true;
        ai->field_0x15ed0 = false;
    }
    return started;
}
