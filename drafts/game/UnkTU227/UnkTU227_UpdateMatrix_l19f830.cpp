// UnkTU227: rebuilds an object's view-projection matrix (+0x178) from its position, direction,
// distance and angle ranges when it is marked dirty. Names and layouts are placeholders.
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

UnkMatrix44_197 fn_71000797b4(const UnkVec3_197* a, const UnkVec3_197* b, const UnkVec3_197* c);
UnkMat4f MakePerspectiveFovMatrix(f32 fov, f32 aspect, f32 near_z, f32 far_z);
void fn_710015bef0(base::math::Matrix44* m, f32 scale);
struct UnkFlipState_b0151;
void fn_710015bf00(bool keep, UnkFlipState_b0151* state);

struct UnkProjector_19f830 {
    u8 pad_0x0[0x24];
    base::math::Vector3 position;
    base::math::Vector3 direction;
    u8 pad_0x3c[0x40];
    f32 range_min;
    f32 range_max;
    f32 angle_min;
    f32 angle_max;
    u8 pad_0x8c[0xec];
    base::math::Matrix44 matrix;
    u8 dirty;
};

static_assert(__builtin_offsetof(UnkProjector_19f830, range_min) == 0x7c);
static_assert(__builtin_offsetof(UnkProjector_19f830, matrix) == 0x178);
static_assert(__builtin_offsetof(UnkProjector_19f830, dirty) == 0x1b8);

static inline f32 AboveMin(const f32& low, const f32& high) {
    return low < high ? high : low + 0.001f;
}

static inline base::math::Matrix44 LookAt(const base::math::Vector3& eye, const base::math::Vector3& target,
                                          const base::math::Vector3& up) {
    const UnkMatrix44_197 result =
        fn_71000797b4(reinterpret_cast<const UnkVec3_197*>(&eye), reinterpret_cast<const UnkVec3_197*>(&target),
                      reinterpret_cast<const UnkVec3_197*>(&up));
    return reinterpret_cast<const base::math::Matrix44&>(result);
}

static inline base::math::Matrix44 Perspective(f32 fov, f32 aspect, f32 near_z, f32 far_z) {
    const UnkMat4f result = MakePerspectiveFovMatrix(fov, aspect, near_z, far_z);
    return reinterpret_cast<const base::math::Matrix44&>(result);
}

base::math::Matrix44* fn_710019f830(UnkProjector_19f830* self) {
    if (self->dirty) {
        const base::math::Vector3 eye = self->position;
        const f32 angle = AboveMin(self->angle_min, self->angle_max);
        f32 distance = AboveMin(self->range_min, self->range_max);
        if (distance < 1.0f)
            distance = 50000.0f;
        const base::math::Vector3 target(distance * self->direction.x + eye.x, distance * self->direction.y + eye.y,
                                         distance * self->direction.z + eye.z);
        base::math::Matrix44 view = LookAt(eye, target, base::math::Vector3(0.0f, 1.0f, 0.0f));
        base::math::Matrix44 projection = Perspective(angle * 0.017453292f, 1.0f, 1.0f, distance);
        fn_710015bef0(&view, 1.0f);
        fn_710015bf00(false, reinterpret_cast<UnkFlipState_b0151*>(&projection));
        base::math::CopyMatrix(&self->matrix, fn_71000127c8(projection, view));
        fn_7100077bbc(reinterpret_cast<UnkMat4f*>(&self->matrix));
        self->dirty = 0;
    }
    return &self->matrix;
}
