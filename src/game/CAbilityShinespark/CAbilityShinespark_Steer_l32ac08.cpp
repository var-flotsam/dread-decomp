// CAbilityShinespark unit: steers the spark, either through the shared steering helper or by
// clamping the velocity along the vertical axis. Names and layouts are placeholders.
#include "base/math/Vector3.h"
#include "types.h"

struct UnkShinesparkMotion {
    u8 pad_0x0[0x14];
    base::math::Vector3 velocity;
    u8 pad_0x20[0x30];
    f32 field_0x50;
};

struct UnkShinesparkInput {
    u8 pad_0x0[0x24];
    f32 field_0x24;
    u8 pad_0x28[0x8];
    f32 field_0x30;
};

__attribute__((visibility("hidden"))) extern const u8 g_unk_7101648eb8[];

base::math::Vector3 fn_7100d4dce4(const base::math::Vector3& v, const base::math::Vector3& axis, f32 limit);
void fn_710032e678(void* owner, UnkShinesparkMotion* motion, UnkShinesparkInput* input, const void* table,
                   f32 target, f32 height, f32 rate);

static inline bool IsNearZero(f32 value) {
    return value - 0.001f <= 0.0f && value + 0.001f >= 0.0f;
}

static inline base::math::Vector3 ClampAlong(UnkShinesparkMotion* motion, const base::math::Vector3* top,
                                             const base::math::Vector3* bottom, f32 dir) {
    f32 limit = (top->y + 1.0f - __builtin_fabsf(bottom->y)) / motion->field_0x50;
    f32 sign = (f32)((s32)(dir > 0.0f) - (s32)(dir < 0.0f));
    base::math::Vector3 axis(-0.0f * sign, -sign, -0.0f * sign);
    return fn_7100d4dce4(motion->velocity, axis, limit);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710032ac08(void* owner, UnkShinesparkMotion* motion, const base::math::Vector3* top,
                   const base::math::Vector3* bottom, bool vertical, bool locked, const base::math::Vector3* base,
                   UnkShinesparkInput* input) {
    if (!vertical && !locked) {
        bool falling = input->field_0x30 < 0.0f;
        f32 height = top->y;
        f32 offset = falling ? height : -height;
        fn_710032e678(owner, motion, input, g_unk_7101648eb8, base->y + offset, height, 0.17453292f);
        return;
    }

    f32 dir = input->field_0x24;
    motion->velocity = IsNearZero(dir) ? motion->velocity : ClampAlong(motion, top, bottom, dir);
}
