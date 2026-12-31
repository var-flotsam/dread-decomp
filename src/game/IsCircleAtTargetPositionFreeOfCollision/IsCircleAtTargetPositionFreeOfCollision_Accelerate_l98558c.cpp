// build-flags: debug-info
// Unit 1454: while the rope is taut, works out the swing speed the grapple tunable and the owner's gravity allow,
// limits the change against the current speed and asks the movement for the resulting velocity.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include "game/CMovementComponent.h"
#include "game/CSamusGrappleMovementState.h"
#include "game/UnkGrappleSwing_TU1454.h"
#include "game/UnkTU1450.h"
#include "game/UnkTU1454.h"
#include "types.h"

struct UnkMove_b152;
f32 fn_71009e5114(UnkMove_b152* self);
struct UnkSelf_l9842e4;
struct UnkTarget_l9842e4;
UnkTarget_l9842e4* fn_710097f1c8(UnkSelf_l9842e4* self);

struct UnkMovementVec_71010d08d4 {
    f32 x, y, z;
};

// The grapple movement tunable (g_tunable_samus_grapple_movement_state).
struct UnkGrappleTunable_l98558c {
    u8 pad_0x0[0x54];
    f32 fSwingProgressiveImpulseAccel;  // 0x54
    f32 fSwingProgressiveMaxTime;       // 0x58
    f32 fSwingMaxAngCos;                // 0x5c
};

static inline const UnkGrappleTunable_l98558c& GrappleTunable() {
    return reinterpret_cast<const UnkGrappleTunable_l98558c&>(g_tunable_samus_grapple_movement_state);
}

struct UnkGrappleOwner_l98558c {
    u8 pad_0x0[0x38];
    UnkMove_b152* movement;  // 0x38
    u8 pad_0x40[0xb78 - 0x40];
    f32 boost;   // 0xb78
    f32 length;  // 0xb7c
};
static_assert(__builtin_offsetof(UnkGrappleOwner_l98558c, boost) == 0xb78, "layout");

struct UnkGrappleLink_l98558c {
    u8 pad_0x0[0x8];
    UnkGrappleOwner_l98558c* owner;
};

struct UnkGrapple_l98558c {
    u8 pad_0x0[0x8];
    UnkGrappleLink_l98558c* link;  // 0x8
    u8 pad_0x10[0x3c4 - 0x10];
    f32 dir;  // 0x3c4
    s32 mode;
    f32 timer;  // 0x3cc

    UnkGrappleOwner_l98558c* Owner() const { return link->owner; }
};
static_assert(__builtin_offsetof(UnkGrapple_l98558c, timer) == 0x3cc, "layout");

static inline UnkMovementVec_71010d08d4 operator*(f32 scale, UnkMovementVec_71010d08d4 v) {
    return {scale * v.x, scale * v.y, scale * v.z};
}

static inline UnkMovementVec_71010d08d4 operator+(UnkMovementVec_71010d08d4 a, UnkMovementVec_71010d08d4 b) {
    return {a.x + b.x, a.y + b.y, a.z + b.z};
}

static inline const UnkMovementVec_71010d08d4& AsVec(const f32 (&v)[3]) {
    return reinterpret_cast<const UnkMovementVec_71010d08d4&>(v);
}

static inline f32 Max(f32 a, f32 b) {
    return a > b ? a : b;
}

static inline f32 Min(f32 a, f32 b) {
    return a < b ? a : b;
}

static inline f32 Lerp(f32 a, f32 b, f32 t) {
    return a + (b - a) * t;
}

static inline bool IsTaut(const UnkGrappleRope_TU1454* rope) {
    return rope->tension > 1e-5f;
}

static inline f32 BoostScale(const UnkGrapple_l98558c* self) {
    f32 boost = self->Owner()->boost * 2.0f;
    f32 scale = Lerp(0.0f, 0.1f, !(boost >= 1.0f) ? boost : 1.0f) + 1.0f;
    if (boost <= 0.0f)
        scale = 1.0f;
    return scale;
}

static inline f32 SwingSpeed(UnkGrapple_l98558c* self, const UnkGrappleRope_TU1454* rope) {
    f32 speed = 0.0f;
    if (fn_710097f1c8(reinterpret_cast<UnkSelf_l9842e4*>(self)) && IsTaut(rope)) {
        UnkGrappleOwner_l98558c* owner = self->Owner();
        UnkMove_b152* movement = owner->movement;
        f32 reach = owner->length * (1.0f - GrappleTunable().fSwingMaxAngCos);
        f32 top = fn_71009e5114(movement) * reach;
        f32 drop = owner->length - rope->field_0x4;
        drop = !(drop < 0.0f) ? drop : 0.0f;
        const f32 fall = fn_71009e5114(movement) * drop;
        f32 energy = top - fall;
        if (energy > 0.0f)
            speed = sqrtf(energy * 2.0f);
    }
    return speed;
}

void fn_710098558c(UnkGrappleSwing_TU1454* swing, const UnkGrappleRope_TU1454* rope, const f32* dt) {
    UnkGrapple_l98558c* self = reinterpret_cast<UnkGrapple_l98558c*>(swing);
    if (!IsTaut(rope))
        return;

    f32 scale = BoostScale(self);
    f32 dir = self->dir;
    const f32 wanted = dir * (scale * SwingSpeed(self, rope));
    f32 change = wanted - rope->speed;
    if (!(self->dir * change > 0.0f))
        return;

    const UnkGrappleTunable_l98558c& tunable = GrappleTunable();
    f32 t = self->timer / tunable.fSwingProgressiveMaxTime;
    t = !(t >= 1.0f) ? t : 1.0f;
    f32 limit = *dt * (tunable.fSwingProgressiveImpulseAccel * (1.0f - t * t));
    if (self->dir > 0.0f)
        change = Min(change, limit);
    else
        change = Max(change, -limit);

    UnkMovementVec_71010d08d4 rope_dir;
    UnkMovementVec_71010d08d4 rope_velocity;
    rope_dir.x = rope->dir[0];
    rope_velocity.x = rope->pos[0];
    rope_dir.z = rope->dir[2];
    rope_velocity.z = rope->pos[2];
    rope_dir.y = rope->dir[1];
    rope_velocity.y = rope->pos[1];
    UnkMovementVec_71010d08d4 velocity = change * rope_dir + rope_velocity;
    fn_71010d08d4(reinterpret_cast<UnkMovement_71010d08d4*>(fn_710097f198(reinterpret_cast<UnkSmBase_b60*>(self))),
                  &velocity, true);
}
