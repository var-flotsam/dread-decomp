// behaviortree::CCanAttackCondition's unit (tools/tu_map.py): whether the actor can attack its target with
// the named attack (or the AI's current one, or one the AI picks). Names and layouts are placeholders.
#include "base/UnkVtableList.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAttack.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU394.h"
#include "game_s2/UnkRefObject.h"
#include "types.h"

#include <math.h>

struct UnkScorpiusAI_b69a4;
struct UnkAIAttackComponent4_ovb0050;
struct UnkGoliathXSlamAttack_b58a3;

// A node of the list below: its link to the next node is at +8.
struct UnkQueryNode_l397cd8 {
    u64 field_0x0;
    UnkQueryNode_l397cd8* next;
};

// A list of nodes freed through the allocator.
struct UnkQueryNodeList_l397cd8 : base::UnkVtableList<void> {
    ~UnkQueryNodeList_l397cd8() {
        vtable = g_unk_7101a21540 + 0x10;
        UnkQueryNode_l397cd8* n = static_cast<UnkQueryNode_l397cd8*>(head);
        while (n) {
            UnkQueryNode_l397cd8* next = n->next;
            allocator->Free(n);
            n = next;
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
    }
};

// A counted reference released on destruction.
struct UnkQueryRef_l397cd8 {
    UnkRefObject* p;
    ~UnkQueryRef_l397cd8() {
        if (p) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};

// The query an attack check takes: built by fn_71002c6f80 from the actor and the parameters.
struct UnkAttackQuery_l397cd8 {
    UnkQueryRef_l397cd8 ref;
    f32 field_0x8;  // the distance to the target
    f32 field_0xc;
    u8 pad_0x10[0x9];
    bool field_0x19;
    u8 pad_0x1a[0xe];
    UnkQueryNodeList_l397cd8 nodes;  // 0x28

    UnkAttackQuery_l397cd8(UnkActor* actor, void* params) {
        fn_71002c6f80(reinterpret_cast<UnkAttackQuery_ovb0115*>(this), actor, params);
    }
};
static_assert(__builtin_offsetof(UnkAttackQuery_l397cd8, nodes) == 0x28, "layout");

struct UnkAttack_l397cd8 {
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
    virtual bool vf_0x58(UnkAttackQuery_l397cd8* query, u32 mode);
};

struct UnkAttackState_l397cd8 {
    u8 pad_0x0[0xec];
    s32 field_0xec;
};

struct UnkAI_l397cd8 {
    void** vtable;
    u8 pad_0x8[0x1138];
    u32 mode;  // 0x1140
    u8 pad_0x1144[0x4];
    UnkAttack_l397cd8* attack;  // 0x1148
    u8 pad_0x1150[0x18];
    u8 params[0x4a8];  // 0x1168, the attack parameters
    UnkAttackState_l397cd8* field_0x1610;
    u8 pad_0x1618[0x13081];
    u8 field_0x14699;

    void vf_0x6b8(UnkAttackQuery_l397cd8* query) {
        reinterpret_cast<void (*)(UnkAI_l397cd8*, UnkAttackQuery_l397cd8*)>(vtable[0x6b8 / 8])(this, query);
    }
};
static_assert(__builtin_offsetof(UnkAI_l397cd8, field_0x1610) == 0x1610, "layout");
static_assert(__builtin_offsetof(UnkAI_l397cd8, field_0x14699) == 0x14699, "layout");

struct UnkCanAttackActor_l397cd8 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x18];
    UnkAI_l397cd8* ai;  // 0x240
    u8 pad_0x248[0x30];
    UnkAIAttackComponent4_ovb0050* attack_component;  // 0x278
};

// The condition's attack name (a string: its text first).
struct UnkCanAttackName_l397cd8 {
    const char* data;
};

struct UnkCanAttack_l397cd8 {
    u8 pad_0x0[0x18];
    UnkActor* actor;  // 0x18
    u8 pad_0x20[0x18];
    UnkCanAttackName_l397cd8 name;  // 0x38
    u8 pad_0x40[0x28];
    bool field_0x68;
    bool field_0x69;  // the query gets no distance
    bool field_0x6a;  // with no attack, let the AI pick one
};

struct UnkAICall_b0143;
struct UnkAIResult_b0143;
void* fn_71010ffe3c(UnkAICall_b0143* ai, UnkAIResult_b0143* query, bool flag);
bool fn_7101134648(UnkAIAttackComponent4_ovb0050* self, UnkGoliathXSlamAttack_b58a3* attack, bool flag);

static inline UnkCanAttackActor_l397cd8* Owner(UnkActor* actor) {
    return reinterpret_cast<UnkCanAttackActor_l397cd8*>(actor);
}

// Looks up the named attack, or takes the AI's current one; `has_ai` says whether there was an AI to ask.
static inline UnkAttack_l397cd8* FindAttack(UnkAI_l397cd8* ai, const UnkCanAttackName_l397cd8& name,
                                            bool& has_ai) {
    if (name.data && name.data[0]) {
        if (ai) {
            UnkAttack_l397cd8* attack = static_cast<UnkAttack_l397cd8*>(fn_7101109df4(
                reinterpret_cast<UnkScorpiusAI_b69a4*>(ai), const_cast<UnkCanAttackName_l397cd8*>(&name)));
            has_ai = true;
            return attack;
        }
    } else if (ai) {
        has_ai = true;
        return ai->attack;
    }
    has_ai = false;
    return nullptr;
}

bool fn_7100397cd8(UnkCanAttack_l397cd8* self) {
    UnkActor* target = self->actor ? fn_7100d7c990(self->actor) : nullptr;
    UnkAI_l397cd8* ai = self->actor ? Owner(self->actor)->ai : nullptr;
    UnkAnimationComponent* animation = self->actor ? Owner(self->actor)->animation : nullptr;
    bool has_ai;
    UnkAttack_l397cd8* attack = FindAttack(ai, self->name, has_ai);
    if (!target)
        return false;

    if (attack) {
        UnkAttackQuery_l397cd8 query(self->actor, ai->params);
        query.field_0x19 = self->field_0x68;
        if (!self->field_0x69) {
            f32 distance;
            // Along x alone when the AI's attack state says so, else in the plane.
            if (has_ai && ai->field_0x1610 && ai->field_0x1610->field_0xec == 1) {
                distance = fabsf(self->actor->field_0x44 - target->field_0x44);
            } else {
                base::math::CVector2D flat;
                base::math::CVector3D diff;
                UnkActor* actor = self->actor;
                f32 ox = target->field_0x44, oy = target->field_0x54, oz = target->field_0x64;
                f32 ax = actor->field_0x44, ay = actor->field_0x54, az = actor->field_0x64;
                diff.x = ax - ox;
                diff.y = ay - oy;
                diff.z = az - oz;
                fn_710007b430(&flat, &diff);
                distance = __builtin_sqrtf(flat.x * flat.x + flat.y * flat.y);
            }
            query.field_0x8 = query.field_0xc = distance;
        }
        if (ai->field_0x14699)
            ai->vf_0x6b8(&query);
        if (!attack->vf_0x58(&query, ai->mode))
            return false;
    } else {
        if (!self->field_0x6a)
            return false;
        UnkAttackQuery_l397cd8 query(self->actor, ai->params);
        query.field_0x19 = self->field_0x68;
        if (!self->field_0x69) {
            f32 distance;
            // Along x alone when the AI's attack state says so, else in the plane.
            if (has_ai && ai->field_0x1610 && ai->field_0x1610->field_0xec == 1) {
                distance = fabsf(self->actor->field_0x44 - target->field_0x44);
            } else {
                base::math::CVector2D flat;
                base::math::CVector3D diff;
                UnkActor* actor = self->actor;
                f32 ox = target->field_0x44, oy = target->field_0x54, oz = target->field_0x64;
                f32 ax = actor->field_0x44, ay = actor->field_0x54, az = actor->field_0x64;
                diff.x = ax - ox;
                diff.y = ay - oy;
                diff.z = az - oz;
                fn_710007b430(&flat, &diff);
                distance = __builtin_sqrtf(flat.x * flat.x + flat.y * flat.y);
            }
            query.field_0x8 = query.field_0xc = distance;
        }
        if (ai->field_0x14699)
            ai->vf_0x6b8(&query);
        attack = static_cast<UnkAttack_l397cd8*>(fn_71010ffe3c(
            reinterpret_cast<UnkAICall_b0143*>(ai), reinterpret_cast<UnkAIResult_b0143*>(&query), false));
        if (!attack)
            return false;
    }

    if (!self->actor)
        return false;
    UnkAIAttackComponent4_ovb0050* component = Owner(self->actor)->attack_component;
    return component &&
           fn_7101134648(component, reinterpret_cast<UnkGoliathXSlamAttack_b58a3*>(attack), false) &&
           (!fn_710117b348(animation, fn_7100d2b3a8()) ||
            fn_710117b348(Owner(self->actor)->animation, fn_7100bfac38()));
}
