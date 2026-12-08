// Unit 1454: builds a rotation matrix that turns towards the direction of the target's local matrix
// (in the frame of its transform with the translation dropped), optionally clamped by a grapple tunable.
// Names and layouts are placeholders.
#include <math.h>

#include "base/math/Matrix44.h"
#include "game/CSamusGrappleMovementState.h"
#include "types.h"

base::math::Matrix44 fn_7100078d1c(f32 angle);

struct UnkGrappleTunable_l983970 {
    u8 pad_0x0[0x78];
    f32 field_0x78;
};

struct UnkTurnTarget_l983970 {
    f32 field_0x0;
    u8 pad_0x4[0x78 - 0x4];
    base::math::Matrix44 matrix;     // 0x78
    base::math::Matrix44 transform;  // 0xb8
};

// The matrix with its translation column cleared.
inline base::math::Matrix44 WithoutTranslation(const base::math::Matrix44& world) {
    base::math::Matrix44 rotation;
    rotation.m[0] = world.m[0];
    rotation.m[1] = world.m[1];
    rotation.m[2] = world.m[2];
    rotation.m[4] = world.m[4];
    rotation.m[5] = world.m[5];
    rotation.m[6] = world.m[6];
    rotation.m[8] = world.m[8];
    rotation.m[9] = world.m[9];
    rotation.m[10] = world.m[10];
    rotation.m[12] = world.m[12];
    rotation.m[13] = world.m[13];
    rotation.m[14] = world.m[14];
    rotation.m[15] = world.m[15];
    rotation.m[3] = 0.0f;
    rotation.m[7] = 0.0f;
    rotation.m[11] = 0.0f;
    return rotation;
}

base::math::Matrix44 fn_7100983970(UnkTurnTarget_l983970* target, f32 sign, bool clamp) {
    base::math::Matrix44 result = {};
    result.m[15] = 1.0f;
    result.m[10] = 1.0f;
    result.m[5] = 1.0f;
    result.m[0] = 1.0f;

    base::math::Matrix44 local =
        fn_71000127c8(WithoutTranslation(fn_710002614c(&target->transform)), target->matrix);

    f32 x = local.m[2];
    f32 z = local.m[10];
    f32 lengthSq = x * x + z * z;
    if (lengthSq > 1.1920929e-07f) {
        f32 inv = 1.0f / sqrtf(lengthSq);
        f32 c = x * inv * sign;
        if (c < 0.99999f) {
            f32 angle;
            if (c >= 0.0f) {
                angle = asinf(z * inv * sign);
            } else {
                angle = -acosf(c);
            }
            if (clamp) {
                const UnkGrappleTunable_l983970& tunable =
                    reinterpret_cast<const UnkGrappleTunable_l983970&>(g_unk_717273ba88);
                f32 hi = target->field_0x0 * tunable.field_0x78;
                f32 lo = -(target->field_0x0 * tunable.field_0x78);
                angle = !(angle <= lo) ? (angle >= hi ? hi : angle) : lo;
            }
            base::math::CopyMatrix(&result, fn_7100078d1c(angle));
        }
    }
    return result;
}
