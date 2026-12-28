// Unit 244: updates a camera view's projection terms from its field of view, when the flag at +0x27e
// is set, places the eye from the points at +0xe4 and +0xf0, turned and shifted; then fills the projection
// parameters.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "game/UnkTU244.h"
#include "game/UnkTU311.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

struct UnkVectors197;
struct UnkMatrixTarget197;
struct UnkOrthoParams_7100169494;
struct UnkProjectionTarget_7100169494;
struct UnkPerspective199;
struct UnkProjectionTarget199;
struct UnkCullView;

void fn_7100169338(const UnkVectors197* self, UnkMatrixTarget197* target);
void fn_7100169494(const UnkOrthoParams_7100169494* self, UnkProjectionTarget_7100169494* target);
void fn_7100169604(const UnkPerspective199* self, UnkProjectionTarget199* target);
void fn_71001b83f8(UnkCullView* self);

using base::math::Vector3;

#define DEG_TO_RAD(deg) ((deg) * 3.14159265358979323846 / 180.0)

struct UnkProjectionOut {
    u8 pad_0x0[0xa0];
    Vector3 eye;  // 0xa0
    u8 pad_0xac[0x4];
    bool ortho;  // 0xb0
};

struct UnkPerspectiveParams_l1ba374 {
    f32 fov;  // radians
    f32 field_0x4;
    u32 field_0x8;
    u32 field_0xc;
};

struct UnkOrthoParams_l1ba374 {
    f32 width;
    f32 height;
    u32 field_0x8;
    u32 field_0xc;
};

struct UnkCameraView {
    u8 pad_0x0[0x74];
    f32 field_0x74;
    f32 field_0x78;  // tangent of half of field_0x84 times field_0x98
    f32 field_0x7c;  // tangent of the half field of view
    f32 fov;         // 0x80, degrees
    f32 field_0x84;  // radians
    u32 field_0x88;
    u32 field_0x8c;
    u8 pad_0x90[0x4];
    f32 field_0x94;
    f32 field_0x98;
    f32 distance;  // 0x9c
    u32 width;     // 0xa0
    u32 height;    // 0xa4
    Vector3 eye;  // 0xa8
    Vector3 dir;  // 0xb4
    Vector3 up;   // 0xc0
    u8 pad_0xcc[0xc];
    Vector3 target;  // 0xd8
    Vector3 eye_local;     // 0xe4
    Vector3 target_local;  // 0xf0
    u8 pad_0xfc[0x4];
    f32 field_0x100;
    Vector3 offset;  // 0x104
    Vector3 angles;  // 0x110
    u8 pad_0x11c[0xc];
    Vector3 view_eye;     // 0x128
    Vector3 view_target;  // 0x134
    Vector3 view_up;      // 0x140
    UnkPerspectiveParams_l1ba374 perspective;  // 0x14c
    UnkOrthoParams_l1ba374 ortho;              // 0x15c
    u8 pad_0x16c[0x4];
    UnkProjectionOut* out;  // 0x170
    u8 pad_0x178[0xf0];
    f32 field_0x268;
    f32 field_0x26c;
    f32 field_0x270;
    f32 field_0x274;
    f32 field_0x278;
    bool field_0x27c;
    bool field_0x27d;
    bool field_0x27e;
};
static_assert(__builtin_offsetof(UnkCameraView, field_0x100) == 0x100, "UnkCameraView placeholder layout");
static_assert(__builtin_offsetof(UnkCameraView, out) == 0x170, "UnkCameraView placeholder layout");
static_assert(__builtin_offsetof(UnkCameraView, field_0x27e) == 0x27e, "UnkCameraView placeholder layout");

inline const UnkMat4f* AsMat4f(const base::math::Matrix44& m) { return reinterpret_cast<const UnkMat4f*>(&m); }

inline f32 AtLeastOne(f32 value) { return !(value < 1.0f) ? value : 1.0f; }

// Points the view along a vector: the length is the distance, the stored direction is normalised.
inline void AimAlong(UnkCameraView* self, const Vector3& along) {
    self->dir = along;
    self->distance = AtLeastOne(Length(along));
    f32 inv =
        1.0f / (sqrtf(self->dir.x * self->dir.x + self->dir.y * self->dir.y + self->dir.z * self->dir.z) + 0.0001f);
    f32 x = self->dir.x * inv;
    f32 y = self->dir.y * inv;
    f32 z = inv * self->dir.z;
    self->dir.x = x;
    self->dir.y = y;
    self->dir.z = z;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71001ba374(UnkXformTarget* view, f32) {
    auto* self = reinterpret_cast<UnkCameraView*>(view);
    self->field_0x27d = false;
    // The point looked at so far.
    Vector3 aim = self->eye + self->dir * self->distance;
    f32 product = self->field_0x94 * self->field_0x98;
    f32 fov = self->fov;

    f32 angle = (f32)DEG_TO_RAD(fov) * 0.5f + 0.0174532924f;
    self->field_0x268 = sinf(angle);
    f32 cosine = cosf(angle);
    f32 secant = 1.0f / cosine;
    self->field_0x26c = cosine;
    self->field_0x274 = cosine * cosine;
    self->field_0x270 = secant;
    self->field_0x278 = secant * self->field_0x268;

    f32 half = (f32)DEG_TO_RAD(fov * 0.5f);
    self->field_0x7c = sinf(half) / cosf(half);

    f32 rad = (f32)DEG_TO_RAD(fn_7100217ee0(self->fov, self->field_0x94));
    self->field_0x84 = rad;
    half = rad * 0.5f;
    half = self->field_0x98 * half;
    self->field_0x78 = sinf(half) / cosf(half);

    f32 angle_used;
    if (self->field_0x27e) {
        self->field_0x27d = true;
        base::math::Matrix44 rotation = fn_7100078fc8(self->angles);
        if (self->field_0x27c) {
            Vector3 eye = TransformPointByMatrixWithPerspectiveDivide(AsMat4f(rotation), &self->eye_local);
            self->eye = eye + self->offset;
            AimAlong(self, aim - eye);
        } else {
            Vector3 eye = TransformPointByMatrixWithPerspectiveDivide(AsMat4f(rotation), &self->eye_local);
            self->eye = eye + self->offset;
            Vector3 target = TransformPointByMatrixWithPerspectiveDivide(AsMat4f(rotation), &self->target_local);
            AimAlong(self, target - eye);
            aim = target + self->offset;
        }
        angle_used = self->field_0x100;
        self->field_0x74 = self->distance;
    } else {
        angle_used = self->field_0x84;
    }

    fn_71001b7eb4(reinterpret_cast<UnkLookAtView*>(self));

    self->target = self->eye + self->dir * self->distance;
    self->view_eye = self->eye;
    self->view_target = aim;
    self->view_up = self->up;
    self->perspective = {angle_used, product, self->field_0x8c, self->field_0x88};
    f32 scale = AtLeastOne(Dot(-self->dir, self->eye) * 0.0007f);
    self->ortho = {scale * (f32)self->width, scale * (f32)self->height, self->field_0x8c, self->field_0x88};
    self->out->eye = self->eye;

    fn_7100169338(reinterpret_cast<const UnkVectors197*>(&self->view_eye),
                  reinterpret_cast<UnkMatrixTarget197*>(self->out));
    if (self->out->ortho) {
        fn_7100169494(reinterpret_cast<const UnkOrthoParams_7100169494*>(&self->ortho),
                      reinterpret_cast<UnkProjectionTarget_7100169494*>(self->out));
    } else {
        fn_7100169604(reinterpret_cast<const UnkPerspective199*>(&self->perspective),
                      reinterpret_cast<UnkProjectionTarget199*>(self->out));
    }
    fn_71001b83f8(reinterpret_cast<UnkCullView*>(self));
}
