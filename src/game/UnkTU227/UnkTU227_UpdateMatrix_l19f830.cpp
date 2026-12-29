// build-flags: debug-info
// Unit 227: rebuilds an object's view-projection matrix from its position, direction, distance and angle ranges
// when it is marked dirty, and returns it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkMat4f.h"
#include "game/UnkTU54.h"
#include "types.h"

struct UnkVec3_197 {
    f32 x, y, z;
};

struct UnkMatrix44_197 {
    f32 m[16];

    UnkMatrix44_197& operator=(const UnkMatrix44_197& other) {
        for (u32 i = 0; i < 16; ++i)
            m[i] = other.m[i];
        return *this;
    }
};

struct UnkFlipState_b0151;

UnkMatrix44_197 fn_71000797b4(const UnkVec3_197* a, const UnkVec3_197* b, const UnkVec3_197* c);
UnkMat4f MakePerspectiveFovMatrix(f32 fov, f32 aspect, f32 near_z, f32 far_z);
using base::math::Matrix44;
void fn_710015bef0(Matrix44* m, f32 scale);
void fn_710015bf00(bool keep, UnkFlipState_b0151* state);

using base::math::Vector3;

// The matrix as this unit handles it: copied one element at a time.
struct UnkCameraMatrix_l19f830 : base::math::Matrix44 {
    UnkCameraMatrix_l19f830() {}
    UnkCameraMatrix_l19f830(const UnkCameraMatrix_l19f830& other) { base::math::CopyMatrix(this, other); }
    UnkCameraMatrix_l19f830& operator=(const base::math::Matrix44& other) {
        base::math::CopyMatrix(this, other);
        return *this;
    }
};

struct UnkProjector_l19f830 {
    u8 pad_0x0[0x24];
    Vector3 position;   // 0x24
    Vector3 direction;  // 0x30
    u8 pad_0x3c[0x40];
    f32 rangeMin;  // 0x7c
    f32 rangeMax;  // 0x80
    f32 angleMin;  // 0x84
    f32 angleMax;  // 0x88
    u8 pad_0x8c[0xec];
    UnkCameraMatrix_l19f830 matrix;  // 0x178
    u8 dirty;                        // 0x1b8
};
static_assert(__builtin_offsetof(UnkProjector_l19f830, rangeMin) == 0x7c, "layout");
static_assert(__builtin_offsetof(UnkProjector_l19f830, matrix) == 0x178, "layout");
static_assert(__builtin_offsetof(UnkProjector_l19f830, dirty) == 0x1b8, "layout");

static inline f32 AboveMin(f32 low, f32 high) {
    return low < high ? high : low + 0.001f;
}

static inline const UnkVec3_197* Raw(const Vector3& v) {
    return reinterpret_cast<const UnkVec3_197*>(&v);
}

base::math::Matrix44* fn_710019f830(UnkProjector_l19f830* self) {
    if (self->dirty) {
        const f32 fov = AboveMin(self->angleMin, self->angleMax) * 0.017453292f;
        f32 distance = AboveMin(self->rangeMin, self->rangeMax);
        if (distance < 1.0f)
            distance = 50000.0f;
        const Vector3 eye = self->position;
        const Vector3 target(distance * self->direction.x + eye.x, distance * self->direction.y + eye.y,
                             distance * self->direction.z + eye.z);
        UnkCameraMatrix_l19f830 view;
        UnkCameraMatrix_l19f830 projection;
        view = reinterpret_cast<const base::math::Matrix44&>(
            static_cast<const UnkMatrix44_197&>(fn_71000797b4(Raw(eye), Raw(target), Raw(Vector3(0.0f, 1.0f, 0.0f)))));
        projection = reinterpret_cast<const base::math::Matrix44&>(
            static_cast<const UnkMat4f&>(MakePerspectiveFovMatrix(fov, 1.0f, 1.0f, distance)));

        UnkCameraMatrix_l19f830 clipView = view;
        UnkCameraMatrix_l19f830 clipProjection = projection;
        fn_710015bef0(&clipView, 1.0f);
        fn_710015bf00(false, reinterpret_cast<UnkFlipState_b0151*>(&clipProjection));
        self->matrix = fn_71000127c8(clipProjection, clipView);
        fn_7100077bbc(reinterpret_cast<UnkMat4f*>(&self->matrix));
        self->dirty = 0;
    }
    return &self->matrix;
}
