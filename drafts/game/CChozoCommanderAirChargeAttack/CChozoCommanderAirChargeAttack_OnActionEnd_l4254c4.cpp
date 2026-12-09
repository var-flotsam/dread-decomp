// CChozoCommanderAirChargeAttack's unit (643): when the air charge's action (0x407fa97ab1c276fb) ends, plays the
// follow-up action, turning the owner toward the side the target will be on when it faces away, then unhooks the
// callback link (+0x68, handle +0x80). Names and layouts are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/UnkMatrix44Words.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "game/UnkActor.h"
#include "game/UnkKraidCreatureVec.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU54.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game_s2/UnkParams.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::CVector3D;

struct UnkAirChargeAction_l4254c4 {
    u8 pad_0x0[0x30];
    u64 id;  // 0x30
};

struct UnkAirChargeTrack_l4254c4 {
    u8 pad_0x0[0x38];
    UnkAirChargeAction_l4254c4* action;  // 0x38
};

struct UnkAirChargeSource_l4254c4 {
    u8 pad_0x0[0x10];
    UnkAirChargeTrack_l4254c4* track;  // 0x10
};

struct UnkAirChargeEvent_l4254c4 {
    s32 kind;
    UnkAirChargeSource_l4254c4* source;  // 0x8
};

struct UnkTurnQuery_l4254c4 {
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

struct UnkAirChargeAttack_l4254c4 {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x4c];
    base::math::Vector3 offset;  // 0x5c
    u8 link[0x18];               // 0x68
    WeakHandle* handle;          // 0x80
};

inline const base::math::Matrix44* Transform(UnkActor* actor) {
    return reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38);
}

inline f32 Sign(f32 v) {
    return static_cast<f32>((v > 0.0f) - (v < 0.0f));
}

// Asks the animation for the action `hash` on the main track, from the start, with the default blend.
static inline void Send(void* animation, u64 hash, base::reflection::UnkReflTypeIdArg* mode,
                        base::reflection::UnkReflTypeIdArg* mask) {
    mode->id = 0;
    mask->id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(animation, hash, 0xf4061ff25a2163d6ull, mode, &g_action_blend_time_default, &g_anim_time_ref_start, mask);
}

bool fn_71004254c4(UnkAirChargeAttack_l4254c4* self, const UnkAirChargeEvent_l4254c4* event) {
    if (event->kind != 1 || event->source->track->action->id != 0x407fa97ab1c276fbull)
        return true;
    void* anim = self->owner->field_0x220;
    void* ai = self->owner->field_0x298;
    UnkActor* target = fn_7100d7c990(self->owner);
    if (anim && ai && target) {
        f32 aimX = target->field_0x44;
        {
            UnkKraidCreatureVec velocity = fn_7100d7be08(target);
            aimX += velocity.x * 0.2f;
        }
        f32 dir;
        {
            UnkMatrix44Words rotation = CopyMatrixWithoutTranslation(
                reinterpret_cast<const UnkMatrix44Words*>(&fn_710002614c(Transform(self->owner))));
            base::math::Vector3 offset = TransformPointByMatrixWithPerspectiveDivide(
                reinterpret_cast<const UnkMat4f*>(&rotation), &self->offset);
            dir = aimX >= self->owner->field_0x44 + offset.x ? 1.0f : -1.0f;
        }
        bool facing = Sign(dir) == Sign(fn_710002614c(Transform(self->owner)).m[2]);
        switch (static_cast<int>(facing)) {
        case 1:
            base::reflection::UnkReflTypeIdArg mode_a;
            base::reflection::UnkReflTypeIdArg mask_a;
            Send(anim, 0xe3779ee8dacd6c46ull, &mode_a, &mask_a);
            break;
        default:
            base::reflection::UnkReflTypeIdArg mode_b;
            base::reflection::UnkReflTypeIdArg mask_b;
            Send(anim, 0xe750d60faa7f5712ull, &mode_b, &mask_b);
            UnkTurnQuery_l4254c4 query;
            CVector3D way;
            way.x = dir;
            way.y = 0.0f;
            way.z = 0.0f;
            query.Set(way);
            fn_71006f4b0c(ai, &query, 0);
            break;
        }
    }
    if (WeakHandle* handle = self->handle) {
        if (UnkWeakTarget* track = handle->target)
            fn_710117b3f0(track, self->link);
        ResetRef(&self->handle);
    }
    return true;
}
