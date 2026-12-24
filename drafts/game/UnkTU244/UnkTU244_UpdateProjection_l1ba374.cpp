// Unit 244: updates a camera view's projection terms from its field of view, places the eye from its
// attachment when attached, then fills the projection parameters and recomputes the frustum.
// Inferred names, layouts and comments are unchecked unless marked.
#include <math.h>

#include "game/UnkTU244.h"
#include "game/UnkTU311.h"
#include "game/UnkTU54.h"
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

#define DEG_TO_RAD(deg) ((deg) * 3.14159265358979323846 / 180.0)

struct UnkProjectionOut {
    u8 pad_0x0[0xa0];
    base::math::Vector3 eye;  // 0xa0
    u8 pad_0xac[0x4];
    bool ortho;  // 0xb0
};

struct UnkCameraView {
    u8 pad_0x0[0x74];
    f32 field_0x74;
    f32 field_0x78;  // tangent of the half vertical angle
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
    base::math::Vector3 eye;  // 0xa8
    base::math::Vector3 dir;  // 0xb4
    base::math::Vector3 up;   // 0xc0
    u8 pad_0xcc[0xc];
    base::math::Vector3 target;  // 0xd8
    base::math::Vector3 eye_local;     // 0xe4
    base::math::Vector3 target_local;  // 0xf0
    u8 pad_0xfc[0x4];
    f32 field_0x100;
    base::math::Vector3 offset;  // 0x104
    base::math::Vector3 angles;  // 0x110
    u8 pad_0x11c[0xc];
    base::math::Vector3 view_eye;     // 0x128
    base::math::Vector3 view_target;  // 0x134
    base::math::Vector3 view_up;      // 0x140
    f32 field_0x14c;
    f32 field_0x150;
    u32 field_0x154;
    u32 field_0x158;
    f32 field_0x15c;
    f32 field_0x160;
    u32 field_0x164;
    u32 field_0x168;
    u8 pad_0x16c[0x4];
    UnkProjectionOut* out;  // 0x170
    u8 pad_0x178[0xf0];
    f32 field_0x268;
    f32 field_0x26c;
    f32 field_0x270;
    f32 field_0x274;
    f32 field_0x278;
    bool attached_aim;  // 0x27c
    bool field_0x27d;
    bool attached;  // 0x27e
};
static_assert(__builtin_offsetof(UnkCameraView, field_0x100) == 0x100, "UnkCameraView placeholder layout");
static_assert(__builtin_offsetof(UnkCameraView, out) == 0x170, "UnkCameraView placeholder layout");
static_assert(__builtin_offsetof(UnkCameraView, attached) == 0x27e, "UnkCameraView placeholder layout");

// Points the view along (dx, dy, dz): the length is the distance, the stored direction is normalised.
inline void AimAlong(UnkCameraView* self, f32 dx, f32 dy, f32 dz) {
    self->dir.x = dx;
    self->dir.y = dy;
    self->dir.z = dz;
    self->distance = fmaxf(sqrtf(dx * dx + dy * dy + dz * dz), 1.0f);
    f32 inv =
        1.0f / (sqrtf(self->dir.x * self->dir.x + self->dir.y * self->dir.y + self->dir.z * self->dir.z) + 0.0001f);
    f32 x = self->dir.x * inv;
    f32 y = self->dir.y * inv;
    f32 z = inv * self->dir.z;
    self->dir.x = x;
    self->dir.y = y;
    self->dir.z = z;
}

void fn_71001ba374(UnkCameraView* self) {
    f32 d = self->distance;
    // The point looked at so far.
    base::math::Vector3 aim(d * self->dir.x + self->eye.x, d * self->dir.y + self->eye.y,
                            d * self->dir.z + self->eye.z);
    f32 fov = self->fov;
    f32 product = self->field_0x94 * self->field_0x98;
    self->field_0x27d = false;

    f32 angle = (f32)DEG_TO_RAD(fov) * 0.5f + 0.0174532924f;
    self->field_0x268 = sinf(angle);
    f32 c = cosf(angle);
    self->field_0x26c = c;
    self->field_0x274 = c * c;
    self->field_0x270 = 1.0f / c;
    self->field_0x278 = self->field_0x270 * self->field_0x268;

    f32 half = (f32)DEG_TO_RAD(fov * 0.5f);
    self->field_0x7c = sinf(half) / cosf(half);

    f32 rad = (f32)DEG_TO_RAD(fn_7100217ee0(self->fov, self->field_0x94));
    f32 vhalf = self->field_0x98 * (rad * 0.5f);
    self->field_0x84 = rad;
    self->field_0x78 = sinf(vhalf) / cosf(vhalf);

    f32 near_value;
    if (self->attached) {
        self->field_0x27d = true;
        base::math::Matrix44 rotation = fn_7100078fc8(self->angles);
        if (self->attached_aim) {
            base::math::Vector3 p =
                TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&rotation), &self->eye_local);
            self->eye.x = p.x + self->offset.x;
            self->eye.y = p.y + self->offset.y;
            self->eye.z = p.z + self->offset.z;
            AimAlong(self, aim.x - p.x, aim.y - p.y, aim.z - p.z);
        } else {
            base::math::Vector3 p =
                TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&rotation), &self->eye_local);
            self->eye.x = p.x + self->offset.x;
            self->eye.y = p.y + self->offset.y;
            self->eye.z = p.z + self->offset.z;
            base::math::Vector3 q = TransformPointByMatrixWithPerspectiveDivide(
                reinterpret_cast<const UnkMat4f*>(&rotation), &self->target_local);
            AimAlong(self, q.x - p.x, q.y - p.y, q.z - p.z);
            aim = base::math::Vector3(q.x + self->offset.x, q.y + self->offset.y, q.z + self->offset.z);
        }
        near_value = self->field_0x100;
        self->field_0x74 = self->distance;
    } else {
        near_value = self->field_0x84;
    }

    fn_71001b7eb4(reinterpret_cast<UnkLookAtView*>(self));

    self->view_target = aim;
    self->view_up = self->up;
    self->field_0x158 = self->field_0x88;
    self->target.x = self->distance * self->dir.x + self->eye.x;
    self->target.y = self->distance * self->dir.y + self->eye.y;
    self->field_0x168 = self->field_0x88;
    f32 scale = fmaxf((-self->dir.y * self->eye.y - self->dir.x * self->eye.x - self->dir.z * self->eye.z) * 0.0007f, 1.0f);
    self->field_0x15c = scale * (f32)self->width;
    self->target.z = self->distance * self->dir.z + self->eye.z;
    self->view_eye = self->eye;
    self->field_0x154 = self->field_0x8c;
    self->field_0x150 = product;
    self->field_0x14c = near_value;
    self->field_0x164 = self->field_0x8c;
    self->field_0x160 = scale * (f32)self->height;
    self->out->eye = self->eye;

    fn_7100169338(reinterpret_cast<const UnkVectors197*>(&self->view_eye),
                  reinterpret_cast<UnkMatrixTarget197*>(self->out));
    if (self->out->ortho) {
        fn_7100169494(reinterpret_cast<const UnkOrthoParams_7100169494*>(&self->field_0x15c),
                      reinterpret_cast<UnkProjectionTarget_7100169494*>(self->out));
    } else {
        fn_7100169604(reinterpret_cast<const UnkPerspective199*>(&self->field_0x14c),
                      reinterpret_cast<UnkProjectionTarget199*>(self->out));
    }
    fn_71001b83f8(reinterpret_cast<UnkCullView*>(self));
}
