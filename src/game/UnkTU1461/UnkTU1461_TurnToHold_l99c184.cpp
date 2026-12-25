// Unit 1461 (CSamusGrappleMovementState's tunable): while the grapple movement still has time left to turn, turns
// the state's matrix by this step's part of the turn and by how much the direction to the hold has tilted since
// the last step. Returns whether it turned.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::math::Matrix44;
using base::math::Vector3;

struct UnkGrappleState_l97d168;
struct UnkMoveData_l97d168;

extern const Vector3 g_unk_710164b370 __attribute__((visibility("hidden")));  // the axis of the tilt

struct UnkGrapplePoint_l99c184;

struct UnkGrapplePointVtable_l99c184 {
    void* pad_0x0[0x188 / 8];
    Vector3 (*vf_0x188)(UnkGrapplePoint_l99c184* self);
};

struct UnkGrapplePoint_l99c184 {
    UnkGrapplePointVtable_l99c184* vtable;
};

struct UnkGrappleHold_l99c184 {
    u8 pad_0x0[0x10];
    UnkGrapplePoint_l99c184* point;  // 0x10
};

struct UnkGrappleTurn_l99c184 {
    u8 pad_0x0[0xb18];
    UnkGrappleHold_l99c184* hold;  // 0xb18
    Matrix44 turn;                 // 0xb20: the whole turn
    f32 turn_time;                 // 0xb60
    f32 time_left;                 // 0xb64
    Vector3 direction;             // 0xb68: to the hold, as of the last step
};
static_assert(__builtin_offsetof(UnkGrappleTurn_l99c184, direction) == 0xb68, "layout");

struct UnkMoveStep_l99c184 {
    f32 dt;           // 0x0
    Matrix44 matrix;  // 0x4
    u8 pad_0x44[0x34];
    Matrix44 rotation;  // 0x78
};
static_assert(__builtin_offsetof(UnkMoveStep_l99c184, rotation) == 0x78, "layout");

inline Vector3 Translation(const Matrix44& matrix) {
    return Vector3(matrix.m[3], matrix.m[7], matrix.m[11]);
}

inline Matrix44 IdentityMatrix() {
    Matrix44 matrix = {};
    matrix.m[15] = 1.0f;
    matrix.m[10] = 1.0f;
    matrix.m[5] = 1.0f;
    matrix.m[0] = 1.0f;
    return matrix;
}

inline Matrix44 Blend(const Matrix44& from, const Matrix44& to, f32 weight) {
    return fn_7100078834(reinterpret_cast<const UnkKeyedEntry*>(&from), &to, weight);
}

// The angle of a direction above the ground, whichever side it points to.
inline f32 Elevation(const Vector3& direction) {
    return atan2f(direction.y, fabsf(direction.x));
}

bool fn_710099c184(UnkGrappleState_l97d168* state, UnkMoveData_l97d168* data) {
    UnkGrappleTurn_l99c184* self = reinterpret_cast<UnkGrappleTurn_l99c184*>(state);
    UnkMoveStep_l99c184* step = reinterpret_cast<UnkMoveStep_l99c184*>(data);
    if (!(self->time_left > 1.1920929e-07f))
        return false;

    UnkGrapplePoint_l99c184* point = self->hold->point;
    Vector3 place = point->vtable->vf_0x188(point);
    Vector3 direction = place - Translation(step->matrix);
    Matrix44 tilt = fn_710007966c(&g_unk_710164b370, Elevation(self->direction) - Elevation(direction));
    self->direction = direction;

    f32 time = self->time_left < step->dt ? self->time_left : step->dt;
    Matrix44 part = Blend(IdentityMatrix(), self->turn, time / self->turn_time);
    base::math::CopyMatrix(&step->rotation, fn_71000127c8(fn_71000127c8(step->rotation, tilt), part));
    self->time_left -= time;
    return true;
}
