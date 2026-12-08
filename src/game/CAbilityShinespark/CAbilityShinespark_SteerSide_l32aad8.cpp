// CAbilityShinespark unit: steers a sideways spark, either through the shared steering helper or by
// clamping the velocity along the horizontal axis. Names and layouts are placeholders.
#include "base/math/Vector3.h"
#include "types.h"

struct UnkShinesparkMotion {
    u8 pad_0x0[0x14];
    base::math::Vector3 velocity;
    u8 pad_0x20[0x30];
    f32 field_0x50;
};

struct UnkShinesparkInput {
    u8 pad_0x0[0x20];
    f32 field_0x20;
    f32 field_0x24;
    u8 pad_0x28[0x4];
    f32 field_0x2c;
    f32 field_0x30;
};

__attribute__((visibility("hidden"))) extern const u8 g_unk_7101648eb0[];

base::math::Vector3 fn_7100d4dce4(const base::math::Vector3& v, const base::math::Vector3& axis, f32 limit);
void fn_710032e678(void* owner, UnkShinesparkMotion* motion, UnkShinesparkInput* input, const void* table,
                   f32 target, f32 height, f32 rate);

static inline bool IsNearZero(f32 value) {
    return value - 0.001f <= 0.0f && value + 0.001f >= 0.0f;
}

static inline base::math::Vector3 ClampAlong(UnkShinesparkMotion* motion, const base::math::Vector3* front,
                                             const base::math::Vector3* back, f32 dir) {
    f32 limit = (front->x + 1.0f - __builtin_fabsf(back->x)) / motion->field_0x50;
    f32 sign = (f32)((s32)(dir > 0.0f) - (s32)(dir < 0.0f));
    base::math::Vector3 axis(-sign, -0.0f * sign, -0.0f * sign);
    return fn_7100d4dce4(motion->velocity, axis, limit);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710032aad8(void* owner, UnkShinesparkMotion* motion, const base::math::Vector3* front,
                   const base::math::Vector3* back, bool vertical, bool locked, const base::math::Vector3* base,
                   UnkShinesparkInput* input) {
    if (!vertical && !locked) {
        bool left = input->field_0x2c < 0.0f;
        f32 width = front->x;
        f32 offset = left ? width : -width;
        fn_710032e678(owner, motion, input, g_unk_7101648eb0, base->x + offset, width * 1.5f, 0.17453292f);
        return;
    }

    f32 dir = input->field_0x20;
    motion->velocity = IsNearZero(dir) ? motion->velocity : ClampAlong(motion, front, back, dir);
}
