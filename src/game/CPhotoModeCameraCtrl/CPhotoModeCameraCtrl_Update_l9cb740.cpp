// CPhotoModeCameraCtrl unit (tools/tu_map.py unit 1490): the photo mode camera's update. It takes the view at +0xbc8
// when asked, moves the camera along its own axes by the frame's input, keeping it between two depths, then
// turns the direction with the two stick axes; a turn that leaves it more than 60 degrees off the depth axis, and
// further off than it was, is undone.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkMat4f.h"
#include "game/UnkTU0.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;

struct UnkPureFollowCameraCtrl;

struct UnkGfxFrameSource {
    u8 unk_0x0[0x2c];
    f32 field_0x2c;
    f32 field_0x30;
};

// The first two members of a CameraView, copied word by word (its CVector3D is copied in another way).
struct UnkCameraPose_l9cb740 {
    Vector3 position;
    Vector3 direction;
};

// Not the reflected CPhotoModeCameraCtrl: its views are CameraView, and its members from 0x1d8 on aren't described.
struct UnkPhotoModeCameraCtrl_l9cb740 {
    u8 pad_0x0[0x38];
    UnkCameraPose_l9cb740 view;  // 0x38
    u8 pad_0x50[0x68 - 0x50];
    UnkCameraPose_l9cb740 dest_view;  // 0x68
    u8 pad_0x80[0x94 - 0x80];
    f32 target_distance;  // 0x94
    u8 pad_0x98[0xbb0 - 0x98];
    bool button_0x200;     // 0xbb0
    bool button_0x100;     // 0xbb1
    bool button_0x200000;  // 0xbb2
    bool button_0x100000;  // 0xbb3
    f32 axis_0x400000;     // 0xbb4
    f32 axis_0x800000;     // 0xbb8
    f32 axis_0x1000000;    // 0xbbc
    f32 axis_0x2000000;    // 0xbc0
    bool pressed;          // 0xbc4
    UnkCameraPose_l9cb740 field_0xbc8;
};
static_assert(__builtin_offsetof(UnkPhotoModeCameraCtrl_l9cb740, field_0xbc8) == 0xbc8, "layout");

void fn_71010ede94(UnkPhotoModeCameraCtrl_l9cb740* self);
f32 fn_71010ee560(UnkPureFollowCameraCtrl* self);

inline CVector3D Plain_l9cb740(const Vector3& v) {
    return CVector3D{v.x, v.y, v.z};
}

// How far a direction points along the depth axis.
inline f32 Depth_l9cb740(const Vector3& v) {
    return fabsf(Dot(v, Vector3(0.0f, 0.0f, -1.0f)));
}

void fn_71009cb740(UnkPhotoModeCameraCtrl_l9cb740* self) {
    fn_71010ede94(self);
    if (self->pressed) {
        self->view.position = self->dest_view.position = self->field_0xbc8.position;
        self->view.direction = self->dest_view.direction = self->field_0xbc8.direction;
    }

    const f32 dt = g_unk_7101d47328->field_0x30 * 120.0f;
    f32 move;
    f32 rate;
    if (self->button_0x200) {
        move = dt * 3.0f;
        rate = dt * 5.0f;
    } else {
        move = self->button_0x100 ? dt * 0.5f : dt;
        rate = move;
    }
    const f32 low = dt * 2664.0f;
    const f32 high = dt * 24000.0f;
    const f32 scaled = move * 8000.0f;
    const f32 speed = scaled <= low ? low : scaled >= high ? high : scaled;

    Vector3 right = Cross(self->dest_view.direction, Vector3(0.0f, 1.0f, 0.0f));
    right = Normalized(right);
    const Vector3 up = Normalized(Cross(right, self->dest_view.direction));
    Vector3 step = Vector3(0.0f, 0.0f, 0.0f) + right * self->axis_0x400000;
    step = up * self->axis_0x800000 + step;
    if (self->button_0x200000)
        step = step - self->dest_view.direction;
    if (self->button_0x100000)
        step = step + self->dest_view.direction;

    const Vector3 way = Normalized(step);
    const Vector3 old_position = self->dest_view.position;
    self->dest_view.position = self->view.position + way * speed * 0.0025f;
    if (self->dest_view.position.z < 150.0f || self->dest_view.position.z > 5260.0f)
        self->dest_view.position = old_position;
    self->target_distance = fn_71010ee560(reinterpret_cast<UnkPureFollowCameraCtrl*>(self));

    Vector3 old = self->dest_view.direction;
    CVector3D direction = Plain_l9cb740(self->dest_view.direction);
    if (fabsf(self->axis_0x1000000) > 0.3f) {
        if (self->axis_0x1000000 > 0.0f)
            self->dest_view.direction = fn_710007a320(&self->dest_view.direction, rate * -0.0025f);
        else
            self->dest_view.direction = fn_710007a320(&self->dest_view.direction, rate * 0.0025f);
        const f32 before = Depth_l9cb740(Normalized(Vector3(old.x, 0.0f, old.z)));
        const f32 after =
            Depth_l9cb740(Normalized(Vector3(self->dest_view.direction.x, 0.0f, self->dest_view.direction.z)));
        if (after < 0.5f && after < before) {
            self->dest_view.direction = old;
        } else {
            old = self->dest_view.direction;
            direction = Plain_l9cb740(self->dest_view.direction);
        }
    }
    if (fabsf(self->axis_0x2000000) > 0.3f) {
        const Matrix44 turn = fn_710007966c(&right, rate * (self->axis_0x2000000 > 0.0f ? 0.0025f : -0.0025f));
        self->dest_view.direction = TransformPointByMatrixWithPerspectiveDivide(
            reinterpret_cast<const UnkMat4f*>(&turn), &self->dest_view.direction);
        const f32 before = Depth_l9cb740(Normalized(Vector3(0.0f, old.y, old.z)));
        const f32 after =
            Depth_l9cb740(Normalized(Vector3(0.0f, self->dest_view.direction.y, self->dest_view.direction.z)));
        if (after < 0.5f && after < before) {
            direction = Plain_l9cb740(old);
            self->dest_view.direction = old;
        } else {
            direction = Plain_l9cb740(self->dest_view.direction);
        }
    }
    self->dest_view.direction = self->dest_view.direction * base::math::InvLengthEps(direction);
}
