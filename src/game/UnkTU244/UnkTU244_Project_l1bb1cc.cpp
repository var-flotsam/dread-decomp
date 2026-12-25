// Unit 244: projects a position to viewport pixels through a view matrix and a projection: orthographic, with a
// scale taken from the eye along the direction to the target, or perspective, from the field of view and the
// viewport's aspect.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkMat4f.h"
#include "game/UnkTU178.h"
#include "game/UnkTU311.h"
#include "game/UnkTU54.h"
#include "types.h"

using base::math::Matrix44;
using base::math::Vector3;

base::math::Matrix44 MakeOrthoProjectionMatrixZeroToOne(f32 left, f32 right, f32 bottom, f32 top, f32 near, f32 far);
UnkMat4f MakePerspectiveFovMatrix(f32 fov, f32 aspect, f32 near_z, f32 far_z);
void fn_710015bef0(Matrix44* view, f32 value);

struct UnkCameraMatrix_l1bb1cc {
    u8 pad_0x0[0x20];
    f32 view[16];  // 0x20
    u8 pad_0x60[0x50];
    bool orthographic;  // 0xb0
};
static_assert(__builtin_offsetof(UnkCameraMatrix_l1bb1cc, orthographic) == 0xb0, "orthographic");

struct UnkCamera_l1bb1cc {
    u8 pad_0x0[0x80];
    f32 fov;  // 0x80, in degrees
    u8 pad_0x84[0x4];
    f32 far_dist;   // 0x88
    f32 near_dist;  // 0x8c
    u8 pad_0x90[0x4];
    f32 field_0x94;
    f32 field_0x98;
    u8 pad_0x9c[0xc];
    Vector3 eye;  // 0xa8
    u8 pad_0xb4[0x24];
    Vector3 target;  // 0xd8
    u8 pad_0xe4[0x170 - 0xe4];
    const UnkCameraMatrix_l1bb1cc* field_0x170;

    void GetClip(f32* far_out, f32* near_out) const {
        *far_out = far_dist;
        *near_out = near_dist;
    }
};
static_assert(__builtin_offsetof(UnkCamera_l1bb1cc, field_0x170) == 0x170, "layout");

struct UnkViewport_l1bb1cc {
    s32 x;
    s32 y;
    u32 width;
    u32 height;

    // The pixel of a point in clip space (y grows upwards there, downwards here).
    void ToPixel(const Vector3& clip, s32* out_x, s32* out_y) const {
        *out_x = x + (s32)((clip.x + 1.0f) * width * 0.5f);
        *out_y = y + (s32)((1.0f - clip.y) * height * 0.5f);
    }
};

// A matrix that starts as zero but for its last element.
struct UnkProjection_l1bb1cc {
    f32 m[16];

    UnkProjection_l1bb1cc() {
        for (u32 i = 0; i < 16; ++i)
            m[i] = 0.0f;
        m[15] = 1.0f;
    }
    void Set(const f32* other) {
        for (u32 i = 0; i < 16; ++i)
            m[i] = other[i];
    }
    const UnkMat4f* Get() const { return reinterpret_cast<const UnkMat4f*>(this); }
};

struct UnkView_l1bb1cc {
    UnkMat4f matrix;

    explicit UnkView_l1bb1cc(const f32* other) {
        f32* m = &matrix.m[0][0];
        for (u32 i = 0; i < 16; ++i)
            m[i] = other[i];
    }
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71001bb1cc(const UnkCamera_l1bb1cc* self, const UnkViewport_l1bb1cc* viewport, const Vector3* pos,
                   s32* out_x, s32* out_y) {
    if (self->field_0x170->orthographic) {
        Vector3 eye = self->eye;
        f32 x = self->target.x - eye.x;
        f32 y = self->target.y - eye.y;
        f32 z = self->target.z - eye.z;
        f32 inverse = 1.0f / (sqrtf(x * x + y * y + z * z) + 0.0001f);
        x *= inverse;
        y *= inverse;
        z *= inverse;
        f32 far_dist;
        f32 near_dist;
        self->GetClip(&far_dist, &near_dist);
        f32 width = viewport->width;
        f32 height = viewport->height;
        f32 scale = (-x * eye.x + -y * eye.y + -z * eye.z) * 0.0007f;
        scale = !(scale < 1.0f) ? scale : 1.0f;
        UnkProjection_l1bb1cc projection;
        projection.Set(MakeOrthoProjectionMatrixZeroToOne(width * -0.5f * scale, width * 0.5f * scale,
                                                          height * -0.5f * scale, height * 0.5f * scale, near_dist,
                                                          far_dist).m);
        UnkView_l1bb1cc view(self->field_0x170->view);
        Vector3 in_view = TransformPointByMatrixWithPerspectiveDivide(&view.matrix, pos);
        Vector3 clip = TransformPointByMatrixWithPerspectiveDivide(projection.Get(), &in_view);
        viewport->ToPixel(clip, out_x, out_y);
    } else {
        f32 aspect = (f32)viewport->width / (f32)viewport->height;
        f32 fov = fn_7100217ee0(self->fov, aspect);
        UnkMat4f projection =
            MakePerspectiveFovMatrix((f32)(fov * 3.141592653589793 / 180.0), aspect, 1.0f, 10000000.0f);
        fn_710015bf00(false, reinterpret_cast<UnkFlipState_b0151*>(&projection));
        UnkView_l1bb1cc view(self->field_0x170->view);
        fn_710015bef0(reinterpret_cast<Matrix44*>(&view.matrix), self->field_0x94 * self->field_0x98);
        Vector3 in_view = TransformPointByMatrixWithPerspectiveDivide(&view.matrix, pos);
        Vector3 clip = TransformPointByMatrixWithPerspectiveDivide(&projection, &in_view);
        viewport->ToPixel(clip, out_x, out_y);
    }
}
