// CChozoCommanderDropCameraCtrl (unit 1203): the camera's step. While the controller's progress (+0x2c) is below 0.85
// it frames the box around the active dropped items (fn_7100e2d4ec), whose corners move by at most 50 a step; after,
// it blends from the view it had to that of the last camera in the chain.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/tunable/CTunable.h"
#include "game/CCameraBoundaryCtrl.h"
#include "game/CCameraComponent.h"
#include "game/CHydrogigaAIComponent.h"
#include "game/CameraView.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2562.h"
#include "game/UnkTU311.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "reflected/CCameraComponent.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Vector3;

struct UnkSlotManager_le2d4ec;
struct UnkBox_le2d4ec;
bool fn_7100e2d4ec(UnkSlotManager_le2d4ec* self, UnkBox_le2d4ec* box);
f32 fn_7100076800(f32 t);
f32 fn_71010ee560(UnkPureFollowCameraCtrl* self);

static const f32 kHalfPi = 1.5707964f;
static const f32 kBlendStart = 0.85f;
static const f32 kMaxStep = 50.0f;

static inline Vector3& AsVector3(CVector3D& v) { return reinterpret_cast<Vector3&>(v); }

static inline f32 DegToRad(f32 degrees) {
    return degrees * 3.141592653589793 / 180.0;
}

static inline f32 RadToDeg(f32 radians) {
    return radians * 180.0f / 3.141592653589793;
}

// Out of the caller so that the compiler copies the value as an integer, as the original does.
inline void Assign_l797e5c(f32& to, const f32& from) {
    to = from;
}

struct UnkPoint_l797e5c {
    f32 x, y, z;
};

struct UnkBox_l797e5c {
    Vector3 min;
    Vector3 max;

    UnkPoint_l797e5c Middle() const {
        const UnkPoint_l797e5c sum = {min.x + max.x, min.y + max.y, min.z + max.z};
        return {sum.x * 0.5f, sum.y * 0.5f, sum.z * 0.5f};
    }
};

struct UnkDropItemManager_l797e5c {
    u8 pad_0x0[0xa0f0];
    bool field_0xa0f0;
};

struct UnkDropPlayer_l797e5c {
    u8 pad_0x0[0x38];
    u8 xform_0x38[0x5c];

    const Transform* Xform() const { return reinterpret_cast<const Transform*>(xform_0x38); }
};

// The counted weak link to the camera component.
struct UnkCamSource_l797e5c {
    u8 pad_0x0[0x10];
    CCameraComponent* target;  // 0x10
};

// The next camera controller of the chain.
struct UnkNextCamera_l797e5c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48(bool flag, f32 delta);
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual bool vf_0x60();
    u8 pad_0x8[0x60];
    CameraView dest_view;  // 0x68
};
static_assert(__builtin_offsetof(UnkNextCamera_l797e5c, dest_view) == 0x68, "layout");

struct UnkDropCameraCtrl_l797e5c {
    u8 pad_0x0[0x2c];
    f32 progress;  // 0x2c
    u8 pad_0x30[0x38];
    CameraView dest_view;  // 0x68
    u8 pad_0x98[0x18];
    UnkCamSource_l797e5c* source;  // 0xb0
    u8 pad_0xb8[0x18c];
    Vector3 field_0x244;
    u8 pad_0x250[0x8];
    f32 distance;  // 0x258
    u8 pad_0x25c[0x48];
    Vector3 offset;           // 0x2a4
    UnkBox_l797e5c prev_box;  // 0x2b0
    bool has_prev_box;        // 0x2c8
    bool has_start;           // 0x2c9
    u8 pad_0x2ca[0x2];
    CVector3D start_position;   // 0x2cc: the view's members as the blend starts
    CVector3D start_direction;  // 0x2d8
    f32 start_fov;              // 0x2e4
    f32 start_roll;             // 0x2e8
    f32 start_target_distance;  // 0x2ec
    u8 pad_0x2f0[0x8];
    f32 blend;  // 0x2f8

    CCameraComponent* CameraComponent() const { return source ? source->target : nullptr; }
};
static_assert(__builtin_offsetof(UnkDropCameraCtrl_l797e5c, field_0x244) == 0x244, "layout");
static_assert(__builtin_offsetof(UnkDropCameraCtrl_l797e5c, prev_box) == 0x2b0, "layout");
static_assert(__builtin_offsetof(UnkDropCameraCtrl_l797e5c, start_position) == 0x2cc, "layout");
static_assert(__builtin_offsetof(UnkDropCameraCtrl_l797e5c, blend) == 0x2f8, "layout");

// The dropped-item manager, made on first use.
static inline UnkDropItemManager_l797e5c* DropItemManager() {
    void* manager = g_unk_71726eb3e8;
    if (!manager) {
        manager = AllocateObject(0xa0f8, 0x3f);
        fn_7100e211cc(manager);
        g_unk_71726eb3e8 = manager;
    }
    return static_cast<UnkDropItemManager_l797e5c*>(manager);
}

// The camera controller after `self`, if the component has one.
static inline UnkNextCamera_l797e5c* NextCamera(const UnkDropCameraCtrl_l797e5c* self) {
    return reinterpret_cast<UnkNextCamera_l797e5c*>(fn_71010e383c(self->CameraComponent()));
}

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

static inline f32 Clamp01(f32 t) {
    if (t <= 0.0f)
        return 0.0f;
    return !(t >= 1.0f) ? t : 1.0f;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100797e5c(UnkDropCameraCtrl_l797e5c* self) {
    fn_7100764388(reinterpret_cast<UnkPureFollowCameraCtrl*>(self));
    if (!self->source || !self->source->target)
        return;
    const auto* player = reinterpret_cast<const UnkDropPlayer_l797e5c*>(fn_7100dec788(g_unk_7101d47310));
    if (!player)
        return;

    if (self->progress < kBlendStart) {
        fn_7100df6c78(g_unk_7101d47310, 0.2f, 0.0f);
        DropItemManager()->field_0xa0f0 = false;
        if (self->progress > 0.17f)
            DropItemManager()->field_0xa0f0 = true;
        if (self->progress > 0.425f)
            DropItemManager()->field_0xa0f0 = false;

        UnkBox_l797e5c box = {Vector3(0.0f, 0.0f, 0.0f), Vector3(0.0f, 0.0f, 0.0f)};
        if (!fn_7100e2d4ec(reinterpret_cast<UnkSlotManager_le2d4ec*>(DropItemManager()),
                           reinterpret_cast<UnkBox_le2d4ec*>(&box)))
            return;
        if (self->has_prev_box) {
            UnkBox_l797e5c next = box;
            const f32 min_x = next.min.x;
            if (self->prev_box.min.x < min_x)
                Assign_l797e5c(next.min.x, self->prev_box.min.x);
            if (next.min.y > self->prev_box.min.y)
                Assign_l797e5c(next.min.y, self->prev_box.min.y);
            const Vector3 min_step = next.min - self->prev_box.min;
            const Vector3 max_step = next.max - self->prev_box.max;
            const f32 min_xy = min_step.x * min_step.x + min_step.y * min_step.y;
            const f32 min_length = sqrtf(min_step.z * min_step.z + min_xy);
            const f32 max_length = Length(max_step);
            if (min_length > kMaxStep)
                next.min = self->prev_box.min + Normalized(min_step) * kMaxStep;
            if (max_length > kMaxStep)
                next.max = self->prev_box.max + Normalized(max_step) * kMaxStep;
            box = next;
        }

        const f32 extent_x = (box.max.x - box.min.x) * 0.5f;
        const f32 half_fov = DegToRad(self->source->target->default_fov) * 0.5f;
        const f32 distance_x = extent_x / tanf(half_fov);
        const f32 extent_y = (box.max.y - box.min.y) * 0.5f;
        const f32 scale = fn_7100132fa0();
        const f32 half_fov_y = fn_7100217ee0(RadToDeg(half_fov), scale);
        const f32 distance_y = extent_y / tanf(DegToRad(half_fov_y));
        const f32 distance = distance_x > distance_y ? distance_x : distance_y;
        self->distance = distance;
        AsVector3(self->dest_view.direction) = Vector3(0.0f, 0.0f, 1.0f);

        const UnkPoint_l797e5c middle = box.Middle();
        const Vector3 translation = player->Xform()->GetTranslation();
        self->offset = Vector3(middle.x - translation.x, middle.y - translation.y, middle.z - translation.z);
        self->field_0x244 = player->Xform()->GetTranslation();
        self->dest_view.target_distance = fn_71010ee560(reinterpret_cast<UnkPureFollowCameraCtrl*>(self));
        self->has_prev_box = true;
        self->prev_box = box;
    } else {
        if (!self->has_start) {
            fn_7100df6c78(g_unk_7101d47310, 1.0f, 0.0f);
            self->has_start = true;
            AsVector3(self->start_position) = AsVector3(self->dest_view.position);
            AsVector3(self->start_direction) = AsVector3(self->dest_view.direction);
            self->start_fov = self->dest_view.fov;
            self->start_roll = self->dest_view.roll;
            self->start_target_distance = self->dest_view.target_distance;
        }
        const f32 t = fn_7100076800(Clamp01(self->progress - kBlendStart));
        self->blend = t;

        UnkNextCamera_l797e5c* next = NextCamera(self);
        if (!next)
            return;
        UnkNextCamera_l797e5c* last;
        do {
            last = next;
            next->vf_0x48(true, 0.0f);
            if (next->vf_0x60())
                next = NextCamera(self);
        } while (last != next);
        last->vf_0x48(true, 0.0f);

        const Vector3 position = AsVector3(last->dest_view.position);
        const Vector3 direction = AsVector3(last->dest_view.direction);
        const f32 fov = last->dest_view.fov;
        const f32 roll = last->dest_view.roll;
        const f32 target_distance = last->dest_view.target_distance;
        AsVector3(self->dest_view.position) = SineLerp(AsVector3(self->start_position), position, t);
        AsVector3(self->dest_view.direction) = SineLerp(AsVector3(self->start_direction), direction, t);
        self->dest_view.fov = SineLerp(self->start_fov, fov, t);
        self->dest_view.roll = SineLerp(self->start_roll, roll, t);
        self->dest_view.target_distance = SineLerp(self->start_target_distance, target_distance, t);
    }
}
