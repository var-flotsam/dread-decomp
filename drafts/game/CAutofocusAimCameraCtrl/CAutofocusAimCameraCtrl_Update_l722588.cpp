// CAutofocusAimCameraCtrl unit (tools/tu_map.py, unit 1150): the aim camera's update. It places the camera
// beside the player at the Metroid camera's height and the tunable's distance, slides it along until the
// player fits the view (at most eight steps), and when something is in front pulls it in by up to 550 along
// its direction. Names and layouts are placeholders.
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
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

extern base::reflection::UnkTunable g_tunable_autofocus_aim_camera_ctrl;

struct UnkBeamVec_ovb0138;
void fn_710034f54c(void* object, u32 id, UnkBeamVec_ovb0138* dir);

struct UnkAimCamera_l722588;
void fn_71010edff0(UnkAimCamera_l722588* self, bool flag);
struct UnkAimCtrl_l3525a4;
f32 fn_7100345464(UnkAimCtrl_l3525a4* ctrl, bool flipped);
// Whether the view from `position` along `facing` is blocked; the distances go to the three outputs.
struct UnkCamera_l0e6680;
bool fn_71010e6680(UnkCamera_l0e6680* self, const CVector3D* position, const f32* facing, f32* ahead, f32* behind,
                   f32* side);

struct UnkAutofocusTunable_l722588 {
    u8 pad_0x0[0x68];
    f32 distance;  // 0x68
    f32 height;    // 0x6c
    f32 pitch;     // 0x70, in degrees
};

// The Metroid camera the aim camera follows.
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
    f32 fov;  // 0xe4, in degrees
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
    f32 elapsed;  // 0x1d8
    u8 pad_0x1dc[0x18];
    f32 raw_distance;  // 0x1f4
    f32 distance;      // 0x1f8
    f32 field_0x1fc;
    f32 field_0x200;
    u8 pad_0x204[0x24];
    UnkMetroidCameraHolder_l722588* metroid;  // 0x228
    f32 lead;                                 // 0x230
    u8 pad_0x234[0x4];
    f32 last_z;  // 0x238
};
static_assert(__builtin_offsetof(UnkAimCamera_l722588, metroid) == 0x228, "layout");
static_assert(__builtin_offsetof(UnkAimCamera_l722588, last_z) == 0x238, "layout");

struct UnkAimPlayer_l722588 {
    u8 pad_0x0[0x38];
    u8 transform[0xc];  // 0x38
    f32 x;              // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x248];
    void* animation;  // 0x2b0
};
static_assert(__builtin_offsetof(UnkAimPlayer_l722588, animation) == 0x2b0, "layout");

static inline CVector3D Position(UnkAimPlayer_l722588* player) {
    CVector3D v;
    v.x = player->x;
    v.y = player->y;
    v.z = player->z;
    return v;
}

// A vector's x and y.
static inline void Project(CVector2D* out, const CVector3D& v) {
    fn_710007b430(out, &v);
}

// Whether two values are the same within `eps`.
inline bool IsNear(f32 a, f32 b, f32 eps) {
    return a - eps <= b && a + eps >= b;
}

// From `from` to `to` by the share `t`, which is kept between 0 and 1.
inline f32 Blend(f32 from, f32 to, f32 t) {
    if (t >= 1.0f)
        return to;
    if (t < 0.0f)
        return from;
    f32 rest = 1.0f - t;
    return to * t + from * rest;
}

static inline f32 ToRadians(f32 degrees) { return (f32)(degrees * 3.141592653589793 / 180.0); }

// The player's facing axis: the third column of its transform.
static inline CVector3D Facing(UnkAimPlayer_l722588* player) {
    const base::math::Matrix44& m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(player->transform));
    CVector3D v;
    v.x = m.m[2];
    v.y = m.m[6];
    v.z = m.m[10];
    return v;
}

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
    if (player->animation)
        fn_710034f54c(player->animation, 0x7fffffff, reinterpret_cast<UnkBeamVec_ovb0138*>(&column));

    // Where the player is on the plane, led along its facing while moving.
    CVector2D target;
    Project(&target, Position(player));
    if (player->animation) {
        if (self->elapsed < 0.6f)
            self->lead = fn_7100345464(static_cast<UnkAimCtrl_l3525a4*>(player->animation), false);
        CVector2D lead;
        Project(&lead, Facing(player));
        target = lead * self->lead + target;
    }

    // The camera's own target: its position plus its offset.
    base::math::Vector3 pos;
    {
        const base::math::Vector3 offset = fn_71007649ec(camera);
        pos.x = camera->x + offset.x;
    }
    f32 camera_z = camera->z;
    f32 distance = tunable->distance;
    {
        const base::math::Vector3 offset = fn_71007649ec(camera);
        pos.y = camera->y + offset.y + tunable->height;
    }

    // The distance eases towards the tunable's by the camera's movement.
    f32 t = dt * 1000.0f * fabsf(camera_z - self->last_z);
    f32 z = Blend(camera_z, distance, t);

    f32 side = !(facing >= 0.0f) ? 150.0f : -150.0f;
    f32 c;
    f32 s;
    bool fits = false;
    for (u32 i = 0; !fits && i < 8; i++) {
        c = cosf(facing * ToRadians(-tunable->pitch) + 1.57f);
        s = sqrtf(1.0f - c * c);
        f32 angle = half_fov * facing + acosf(c);
        f32 reach = distance / sinf(angle) * cosf(angle);
        f32 gap = side + (target.x - pos.x);
        f32 have = facing * gap;
        f32 need = facing * reach;
        const bool apart = !IsNear(have, need, 0.001f);
        if (have < need && apart)
            pos.x += gap - reach;
        else
            fits = true;
    }
    pos.z = z;
    const f32 nz = -s;

    UnkAimCameraView_l722588* view = self->holder ? self->holder->view : nullptr;
    CVector3D origin;
    origin.x = target.x;
    origin.y = target.y;
    origin.z = 0.0f;
    CVector3D ahead;
    ahead.x = facing;
    ahead.y = 0.0f;
    ahead.z = 0.0f;
    if (fn_71010e6680(reinterpret_cast<UnkCamera_l0e6680*>(view), &origin, &ahead.x, &self->distance, &self->field_0x1fc, &self->field_0x200)) {
        self->raw_distance = self->distance;
        f32 d = self->distance;
        if (d < 430.0f) {
            pos.x -= facing * (430.0f - d);
            d = 430.0f;
            self->distance = 430.0f;
        }
        d = d - 430.0f;
        self->distance = d;
        if (d <= 2100.0f) {
            f32 pull = (d / -2100.0f + 1.0f) * 550.0f;
            const f32 step_x = c * pull;
            const f32 step_y = 0.0f * pull;
            const f32 step_z = nz * pull;
            pos.x = pos.x + step_x;
            pos.y = pos.y + step_y;
            pos.z = pos.z + step_z;
            pos.x = pos.x - pull * (facing * sinf(ToRadians(tunable->pitch)));
        }
    }
    self->pos = pos;
    self->dir = base::math::Vector3(c, 0.0f, nz);
    self->last_z = distance;
}
