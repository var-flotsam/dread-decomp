// CAnimatedCameraCtrl's unit (tools/tu_map.py unit 2692): near the animation's end, moves the view the controller
// heads for from the animation's to the one of the camera that takes over, by the blend's easing.
// Inferred names, layouts and comments are unchecked unless marked.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/IsNear.h"
#include "base/math/Vector3.h"
#include "game/CCameraCtrl.h"
#include "game/CInputComponent.h"
#include "game/CameraView.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2730.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Vector3;

struct UnkCameraList_b45a3;
void fn_71010e380c(UnkCameraList_b45a3* self, bool value);
u64 fn_71010e383c(char* p0);
f32 fn_7100076800(f32 t);
f32 fn_7100076840(f32 t);
f32 fn_7100076880(f32 t);
f32 fn_71000768a0(f32 t);

static const f32 kHalfPi = 1.5707964f;

static inline Vector3& AsVector3(CVector3D& v) { return reinterpret_cast<Vector3&>(v); }
static inline const Vector3& AsVector3(const CVector3D& v) { return reinterpret_cast<const Vector3&>(v); }

struct UnkPlayer_l0e9c24 {
    u8 pad_0x0[0x1d8];
    UnkInputComponent* input;  // 0x1d8
};

struct UnkCamAnimation_l0e9c24 {
    u8 pad_0x0[0xdc];
    f32 end;  // 0xdc
};

// The camera controller that takes over.
struct UnkNextCamera_l0e9c24 {
    u8 pad_0x0[0x38];
    CameraView view;  // 0x38
};

// The counted weak link to the camera component.
struct UnkCamSource_l0e9c24 {
    u8 pad_0x0[0x10];
    char* target;  // 0x10
};

// How the blend's progress is eased.
enum UnkBlendEasing_l0e9c24 : u32 {
    kEasingParabolas = 0,
    kEasingNone = 1,
    kEasing2 = 2,
    kEasing3 = 3,
    kEasing4 = 4,
    kEasing5 = 5,
};

struct UnkAnimCamUpdate_l0e9324 {
    u8 pad_0x0[0x38];
    CameraView view;       // 0x38
    CameraView dest_view;  // 0x68
    u8 pad_0x98[0x18];
    UnkCamSource_l0e9c24* source;  // 0xb0
    u8 pad_0xb8[0x1f0];
    UnkCamAnimation_l0e9c24* animation;  // 0x2a8
    u8 pad_0x2b0[0x14];
    f32 time;  // 0x2c4
    u8 pad_0x2c8[0x4];
    f32 blend_time;  // 0x2cc
    bool from_saved_view;  // 0x2d0: blends from the view saved as the blend starts, not from the latest one
    u8 pad_0x2d1[0x7];
    UnkBlendEasing_l0e9c24 easing;  // 0x2d8
    u8 pad_0x2dc[0x1c4];
    f32 stop_time;  // 0x4a0: -1 for none
    u8 pad_0x4a4[0x1];
    bool field_0x4a5;
    u8 pad_0x4a6[0x72];
    bool has_from_view;  // 0x518
    u8 pad_0x519[0x3];
    CVector3D from_position;  // 0x51c: a view's members, as those below
    CVector3D from_direction;  // 0x528
    CVector3D from_up;  // 0x534
    f32 from_fov;  // 0x540
    f32 from_roll;  // 0x544
    f32 from_target_distance;  // 0x548
    bool field_0x54c;
    u8 pad_0x54d[0x3];
    CVector3D to_position;  // 0x550
    CVector3D to_direction;  // 0x55c
    CVector3D to_up;  // 0x568
    f32 to_fov;  // 0x574
    f32 to_roll;  // 0x578
    f32 to_target_distance;  // 0x57c
    u8 pad_0x580[0xd8];
    bool field_0x658;

    char* CameraComponent() const { return source ? source->target : nullptr; }

    // Keeps the view shown now to blend from.
    void SaveFromView() {
        has_from_view = true;
        AsVector3(from_position) = AsVector3(view.position);
        AsVector3(from_direction) = AsVector3(view.direction);
        AsVector3(from_up) = AsVector3(view.up);
        from_fov = view.fov;
        from_roll = view.roll;
        from_target_distance = view.target_distance;
    }
    void SetToView(Vector3 position, Vector3 direction, Vector3 up, f32 fov, f32 roll, f32 target_distance) {
        AsVector3(to_position) = position;
        AsVector3(to_direction) = direction;
        AsVector3(to_up) = up;
        to_fov = fov;
        to_roll = roll;
        to_target_distance = target_distance;
    }
};
static_assert(__builtin_offsetof(UnkAnimCamUpdate_l0e9324, animation) == 0x2a8, "layout");
static_assert(__builtin_offsetof(UnkAnimCamUpdate_l0e9324, stop_time) == 0x4a0, "layout");
static_assert(__builtin_offsetof(UnkAnimCamUpdate_l0e9324, to_position) == 0x550, "layout");
static_assert(__builtin_offsetof(UnkAnimCamUpdate_l0e9324, field_0x658) == 0x658, "layout");

// `a` moved towards `b` along a quarter of a sine by `t`.
static inline f32 SineLerp(f32 a, f32 b, f32 t) {
    if (t >= 1.0f)
        return b;
    if (t < 0.0f)
        return a;
    return a * (1.0f - sinf(t * kHalfPi)) + b * sinf(t * kHalfPi);
}

static inline Vector3 SineLerp(const Vector3& a, const Vector3& b, f32 t) {
    if (t >= 1.0f)
        return b;
    const f32 rest = 1.0f - sinf(t * kHalfPi);
    const f32 ax = a.x * rest, ay = a.y * rest, az = a.z * rest;
    const f32 part = sinf(t * kHalfPi);
    const f32 bx = b.x * part, by = b.y * part, bz = b.z * part;
    return Vector3(ax + bx, ay + by, az + bz);
}

// Two parabolas that meet at one half.
static inline f32 EaseParabolas(f32 t) {
    if (t < 0.5f)
        return 2.0f * t * t;
    return 4.0f * t + -2.0f * t * t - 1.0f;
}

// The camera controller of the component's target, if it has one.
static inline const UnkNextCamera_l0e9c24* NextCamera(const UnkAnimCamUpdate_l0e9324* self) {
    if (self->source)
        return reinterpret_cast<const UnkNextCamera_l0e9c24*>(fn_71010e383c(self->source->target));
    return reinterpret_cast<const UnkNextCamera_l0e9c24*>(fn_71010e383c(nullptr));
}

static inline bool IsPlayerActive() {
    auto* player = reinterpret_cast<UnkPlayer_l0e9c24*>(fn_7100dec788(g_unk_7101d47310));
    return player && player->input && fn_710087238c(player->input);
}

void fn_71010e9c24(UnkAnimCamUpdate_l0e9324* self) {
    const bool eased = IsPlayerActive() || fn_7101196fd8(g_unk_7101d47330);

    if (self->from_saved_view && !self->has_from_view)
        self->SaveFromView();
    if (!self->field_0x54c) {
        if (self->field_0x4a5)
            fn_71010e380c(reinterpret_cast<UnkCameraList_b45a3*>(self->CameraComponent()), true);
        if (!self->field_0x658) {
            fn_71010ee8bc(reinterpret_cast<UnkCamCtrl_l0ee8bc*>(self), -1.0f);
            if (!fn_7101196fd8(g_unk_7101d47330))
                self->field_0x658 = true;
        }
        if (const UnkNextCamera_l0e9c24* next = NextCamera(self)) {
            const CameraView& view = next->view;
            self->SetToView(AsVector3(view.position), AsVector3(view.direction), AsVector3(view.up), view.fov, view.roll,
                            view.target_distance);
        }
    }

    f32 t = 0.0f;
    const f32 end = self->animation ? self->animation->end : 0.0f;
    const f32 blend = self->blend_time;
    if (!IsNear(blend, 0.0f) && blend > 0.0f) {
        const f32 stop = self->stop_time;
        const f32 limit = stop != -1.0f && stop < end ? stop : end;
        t = 1.0f - (limit - self->time) / blend;
    }
    if (eased) {
        switch (self->easing) {
        case kEasingParabolas:
            t = EaseParabolas(t);
            break;
        case kEasing3:
            t = fn_71000768a0(t);
            break;
        case kEasing2:
            t = fn_7100076800(t);
            break;
        case kEasing4:
            t = fn_7100076880(t);
            break;
        case kEasing5:
            t = fn_7100076840(t);
            break;
        case kEasingNone:
            break;
        }
    }
    if (self->from_saved_view) {
        AsVector3(self->dest_view.position) =
            SineLerp(AsVector3(self->from_position), AsVector3(self->to_position), t);
        AsVector3(self->dest_view.direction) =
            SineLerp(AsVector3(self->from_direction), AsVector3(self->to_direction), t);
        AsVector3(self->dest_view.up) =
            SineLerp(AsVector3(self->from_up), AsVector3(self->to_up), t);
        self->dest_view.fov = SineLerp(self->from_fov, self->to_fov, t);
        self->dest_view.roll = SineLerp(self->from_roll, self->to_roll, t);
        self->dest_view.target_distance = SineLerp(self->from_target_distance, self->to_target_distance, t);
    } else {
        AsVector3(self->dest_view.position) =
            SineLerp(AsVector3(self->dest_view.position), AsVector3(self->to_position), t);
        AsVector3(self->dest_view.direction) =
            SineLerp(AsVector3(self->dest_view.direction), AsVector3(self->to_direction), t);
        AsVector3(self->dest_view.up) =
            SineLerp(AsVector3(self->dest_view.up), AsVector3(self->to_up), t);
        self->dest_view.fov = SineLerp(self->dest_view.fov, self->to_fov, t);
        self->dest_view.roll = SineLerp(self->dest_view.roll, self->to_roll, t);
        self->dest_view.target_distance = SineLerp(self->dest_view.target_distance, self->to_target_distance, t);
    }
}
