// UnkTU811 (CEmmyAIComponent): whether the E.M.M.I. leaves a point alone (out of reach, not ahead, behind the
// target, or busy); otherwise it sends the owner's animation one of three requests and returns the result.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "../../game_s2/UnkSpitSend.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "game/CAnimationComponent.h"
#include "game/CCharacterMovement.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActor.h"
#include "game/UnkTU811.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU39.h"
#include "game/UnkEmmyAI_b0193.h"
#include "types.h"

bool fn_71005137dc(UnkActor* owner);

using base::math::Dot;
using base::math::Length;

inline base::math::CVector3D operator/(const base::math::CVector3D& v, f32 d) {
    return {v.x / d, v.y / d, v.z / d};
}

static inline base::math::CVector3D Pos(const UnkActor* actor) {
    return {actor->field_0x44, actor->field_0x54, actor->field_0x64};
}


static inline bool Send(void* animation, u64 hash, base::reflection::UnkReflTypeIdArg* mode,
                        base::reflection::UnkReflTypeIdArg* mask) {
    mode->id = 0;
    mask->id = base::global::timeline::AllLayers().bits;
    return CAnimationComponent_SendActionToTrack(animation, hash, 0xf4061ff25a2163d6ull, mode, &g_action_blend_time_default, &g_anim_time_ref_start, mask);
}

// CLEANUP(steering): goto: each send's request keeps stack slots of its own
bool fn_710054ead0(UnkEmmyAI_b0193* self) {
    void* movement = reinterpret_cast<UnkActor*>(self->field_0x30)->field_0x218;
    if (!movement || fn_71010cab0c(movement))
        return false;

    UnkActor* owner = reinterpret_cast<UnkActor*>(self->field_0x30);
    if (!(fabsf(self->point.y - owner->field_0x54) < 300.0f))
        return true;
    base::math::CVector3D delta = self->point - Pos(owner);
    f32 dist = Length(delta);
    if (!(dist < 1000.0f))
        return true;

    base::math::CVector3D dir = delta / dist;
    const base::math::Matrix44& m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(reinterpret_cast<UnkActor*>(self->field_0x30)->field_0x38));
    base::math::CVector3D forward = {m.m[2], m.m[6], m.m[10]};
    if (!(Dot(dir, forward) > 0.3f))
        return true;

    if (UnkActor* target = fn_7100d7c990(reinterpret_cast<UnkActor*>(self->field_0x30))) {
        base::math::CVector3D to_target = Pos(target) - Pos(reinterpret_cast<UnkActor*>(self->field_0x30));
        f32 len = Length(to_target);
        if (len < dist && Dot(forward, to_target / len) > 0.1f)
            return true;
    }

    if (fn_710002fb70(self->field_0x29418) || self->field_0x29f26 || fn_71005137dc(reinterpret_cast<UnkActor*>(self->field_0x30)))
        return true;
    if (void* animation = reinterpret_cast<UnkActor*>(self->field_0x30)->field_0x220) {
        if (fn_7101178e6c(static_cast<UnkTakumakuComponent*>(animation), 10))
            return true;
    }

    if (reinterpret_cast<UnkActor*>(self->field_0x30)->field_0x218 && fn_7100979ef0(reinterpret_cast<UnkActor*>(self->field_0x30)->field_0x218))
        // Jumps over the requests' declarations (see below).
        goto moving;
    if (fn_71010cc38c(reinterpret_cast<UnkActor*>(self->field_0x30)->field_0x218) == 2)
        // Jumps over the requests' declarations (see below).
        goto kind2;
    // Jumps over the requests' declarations (see below).
    goto other;
    // The gotos skip these declarations, so they get no lifetime markers and keep slots of their own
    // (as fn_71005474f4 in this unit).
    base::reflection::UnkReflTypeIdArg mode_moving;
    base::reflection::UnkReflTypeIdArg mask_moving;
    base::reflection::UnkReflTypeIdArg mode_kind2;
    base::reflection::UnkReflTypeIdArg mask_kind2;
    base::reflection::UnkReflTypeIdArg mode_other;
    base::reflection::UnkReflTypeIdArg mask_other;
moving:
    return Send(reinterpret_cast<UnkActor*>(self->field_0x30)->field_0x220, 0x76244453272b959aull, &mode_moving, &mask_moving);
kind2:
    return Send(reinterpret_cast<UnkActor*>(self->field_0x30)->field_0x220, 0x785e4fb1e8de46cbull, &mode_kind2, &mask_kind2);
other:
    return Send(reinterpret_cast<UnkActor*>(self->field_0x30)->field_0x220, 0x30d9709f9a2a7864ull, &mode_other, &mask_other);
}
