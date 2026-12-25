// Unit 244: sets a view's perspective (field of view, near and far planes), resets its axes to look
// down -z and caches the half-angle terms.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/Vector3.h"
#include "game/UnkTU244.h"
#include "game/UnkTU311.h"
#include "types.h"

struct UnkLookAtView;

struct UnkPerspView_l1b8098 {
    u8 pad_0x0[0x74];
    f32 field_0x74;
    f32 tan_half_fov_y;  // 0x78
    f32 tan_half_fov;    // 0x7c
    f32 fov;             // 0x80, in degrees
    f32 fov_y;           // 0x84, in radians
    f32 far_dist;        // 0x88
    f32 near_dist;       // 0x8c
    u8 pad_0x90[0x4];
    f32 field_0x94;
    f32 aspect;    // 0x98
    f32 distance;  // 0x9c
    u8 pad_0xa0[0x8];
    base::math::Vector3 eye;     // 0xa8
    base::math::Vector3 dir;     // 0xb4
    base::math::Vector3 up;      // 0xc0
    base::math::Vector3 right;   // 0xcc
    base::math::Vector3 target;  // 0xd8
    u8 pad_0xe4[0x184];
    f32 sin_cull;      // 0x268
    f32 cos_cull;      // 0x26c
    f32 inv_cos_cull;  // 0x270
    f32 cos2_cull;     // 0x274
    f32 tan_cull;      // 0x278
};
static_assert(__builtin_offsetof(UnkPerspView_l1b8098, sin_cull) == 0x268, "");

static inline f32 DegToRad(f32 deg) { return deg * 3.14159265358979323846 / 180.0; }
static inline f32 Tan(f32 a) { return sinf(a) / cosf(a); }

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71001b8098(UnkLookAtView* view, f32 fov, f32 near_dist, f32 far_dist) {
    auto* self = reinterpret_cast<UnkPerspView_l1b8098*>(view);
    self->field_0x74 = self->distance;
    near_dist = fmaxf(near_dist, 0.01f);
    f32 min_far = near_dist + 0.01f;
    self->far_dist = min_far < far_dist ? far_dist : min_far;
    self->near_dist = near_dist;
    // Looking down -z from the eye.
    const base::math::Vector3 forward(0.0f, 0.0f, -1.0f);
    f32 distance = self->distance;
    self->target.x = distance * forward.x + self->eye.x;
    self->target.y = distance * forward.y + self->eye.y;
    self->target.z = distance * forward.z + self->eye.z;
    self->right = base::math::Vector3(-1.0f, 0.0f, 0.0f);
    self->up = base::math::Vector3(0.0f, 1.0f, 0.0f);
    self->dir = forward;
    self->fov = fov;

    // A degree wider than half the field of view.
    f32 cull = DegToRad(fov) * 0.5f + 0.017453292f;
    self->sin_cull = sinf(cull);
    f32 c = cosf(cull);
    self->cos_cull = c;
    self->cos2_cull = c * c;
    f32 inv = 1.0f / c;
    self->tan_cull = inv * self->sin_cull;
    self->inv_cos_cull = inv;

    self->tan_half_fov = Tan(DegToRad(fov * 0.5f));
    f32 fov_y = DegToRad(fn_7100217ee0(self->fov, self->field_0x94));
    self->fov_y = fov_y;
    self->tan_half_fov_y = Tan(self->aspect * (fov_y * 0.5f));
    fn_71001b7eb4(view);
}
