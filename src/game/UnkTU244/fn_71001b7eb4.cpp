// Unit 244: recomputes a view's up and right axes from its direction: the up axis (a given one, or
// world up), rolled about the direction, then made orthogonal to it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/Matrix44.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkLookAtView;

struct UnkViewAxes_l1b7eb4 {
    u8 pad_0x0[0x90];
    f32 roll;  // 0x90
    u8 pad_0x94[0x20];
    base::math::Vector3 dir;    // 0xb4, unit length
    base::math::Vector3 up;     // 0xc0
    base::math::Vector3 right;  // 0xcc
    u8 pad_0xd8[0x24];
    f32 aim_roll;  // 0xfc, used while field_0x27e is set
    u8 pad_0x100[0x1c];
    base::math::Vector3 given_up;  // 0x11c
    u8 pad_0x128[0x156];
    bool field_0x27e;
    u8 pad_0x27f[0x61];
    bool has_given_up;  // 0x2e0
};
static_assert(__builtin_offsetof(UnkViewAxes_l1b7eb4, given_up) == 0x11c, "");
static_assert(__builtin_offsetof(UnkViewAxes_l1b7eb4, field_0x27e) == 0x27e, "");
static_assert(__builtin_offsetof(UnkViewAxes_l1b7eb4, has_given_up) == 0x2e0, "");

void fn_71001b7eb4(UnkLookAtView* view) {
    auto* self = reinterpret_cast<UnkViewAxes_l1b7eb4*>(view);
    if (self->has_given_up) {
        self->up = self->given_up;
        // Nearly along the direction: use the z axis instead.
        if (fabsf(Dot(self->up, self->dir)) > 0.999f) {
            self->up = base::math::Vector3(0.0f, 0.0f, 1.0f);
        }
    } else {
        self->up = base::math::Vector3(0.0f, 1.0f, 0.0f);
    }

    f32 roll = self->field_0x27e ? self->aim_roll : self->roll;
    if (fabsf(roll) > 0.001f) {
        base::math::Matrix44 rotation = fn_710007966c(&self->dir, -roll);
        self->up = TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&rotation), &self->up);
    }
    self->right = Cross(self->dir, self->up);
    self->right = Normalized(self->right);
    self->up = Cross(self->right, self->dir);
}
