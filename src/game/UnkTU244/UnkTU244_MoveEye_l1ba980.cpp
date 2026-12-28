// Unit 244: moves a look-at view's eye to a point, keeping it aimed at the point it looked at before
// (when field_0x27c is set), then recomputes the target.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "game/UnkTU244.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkLookAtView {
    u8 pad_0x0[0x9c];
    f32 distance;  // 0x9c, at least 1
    u8 pad_0xa0[0x8];
    base::math::Vector3 eye;  // 0xa8
    base::math::Vector3 dir;  // 0xb4, unit length
    u8 pad_0xc0[0x18];
    base::math::Vector3 target;  // 0xd8
    u8 pad_0xe4[0x198];
    bool field_0x27c;
    u8 pad_0x27d;
    bool field_0x27e;  // with field_0x27c clear, the view keeps its aim
};
static_assert(__builtin_offsetof(UnkLookAtView, field_0x27e) == 0x27e, "UnkLookAtView placeholder layout");

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71001ba980(UnkXformTarget* target, const base::math::Vector3* pos) {
    auto* self = reinterpret_cast<UnkLookAtView*>(target);
    if (self->field_0x27e)
        return;
    if (self->field_0x27c) {
        // The point looked at so far.
        f32 d = self->distance;
        base::math::Vector3 aim(d * self->dir.x + self->eye.x, d * self->dir.y + self->eye.y,
                                d * self->dir.z + self->eye.z);
        self->eye = *pos;
        f32 dx = aim.x - self->eye.x;
        f32 dy = aim.y - self->eye.y;
        f32 dz = aim.z - self->eye.z;
        self->dir.x = dx;
        self->dir.y = dy;
        self->dir.z = dz;
        self->distance = fmaxf(sqrtf(dx * dx + dy * dy + dz * dz), 1.0f);
        f32 inv = 1.0f / (sqrtf(self->dir.x * self->dir.x + self->dir.y * self->dir.y + self->dir.z * self->dir.z) +
                          0.0001f);
        f32 x = self->dir.x * inv;
        f32 y = self->dir.y * inv;
        f32 z = inv * self->dir.z;
        self->dir.x = x;
        self->dir.y = y;
        self->dir.z = z;
        fn_71001b7eb4(self);
    } else {
        self->eye = *pos;
    }
    self->target.x = self->distance * self->dir.x + self->eye.x;
    self->target.y = self->distance * self->dir.y + self->eye.y;
    self->target.z = self->distance * self->dir.z + self->eye.z;
}
