// Unit 244: takes a point on a screen back into the world: the point goes through the inverses of a camera's
// projection (orthographic or perspective) and view.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkMat4f.h"
#include "game/UnkTU311.h"
#include "game/UnkTU54.h"
#include "types.h"

using base::math::Matrix44;
using base::math::Vector3;

struct UnkCamera_ovb0014;
struct UnkScreenInfo_ovb0014;

struct UnkVec3_197;
struct UnkMatrix44_197 {
    f32 m[16];

    UnkMatrix44_197& operator=(const UnkMatrix44_197& other) {
        for (u32 i = 0; i < 16; ++i)
            m[i] = other.m[i];
        return *this;
    }
};
UnkMatrix44_197 fn_71000797b4(const UnkVec3_197* a, const UnkVec3_197* b, const UnkVec3_197* c);

base::math::Matrix44 MakeOrthoProjectionMatrixZeroToOne(f32 left, f32 right, f32 bottom, f32 top, f32 near, f32 far);
UnkMat4f MakePerspectiveFovMatrix(f32 fov, f32 aspect, f32 near_z, f32 far_z);

struct UnkViewMode_l1bad24 {
    u8 pad_0x0[0xb0];
    bool orthographic;  // 0xb0
};

struct UnkCamera_l1bad24 {
    u8 pad_0x0[0x80];
    f32 fov;  // 0x80, in degrees
    u8 pad_0x84[4];
    f32 far_dist;   // 0x88
    f32 near_dist;  // 0x8c
    u8 pad_0x90[4];
    f32 aspect;  // 0x94
    u8 pad_0x98[0x10];
    Vector3 eye;  // 0xa8
    u8 pad_0xb4[0xc];
    Vector3 up;  // 0xc0
    u8 pad_0xcc[0xc];
    Vector3 target;  // 0xd8
    u8 pad_0xe4[0x170 - 0xe4];
    const UnkViewMode_l1bad24* mode;  // 0x170

    void GetClip(f32* far_out, f32* near_out) const {
        *far_out = far_dist;
        *near_out = near_dist;
    }
};
static_assert(__builtin_offsetof(UnkCamera_l1bad24, mode) == 0x170, "mode");

// The part of the screen a point is on.
struct UnkScreenRect_l1bad24 {
    u32 x;
    u32 y;
    u32 width;
    u32 height;
};

// A matrix that starts as zero but for its last element.
struct UnkProjection_l1bad24 {
    f32 m[16];

    UnkProjection_l1bad24() {
        for (u32 i = 0; i < 16; ++i)
            m[i] = 0.0f;
        m[15] = 1.0f;
    }
    void Set(const f32* other) {
        for (u32 i = 0; i < 16; ++i)
            m[i] = other[i];
    }
    const Matrix44* Get() const { return reinterpret_cast<const Matrix44*>(this); }
};

inline UnkMatrix44_197 LookAt_l1bad24(const Vector3& eye, const Vector3& target, const Vector3& up) {
    return fn_71000797b4(reinterpret_cast<const UnkVec3_197*>(&eye), reinterpret_cast<const UnkVec3_197*>(&target),
                         reinterpret_cast<const UnkVec3_197*>(&up));
}

// The matrix product (fn_71000127c8), returned as the type the point transform takes.
using UnkMatrixProductFn_l1bad24 = UnkMat4f (*)(const Matrix44&, const Matrix44&);

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71001bad24(UnkCamera_ovb0014* view_camera, const base::math::Vector3* screen,
                   const UnkScreenInfo_ovb0014* info, base::math::Vector3* out) {
    auto* camera = reinterpret_cast<const UnkCamera_l1bad24*>(view_camera);
    auto* rect = reinterpret_cast<const UnkScreenRect_l1bad24*>(info);

    Vector3 up;
    Vector3 eye = camera->eye;
    f32 x = camera->target.x - eye.x;
    f32 y = camera->target.y - eye.y;
    f32 z = camera->target.z - eye.z;
    f32 inverse = 1.0f / (sqrtf(x * x + y * y + z * z) + 0.0001f);
    x *= inverse;
    y *= inverse;
    z *= inverse;
    up = camera->up;
    f32 far_dist;
    f32 near_dist;
    camera->GetClip(&far_dist, &near_dist);
    f32 width = rect->width;
    f32 height = rect->height;

    if (camera->mode->orthographic) {
        // The farther the eye, the wider the view.
        f32 scale = (-x * eye.x + -y * eye.y + -z * eye.z) * 0.0007f;
        scale = !(scale < 1.0f) ? scale : 1.0f;
        UnkProjection_l1bad24 projection;
        f32 left = width * -0.5f;
        f32 right = width * 0.5f;
        f32 bottom = height * -0.5f;
        f32 top = height * 0.5f;
        projection.Set(MakeOrthoProjectionMatrixZeroToOne(left * scale, right * scale, bottom * scale, top * scale,
                                                          near_dist, far_dist).m);
        UnkMatrix44_197 view = LookAt_l1bad24(eye, Vector3(x + eye.x, y + eye.y, z + eye.z), up);
        Matrix44 from_projection = fn_7100078314(projection.Get());
        Matrix44 from_view = fn_7100078314(reinterpret_cast<const Matrix44*>(&view));

        *out = *screen;
        out->x -= rect->x;
        out->y -= rect->y;
        out->x = out->x * 2.0f / width - 1.0f;
        out->y = out->y * -2.0f / height + 1.0f;
        *out = TransformPointByMatrixWithPerspectiveDivide(
            &static_cast<const UnkMat4f&>(
                reinterpret_cast<UnkMatrixProductFn_l1bad24>(fn_71000127c8)(from_view, from_projection)),
            out);
    } else {
        f32 aspect = camera->aspect;
        f32 fov = fn_7100217ee0(camera->fov, aspect);
        *out = *screen;
        fov *= 0.017453292f;
        UnkProjection_l1bad24 projection;
        out->x -= rect->x;
        out->y -= rect->y;
        f32 shape = (f32)rect->width / (f32)rect->height;
        projection.Set(
            MakePerspectiveFovMatrix(fov, aspect * (camera->aspect / shape), near_dist, far_dist).m[0]);
        // Turned a quarter, and depth from 1 to -1.
        f32 across = projection.m[0];
        projection.m[0] = projection.m[5];
        projection.m[5] = across;
        projection.m[10] = 1.0f - projection.m[10] * 2.0f;
        projection.m[11] = projection.m[14] * -2.0f;
        projection.m[14] = -1.0f;
        UnkMatrix44_197 view = LookAt_l1bad24(eye, Vector3(x + eye.x, y + eye.y, z + eye.z), up);
        view = reinterpret_cast<const UnkMatrix44_197&>(static_cast<const Matrix44&>(
            fn_71000127c8(fn_7100079138(1.0f / aspect, aspect, 1.0f), reinterpret_cast<const Matrix44&>(view))));
        Matrix44 from_projection = fn_7100078314(projection.Get());
        Matrix44 from_view = fn_7100078314(reinterpret_cast<const Matrix44*>(&view));

        out->x = out->x * 2.0f / width - 1.0f;
        out->y = out->y * -2.0f / height + 1.0f;
        *out = TransformPointByMatrixWithPerspectiveDivide(
            &static_cast<const UnkMat4f&>(
                reinterpret_cast<UnkMatrixProductFn_l1bad24>(fn_71000127c8)(from_view, from_projection)),
            out);
    }
}
