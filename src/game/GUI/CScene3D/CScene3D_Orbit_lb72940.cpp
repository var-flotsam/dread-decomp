// GUI::CScene3D's unit (tools/tu_map.py): samples the scene's camera track, then sets the camera's
// height, its yaw towards the target, its distance and its field of view, refreshing after each change.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "base/tunable/CTunable.h"
#include "game/GUI/CModel3D.h"
#include "types.h"

#include <float.h>
#include <math.h>

struct UnkSampler_71001b46ec;
struct UnkModel3DRange_b47a3;

void fn_71001b46ec(UnkSampler_71001b46ec* self, u32 index, base::math::Vector3* position, base::math::Vector3* direction, f32* a,
                   f32* b, f32 t);
f32 fn_7100217e60(f32 f0, f32 f1);

struct UnkScene3DTrack_lb72940 {
    u8 pad_0x0[0x18];
    u8 sampler[1];  // 0x18: an UnkSampler_71001b46ec
};

struct UnkScene3D_lb72940;

struct UnkScene3DVtbl_lb72940 {
    void* pad_0x0[20];
    void (*refresh)(UnkScene3D_lb72940* self);  // 0xa0
};

struct UnkScene3D_lb72940 {
    UnkScene3DVtbl_lb72940* vtbl;
    u8 pad_0x8[0x17c];
    bool dirty;  // 0x184
    u8 pad_0x185[0x13f];
    f32 height;  // 0x2c4
    f32 yaw;     // 0x2c8
    u8 pad_0x2cc[0x8];
    f32 distance;  // 0x2d4
    u8 pad_0x2d8[0x38];
    f32 fov;  // 0x310
    u8 pad_0x314[0xafc];
    UnkScene3DTrack_lb72940* track;  // 0xe10
    u8 pad_0xe18[0x30];
    f32 time;  // 0xe48

    void MarkDirty() {
        if (!dirty) {
            dirty = true;
            vtbl->refresh(this);
        }
    }
    void SetHeight(f32 value) {
        height = value;
        MarkDirty();
    }
    void SetYaw(f32 value) {
        yaw = value;
        MarkDirty();
    }
    void SetDistance(f32 value) {
        distance = value;
        MarkDirty();
    }
    void SetFov(f32 value) {
        fov = value;
        MarkDirty();
    }
};
static_assert(__builtin_offsetof(UnkScene3D_lb72940, height) == 0x2c4, "");
static_assert(__builtin_offsetof(UnkScene3D_lb72940, fov) == 0x310, "");
static_assert(__builtin_offsetof(UnkScene3D_lb72940, track) == 0xe10, "");
static_assert(__builtin_offsetof(UnkScene3D_lb72940, time) == 0xe48, "");

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100b72940(UnkScene3D_lb72940* self) {
    f32 angle;
    f32 extra;
    base::math::Vector3 position(0.0f, 0.0f, 0.0f);
    base::math::Vector3 target(0.0f, 0.0f, 0.0f);
    fn_71001b46ec(reinterpret_cast<UnkSampler_71001b46ec*>(self->track->sampler), 0, &position, &target, &angle,
                  &extra, self->time);
    fn_71011f48b0(reinterpret_cast<UnkModel3DRange_b47a3*>(self), false, position.z);
    self->SetHeight(position.y);

    f32 dx = target.x - position.x;
    f32 dy = target.y - position.y;
    f32 dz = target.z - position.z;
    f32 distance = sqrtf(dx * dx + dy * dy + dz * dz);
    if (distance > FLT_EPSILON) {
        f32 inv = 1.0f / distance;
        f32 ny = dy * inv;
        f32 scale = fn_7100132fa0();
        f32 fov = fn_7100217e60(angle * 180.0f / 3.14159265358979323846, scale);
        self->SetYaw(atan2f(ny, -(dz * inv)));
        self->SetDistance(distance);
        self->SetFov(fov);
    }
}
