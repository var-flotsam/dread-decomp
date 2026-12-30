// Unit 244: moves a look-at view's eye to a point, keeping it aimed at the point it looked at before
// (when field_0x27c is set), then recomputes the target.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "game/UnkLookAtView.h"
#include "game/UnkTU244.h"
#include "game/UnkXformNode.h"
#include "types.h"

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71001ba980(UnkXformTarget* target, const base::math::Vector3* pos) {
    auto* self = reinterpret_cast<UnkLookAtView*>(target);
    if (self->field_0x27e)
        return;
    if (self->field_0x27c) {
        // The point looked at so far.
        f32 d = self->distance;
        base::math::Vector3 aim(d * self->dir.x + self->field_0xa8.x, d * self->dir.y + self->field_0xa8.y,
                                d * self->dir.z + self->field_0xa8.z);
        self->field_0xa8 = *pos;
        f32 dx = aim.x - self->field_0xa8.x;
        f32 dy = aim.y - self->field_0xa8.y;
        f32 dz = aim.z - self->field_0xa8.z;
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
        self->field_0xa8 = *pos;
    }
    self->field_0xd8.x = self->distance * self->dir.x + self->field_0xa8.x;
    self->field_0xd8.y = self->distance * self->dir.y + self->field_0xa8.y;
    self->field_0xd8.z = self->distance * self->dir.z + self->field_0xa8.z;
}
