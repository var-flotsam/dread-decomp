// CAutofocusAimCameraCtrl unit: places the camera. Starts from the Metroid camera's position and offset and the
// tunable's distance and y offset, moves the position along x while the player's distance along the facing is short
// of the view's (at most eight steps), and when fn_71010e6680 answers true moves it along the direction by up to 550. Names and layouts are placeholders.
#include <math.h>

#include "base/math/Matrix44.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU437.h"
#include "game/UnkXformNode.h"
#include "types.h"
#include "game/CAutofocusAimCameraCtrlTunable.h"

using base::math::CVector2D;
using base::math::CVector3D;


struct UnkBeamVec_ovb0138;

struct UnkAimCamera_l722588;
void fn_71010edff0(UnkAimCamera_l722588* self, bool flag);
struct UnkAimCtrl_l3525a4;
struct UnkCamera_l0e6680;
bool fn_71010e6680(UnkCamera_l0e6680* self, const CVector3D* position, const f32* facing, f32* ahead, f32* behind,
                   f32* side);

struct UnkAutofocusTunable_l722588 {
    u8 pad_0x0[0x68];
    f32 fAimNewCameraDistance;  // 0x68
    f32 fAimNewCameraOffsetY;  // 0x6c
    f32 field_0x70;  // an angle in degrees
};

struct UnkMetroidCamera_l722588 {
    virtual const base::reflection::CClass* vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48(bool flag, f32 time);

    u8 pad_0x8[0x230];
    f32 x;  // 0x238
    f32 y;  // 0x23c
    u8 pad_0x240[0x14];
    f32 z;  // 0x254
};
static_assert(__builtin_offsetof(UnkMetroidCamera_l722588, z) == 0x254, "layout");

base::math::Vector3 fn_71007649ec(UnkMetroidCamera_l722588* camera);

struct UnkAimCameraView_l722588 {
    u8 pad_0x0[0xe4];
    f32 fov;  // 0xe4
};

struct UnkAimCameraHolder_l722588 {
    u8 pad_0x0[0x10];
    UnkAimCameraView_l722588* view;  // 0x10
};

struct UnkMetroidCameraHolder_l722588 {
    u8 pad_0x0[0x10];
    UnkMetroidCamera_l722588* camera;  // 0x10
};

struct UnkAimCamera_l722588 {
    u8 pad_0x0[0x68];
    base::math::Vector3 pos;  // 0x68
    base::math::Vector3 dir;  // 0x74
    u8 pad_0x80[0x30];
    UnkAimCameraHolder_l722588* holder;  // 0xb0
    u8 pad_0xb8[0x120];
    f32 field_0x1d8;  // 0x1d8
    u8 pad_0x1dc[0x18];
    f32 field_0x1f4;  // 0x1f4
    f32 field_0x1f8;
    f32 field_0x1fc;
    f32 field_0x200;
    u8 pad_0x204[0x24];
    UnkMetroidCameraHolder_l722588* metroid;  // 0x228
    f32 field_0x230;
    u8 pad_0x234[0x4];
    f32 last_distance;  // 0x238
};
static_assert(__builtin_offsetof(UnkAimCamera_l722588, metroid) == 0x228, "layout");
static_assert(__builtin_offsetof(UnkAimCamera_l722588, last_distance) == 0x238, "layout");

struct UnkAimPlayer_l722588 {
    u8 pad_0x0[0x38];
    u8 transform[0xc];  // 0x38
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x248];
    void* aim;  // 0x2b0
};
static_assert(__builtin_offsetof(UnkAimPlayer_l722588, aim) == 0x2b0, "layout");

static inline CVector3D Position(UnkAimPlayer_l722588* player) {
    CVector3D v;
    v.x = player->x;
    v.y = player->y;
    v.z = player->z;
    return v;
}

static inline void Project(CVector2D* out, const CVector3D& v) {
    fn_710007b430(out, &v);
}

static inline bool IsApart(f32 a, f32 b, f32 eps) {
    return !(a - eps <= b) || !(a + eps >= b);
}

inline f32 Blend(f32 from, f32 to, f32 t) {
    if (t >= 1.0f)
        return to;
    if (t < 0.0f)
        return from;
    f32 rest = 1.0f - t;
    return to * t + from * rest;
}

static inline f32 ToRadians(f32 degrees) { return (f32)(degrees * 3.141592653589793 / 180.0); }

static inline CVector3D Facing(UnkAimPlayer_l722588* player) {
    const base::math::Matrix44& m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(player->transform));
    CVector3D v;
    v.x = m.m[2];
    v.y = m.m[6];
    v.z = m.m[10];
    return v;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100722588(UnkAimCamera_l722588* self, bool flag, f32 dt) {
    if (!self->holder || !self->holder->view)
        return;
    fn_71010edff0(self, flag);
    auto* player = reinterpret_cast<UnkAimPlayer_l722588*>(fn_7100dec788(g_unk_7101d47310));
    if (!player || !self->metroid)
        return;
    UnkMetroidCamera_l722588* camera = self->metroid->camera;
    if (!camera)
        return;
    f32 fov = self->holder->view->fov;
    if (!fn_710009d50c(camera->vf_0x0(), fn_7100932fa4()))
        return;
    f32 half_fov = ToRadians(fov) * 0.5f;
    camera->vf_0x48(true, 0.0f);

    const auto* tunable = reinterpret_cast<const UnkAutofocusTunable_l722588*>(&g_tunable_autofocus_aim_camera_ctrl);
    const base::math::Matrix44& m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(player->transform));
    f32 facing = m.m[2];
    CVector3D column = Facing(player);
    if (player->aim)
        fn_710034f54c(player->aim, 0x7fffffff, reinterpret_cast<UnkBeamVec_ovb0138*>(&column));

    CVector2D target;
    Project(&target, Position(player));
    if (player->aim) {
        if (self->field_0x1d8 < 0.6f)
            self->field_0x230 = fn_7100345464(static_cast<UnkAimCtrl_l3525a4*>(player->aim), false);
        CVector2D flat_facing;
        Project(&flat_facing, Facing(player));
        target = flat_facing * self->field_0x230 + target;
    }

    base::math::Vector3 pos;
    {
        const base::math::Vector3 offset = fn_71007649ec(camera);
        pos.x = camera->x + offset.x;
    }
    f32 camera_z = camera->z;
    f32 distance = tunable->fAimNewCameraDistance;
    {
        const base::math::Vector3 offset = fn_71007649ec(camera);
        pos.y = camera->y + offset.y + tunable->fAimNewCameraOffsetY;
    }

    f32 t = dt * 1000.0f * fabsf(camera_z - self->last_distance);
    f32 z = Blend(camera_z, distance, t);

    const f32 half_view = half_fov * facing;
    f32 c = 0.0f;
    f32 s = 0.0f;
    bool done = false;
    for (u32 i = 0; !done && i < 8; i++) {
        c = cosf(facing * ToRadians(-tunable->field_0x70) + 1.57f);
        s = sqrtf(1.0f - c * c);
        f32 angle = half_view + acosf(c);
        f32 reach = distance / sinf(angle) * cosf(angle);
        const f32 side = !(facing >= 0.0f) ? 150.0f : -150.0f;
        f32 gap = side + (target.x - pos.x);
        f32 along_gap = facing * gap;
        f32 along_reach = facing * reach;
        if (IsApart(along_gap, along_reach, 0.001f) && along_gap < along_reach)
            pos.x += gap - reach;
        else
            done = true;
    }
    pos.z = z;
    const base::math::Vector3 dir(c, 0.0f, -s);

    UnkAimCameraView_l722588* view = self->holder ? self->holder->view : nullptr;
    CVector3D flat_target;
    flat_target.x = target.x;
    flat_target.y = target.y;
    flat_target.z = 0.0f;
    CVector3D facing_x;
    facing_x.x = facing;
    facing_x.y = 0.0f;
    facing_x.z = 0.0f;
    if (fn_71010e6680(reinterpret_cast<UnkCamera_l0e6680*>(view), &flat_target, &facing_x.x, &self->field_0x1f8, &self->field_0x1fc, &self->field_0x200)) {
        self->field_0x1f4 = self->field_0x1f8;
        f32 d = self->field_0x1f8;
        if (d < 430.0f) {
            pos.x -= facing * (430.0f - d);
            d = 430.0f;
            self->field_0x1f8 = 430.0f;
        }
        d = d - 430.0f;
        self->field_0x1f8 = d;
        if (d <= 2100.0f) {
            f32 pull = (d / -2100.0f + 1.0f) * 550.0f;
            const f32 step_x = dir.x * pull;
            const f32 step_y = dir.y * pull;
            const f32 step_z = dir.z * pull;
            pos.x += step_x;
            pos.y += step_y;
            pos.z += step_z;
            pos.x = pos.x - pull * (facing * sinf(ToRadians(tunable->field_0x70)));
        }
    }
    self->pos = pos;
    self->dir = dir;
    self->last_distance = distance;
}
