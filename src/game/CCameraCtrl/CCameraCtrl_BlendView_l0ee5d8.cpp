// CCameraCtrl unit (tools/tu_map.py unit 2693): moves the camera's view towards the one it is headed for by `t`
// (straight to it for a negative `t`), keeping its two directions unit length.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/CameraView.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Vector3;

struct UnkCameraBlend_l0ee5d8 {
    u8 pad_0x0[0x38];
    CameraView view;       // 0x38
    CameraView dest_view;  // 0x68
};

static inline Vector3* AsVector3(CVector3D* v) {
    return reinterpret_cast<Vector3*>(v);
}
static inline const Vector3* AsVector3(const CVector3D* v) {
    return reinterpret_cast<const Vector3*>(v);
}

// `a` moved towards `b` by `t`, or `b` itself once `t` reaches 1.
static inline f32 Lerp(f32 a, f32 b, f32 t) {
    if (t >= 1.0f)
        return b;
    return (1.0f - t) * a + b * t;
}

static inline Vector3 Lerp(const Vector3* a, const Vector3* b, f32 t) {
    if (t >= 1.0f)
        return *b;
    f32 u = 1.0f - t;
    f32 ax = u * a->x, ay = u * a->y, az = u * a->z;
    f32 bx = t * b->x, by = t * b->y, bz = t * b->z;
    return Vector3(ax + bx, ay + by, az + bz);
}

// `v` scaled to unit length (a zero vector stays zero).
static inline Vector3 Normalized(const Vector3& v) {
    f32 inv = 1.0f / (sqrtf(v.x * v.x + v.y * v.y + v.z * v.z) + 0.0001f);
    return Vector3(v.x * inv, v.y * inv, v.z * inv);
}

void fn_71010ee5d8(UnkCameraBlend_l0ee5d8* self, f32 t) {
    if (t < 0.0f) {
        self->view.position = self->dest_view.position;
        self->view.direction = self->dest_view.direction;
        self->view.up = self->dest_view.up;
        self->view.fov = self->dest_view.fov;
        self->view.roll = self->dest_view.roll;
        self->view.target_distance = self->dest_view.target_distance;
        return;
    }
    CVector3D& position = self->view.position;
    const CVector3D& dest = self->dest_view.position;
    // The position snaps to its target once it is close enough.
    if (fabsf(position.x - dest.x) < 0.0001f && fabsf(position.y - dest.y) < 0.0001f &&
        fabsf(position.z - dest.z) < 0.0001f) {
        position.x = dest.x;
        position.y = dest.y;
        position.z = dest.z;
    } else {
        *AsVector3(&position) = Lerp(AsVector3(&position), AsVector3(&dest), t);
    }
    Vector3* direction = AsVector3(&self->view.direction);
    *direction = Normalized(Lerp(direction, AsVector3(&self->dest_view.direction), t));
    Vector3* up = AsVector3(&self->view.up);
    *up = Normalized(Lerp(up, AsVector3(&self->dest_view.up), t));
    self->view.fov = Lerp(self->view.fov, self->dest_view.fov, t);
    self->view.roll = Lerp(self->view.roll, self->dest_view.roll, t);
    self->view.target_distance = Lerp(self->view.target_distance, self->dest_view.target_distance, t);
}
