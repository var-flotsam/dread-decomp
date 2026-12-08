// CScorpiusAIComponent unit: whether a defensive attack can start (the character class allows it, the
// target is not well in front of the actor, and the defensive attack's check passes on a fresh query).
// Names and layouts are placeholders.
#include "base/UnkVtableList.h"
#include "base/math/Matrix44.h"
#include "game/CAttack.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU394.h"
#include "game_s2/UnkRefObject.h"
#include "reflected/CCharClassScorpiusAllowDefensiveAttacksTrack.h"
#include "types.h"

// A node of the list below: its link to the next node is at +8.
struct UnkQueryNode_l696088 {
    u64 field_0x0;
    UnkQueryNode_l696088* next;
};

// A list of nodes freed through the allocator.
struct UnkQueryNodeList_l696088 : base::UnkVtableList<void> {
    ~UnkQueryNodeList_l696088() {
        vtable = g_unk_7101a21540 + 0x10;
        UnkQueryNode_l696088* n = static_cast<UnkQueryNode_l696088*>(head);
        while (n) {
            UnkQueryNode_l696088* next = n->next;
            allocator->Free(n);
            n = next;
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
    }
};

// A counted reference released on destruction.
struct UnkQueryRef_l696088 {
    UnkRefObject* p;
    ~UnkQueryRef_l696088() {
        if (p) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};

// The query an attack check takes: built by fn_71002c6f80 from the actor and the parameters.
struct UnkAttackQuery_l696088 {
    UnkQueryRef_l696088 ref;
    f32 field_0x8;
    f32 field_0xc;
    u8 pad_0x10[9];
    bool field_0x19;
    u8 pad_0x1a[0xe];
    UnkQueryNodeList_l696088 nodes;  // 0x28

    UnkAttackQuery_l696088(UnkActor* actor, void* params) {
        fn_71002c6f80(reinterpret_cast<UnkAttackQuery_ovb0115*>(this), actor, params);
    }
};
static_assert(__builtin_offsetof(UnkAttackQuery_l696088, nodes) == 0x28, "layout");

struct UnkScorpiusDefense_l696088;
bool fn_710068c280(UnkScorpiusDefense_l696088* self, UnkAttackQuery_l696088* query, u32 mode);

struct UnkScorpiusAI_l696088 {
    u8 pad_0x0[0x30];
    UnkActor* actor;  // 0x30
    u8 pad_0x38[0x1108];
    u32 mode;  // 0x1140
    u8 pad_0x1144[0x24];
    u8 params[0x13950];  // 0x1168, the attack parameters
    u8 defense[1];       // 0x14ab8
};
static_assert(__builtin_offsetof(UnkScorpiusAI_l696088, defense) == 0x14ab8, "layout");

// The caller passes three floats it has at hand (still in s0-s2); this function does not read them.
struct UnkScorpiusAI;
bool fn_7100696088(UnkScorpiusAI* ai, f32, f32, f32) {
    UnkScorpiusAI_l696088* self = reinterpret_cast<UnkScorpiusAI_l696088*>(ai);
    UnkAnimationComponent* charClass = static_cast<UnkAnimationComponent*>(self->actor->field_0x220);
    if (!charClass)
        return false;
    if (!fn_710117b348(charClass, CCharClassScorpiusAllowDefensiveAttacksTrack::refl_GetClass()))
        return false;

    if (UnkActor* target = fn_7100d7c990(self->actor)) {
        f32 tx = target->field_0x44, ty = target->field_0x54, tz = target->field_0x64;
        UnkActor* owner = self->actor;
        f32 ox = owner->field_0x44, oy = owner->field_0x54, oz = owner->field_0x64;
        f32 dx = tx - ox;
        f32 dy = ty - oy;
        f32 dz = tz - oz;
        f32 inv = 1.0f / (__builtin_sqrtf(dx * dx + dy * dy + dz * dz) + 0.0001f);
        dx *= inv;
        dy *= inv;
        dz *= inv;
        const base::math::Matrix44& m =
            fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->actor->field_0x38));
        f32 fx = m.m[2], fy = m.m[6], fz = m.m[10];
        f32 facing = fx * dx + dy * fy + dz * fz;
        if (!(facing < 0.8f))
            return false;
    }

    UnkAttackQuery_l696088 query(self->actor, self->params);
    query.field_0x19 = false;
    query.field_0x8 = -1.0f;
    query.field_0xc = -1.0f;
    return fn_710068c280(reinterpret_cast<UnkScorpiusDefense_l696088*>(self->defense), &query, self->mode);
}
