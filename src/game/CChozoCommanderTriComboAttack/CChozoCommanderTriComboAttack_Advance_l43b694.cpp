// CChozoCommanderTriComboAttack: moves the combo on from the animation action that is playing to the
// next one, setting the attack's two timers (+0x58, +0x5c) and turning the owner toward its target
// where needed, then flags the CChozoCommanderAIComponent.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/math/Matrix44.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CLifeComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::CVector3D;

__attribute__((visibility("hidden"))) extern const CVector3D g_unk_7101649558;  // to the right
__attribute__((visibility("hidden"))) extern const CVector3D g_unk_7101649564;  // to the left

struct UnkChozoCommanderAI_43b694 {
    void** vtable;
    u8 pad_0x8[0x37];
    u8 field_0x3f;
    u8 pad_0x40[0x15ec0];
    bool field_0x15f00;

    const base::reflection::CClass* vf_0x0() {
        return reinterpret_cast<const base::reflection::CClass* (*)(UnkChozoCommanderAI_43b694*)>(vtable[0])(this);
    }
};
static_assert(__builtin_offsetof(UnkChozoCommanderAI_43b694, field_0x15f00) == 0x15f00, "");

struct UnkTurnQuery_43b694 {
    void** vtable;
    CVector3D field_0x8;
    u8 field_0x14;
    u8 pad_0x15[7];
    u8 field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20;
    u64 field_0x28;
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;

    // Fills the query to turn the actor the way `dir` points.
    void Set(const CVector3D& dir) {
        vtable = g_unk_7101a24b58 + 2;
        field_0x1c = 0;
        field_0x34 = 0;
        field_0x20 = 0;
        field_0x28 = 0;
        field_0x30 = 0;
        field_0x8 = dir;
        field_0x14 = 1;
    }
};

inline const base::math::Matrix44* Transform(UnkActor* actor) {
    return reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38);
}

// The way a transform faces: its third column.
inline CVector3D Facing(const base::math::Matrix44* transform) {
    const base::math::Matrix44& m = fn_710002614c(transform);
    CVector3D v;
    v.x = m.m[2];
    v.y = m.m[6];
    v.z = m.m[10];
    return v;
}

// The actor's position: the translation column of its transform.
inline CVector3D Position(UnkActor* actor) {
    CVector3D v;
    v.x = actor->field_0x44;
    v.y = actor->field_0x54;
    v.z = actor->field_0x64;
    return v;
}

inline CVector3D Delta(const CVector3D& a, const CVector3D& b) {
    CVector3D v;
    v.x = a.x - b.x;
    v.z = a.z - b.z;
    v.y = a.y - b.y;
    return v;
}

inline f32 Dot(const CVector3D& a, const CVector3D& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

struct UnkTriComboAttack_43b694 {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x48];
    f32 field_0x58;
    f32 field_0x5c;

    // True when the target is on the side the owner faces and less than `limit` away along x.
    bool CanFollowUp(f32 limit) {
        UnkActor* target = fn_7100d7c990(owner);
        if (!target)
            return false;
        UnkActor* self = owner;
        UnkChozoCommanderAI_43b694* ai = static_cast<UnkChozoCommanderAI_43b694*>(self->field_0x240);
        if (!ai)
            return false;
        const base::math::Matrix44* transform = Transform(self);
        f32 x = self->field_0x44;
        f32 targetX = target->field_0x44;
        CVector3D side = targetX > x ? g_unk_7101649558 : g_unk_7101649564;
        if (!(Dot(side, Facing(transform)) > 0.0f))
            return false;
        if (!ai->field_0x3f)
            return false;
        if (__builtin_fabsf(x - targetX) > limit)
            return false;
        return true;
    }

    // Turns the owner toward the target when it faces away from it; false when there is nothing to do.
    bool TurnToward(UnkActor* target, void* life, UnkTurnQuery_43b694& query) {
        CVector3D targetPos = Position(target);
        CVector3D pos = Position(owner);
        if (fn_7101161088(life))
            return false;
        CVector3D toTarget = Delta(targetPos, pos);
        if (!(Dot(toTarget, Facing(Transform(owner))) < 0.0f))
            return false;
        query.Set(toTarget.x > 0.0f ? g_unk_7101649558 : g_unk_7101649564);
        fn_71006f4b0c(owner->field_0x298, &query, 1);
        return true;
    }
};

void fn_710043b694(UnkTriComboAttack_43b694* self) {
    UnkTurnQuery_43b694 query;
    base::reflection::UnkReflTypeIdArg mode;
    base::reflection::UnkReflTypeIdArg mask;
    UnkActor* target = fn_7100d7c990(self->owner);
    void* life = target ? target->field_0x1b8 : nullptr;
    UnkActor* owner = self->owner;
    UnkChozoCommanderAI_43b694* ai = static_cast<UnkChozoCommanderAI_43b694*>(owner->field_0x240);
    UnkAnimationComponent* anim = static_cast<UnkAnimationComponent*>(owner->field_0x220);
    if (ai && !fn_710009d50c(ai->vf_0x0(), fn_710044e708()))
        ai = nullptr;
    if (!life || !anim)
        return;
    if (!target || !ai)
        return;

    u64 next;
    if (fn_710117ae38(anim, 0x310a576b96c2109f, false)) {
        if (self->CanFollowUp(1350.0f)) {
            self->field_0x58 = 25.0f;
            self->field_0x5c = -1.0f;
            next = 0x833485f867874136;
        } else {
            if (!self->TurnToward(target, life, query))
                return;
            next = 0xaf4dcd84ff7b21e7;
        }
    } else if (fn_710117ae38(anim, 0x833485f867874136, false)) {
        if (self->CanFollowUp(965.0f)) {
            self->field_0x58 = 0.0f;
            next = 0x6369516fadbe7bd2;
        } else {
            self->field_0x58 = -1.0f;
            if (!self->TurnToward(target, life, query))
                return;
            next = 0xf6b8c134542f6523;
        }
    } else if (fn_710117ae38(anim, 0x6369516fadbe7bd2, false)) {
        self->field_0x58 = -1.0f;
        self->field_0x5c = -1.0f;
        if (!self->TurnToward(target, life, query))
            return;
        next = 0x4fa3a042a819531c;
    } else {
        return;
    }

    mode.id = 1;
    mask.id = base::global::timeline::AllLayers().bits;
    if (CAnimationComponent_SendActionToTrack(anim, next, 0xf4061ff25a2163d6, &mode, &g_action_blend_time_zero,
                                              &g_anim_time_ref_start, &mask))
        ai->field_0x15f00 = true;
}
