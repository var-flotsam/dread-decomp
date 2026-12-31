// build-flags: debug-info
// CAutofocusAimCameraCtrl unit: the camera's step. It takes the goal point in front of the player, blends the view
// to the one it moves to, flattens the direction, pulls the position in while the goal is inside half the field
// of view, and switches the camera component to another controller once the blend is over.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAutofocusAimCameraCtrl.h"
#include "game/CAutofocusAimCameraCtrlTunable.h"
#include "game/CCameraComponent.h"
#include "game/CCameraCtrl.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU315.h"
#include "game/UnkTU437.h"
#include "game/UnkVec3fOps.h"
#include "reflected/CCameraComponent.h"
#include "types.h"

using base::math::CVector3D;
using base::math::CVector4D;
using base::math::Vector3;

extern const u64 g_unk_710164a910 __attribute__((visibility("hidden")));
extern const CVector3D g_unk_710164a918 __attribute__((visibility("hidden")));
extern const CVector3D g_unk_710164a924 __attribute__((visibility("hidden")));
extern const CVector4D g_unk_7101a6d028 __attribute__((visibility("hidden")));
extern const CVector4D g_unk_7101a6d038 __attribute__((visibility("hidden")));

struct UnkAutofocusTunable_l722ab8 {
    u8 pad_0x0[0x24];
    f32 field_0x24;
};

struct UnkCameraOwner_l722ab8 {
    u8 pad_0x0[0x10];
    CCameraComponent* object;  // 0x10
};

struct UnkAimPlayer_l722ab8 {
    u8 pad_0x0[0x38];
    u8 transform[0xc];  // 0x38: the matrix, whose fourth column is the position
    f32 x;              // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x2b0 - 0x68];
    UnkAimCtrl_l3525a4* aim;  // 0x2b0
};
static_assert(__builtin_offsetof(UnkAimPlayer_l722ab8, aim) == 0x2b0, "layout");

struct UnkPlacement_l722ab8 {
    Vector3 pos;
    Vector3 dir;
};

// The camera object fn_71010ee8bc returns.
struct UnkCamObjectView_l722ab8 {
    u8 pad_0x0[0x38];
    UnkPlacement_l722ab8 view;  // 0x38
};

struct UnkAutofocusCtrl_l722ab8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48(bool flag, f32 time);

    u8 pad_0x8[0x30];
    UnkPlacement_l722ab8 view;  // 0x38
    u8 pad_0x50[0x18];
    UnkPlacement_l722ab8 target;  // 0x68
    u8 pad_0x80[0x30];
    UnkCameraOwner_l722ab8* owner;  // 0xb0
    u8 pad_0xb8[0x120];
    f32 elapsed;         // 0x1d8
    Vector3 slide_dir;   // 0x1dc
    Vector3 slide_pos;   // 0x1e8
    f32 field_0x1f4;
    f32 field_0x1f8;
    f32 field_0x1fc;
    f32 field_0x200;
    Vector3 goal;  // 0x204
    u8 pad_0x210[0x30];
    bool field_0x240;
};
static_assert(__builtin_offsetof(UnkAutofocusCtrl_l722ab8, goal) == 0x204, "layout");
static_assert(__builtin_offsetof(UnkAutofocusCtrl_l722ab8, field_0x240) == 0x240, "layout");

inline f32 ToRadians_l722ab8(f32 degrees) {
    return degrees * 3.141592653589793 / 180.0;
}

inline void Shift_l722ab8(Vector3& v, const Vector3& by) {
    v.x += by.x;
    v.y += by.y;
    v.z += by.z;
}

inline void Normalize_l722ab8(Vector3& v) {
    const f32 inverse = InvLengthEps(v);
    v.x *= inverse;
    v.y *= inverse;
    v.z *= inverse;
}

// `to` from a weight of one on, else the mix of the two.
inline Vector3 Mix_l722ab8(const Vector3& from, const Vector3& to, f32 weight) {
    if (weight >= 1.0f)
        return to;
    return from * (1.0f - weight) + to * weight;
}

inline f32 ClampCosine_l722ab8(f32 v) {
    v = !(v >= 1.0f) ? v : 1.0f;
    return !(v < -1.0f) ? v : -1.0f;
}

inline CVector3D Side_l722ab8(const Vector3& dir) {
    return dir.x > 0.0f ? g_unk_710164a918 : g_unk_710164a924;
}

void fn_7100722ab8(UnkAutofocusCtrl_l722ab8* self, f32 dt) {
    if (!self->owner || !self->owner->object)
        return;
    const f32 t =
        self->elapsed /
        reinterpret_cast<const UnkAutofocusTunable_l722ab8&>(g_tunable_autofocus_aim_camera_ctrl).field_0x24;
    UnkAimPlayer_l722ab8* player = reinterpret_cast<UnkAimPlayer_l722ab8*>(fn_7100dec788(g_unk_7101d47310));
    if (player) {
        Vector3 pos = Vector3(player->x, player->y, player->z);
        if (player->aim) {
            const f32 reach = fn_7100345464(player->aim, false);
            const base::math::Matrix44& m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(player->transform));
            Shift_l722ab8(pos, Vector3(m.m[2], m.m[6], m.m[10]) * reach);
        }
        const CVector3D side = Side_l722ab8(self->target.dir);
        if (fn_71010e6680(self->owner ? self->owner->object : nullptr, reinterpret_cast<const CVector3D*>(&pos),
                          &side.x, &self->field_0x1f8, &self->field_0x1fc, &self->field_0x200))
            self->field_0x1f4 = self->field_0x1f8;
        const f32 distance = self->field_0x1f4;
        self->goal = pos + Vector3(side.x, side.y, side.z) * distance;
        self->goal.z += 150.0f;

        const Vector3 down(0.0f, 0.0f, -1.0f);
        const f32 before = Dot(self->view.dir, down);
        if (self->field_0x240) {
            const auto* object = reinterpret_cast<const UnkCamObjectView_l722ab8*>(
                fn_71010ee8bc(reinterpret_cast<UnkCamCtrl_l0ee8bc*>(self), dt));
            if (object) {
                self->slide_pos = object->view.pos;
                self->slide_dir = object->view.dir;
                self->view.pos = Mix_l722ab8(self->view.pos, self->slide_pos, t);
                self->view.dir = Mix_l722ab8(self->view.dir, self->slide_dir, t);
            }
        } else {
            self->vf_0x48(true, dt);
            self->view.pos = Mix_l722ab8(self->view.pos, self->target.pos, t);
            self->view.dir = Mix_l722ab8(self->view.dir, self->target.dir, t);
        }
        self->view.dir.y = 0.0f;
        Normalize_l722ab8(self->view.dir);

        const f32 after = Dot(self->view.dir, down);
        if (before > 0.75f && after <= 0.75f)
            fn_710021a0b4(g_unk_7101d47300, &g_unk_710164a910, &g_unk_7101a6d028);
        else if (before <= 0.75f && after > 0.75f)
            fn_710021a0b4(g_unk_7101d47300, &g_unk_710164a910, &g_unk_7101a6d038);

        const Vector3 to(self->goal.x - self->view.pos.x, 0.0f, self->goal.z - self->view.pos.z);
        const f32 angle = acosf(ClampCosine_l722ab8(Dot(Normalized(to), Normalized(self->view.dir))));
        const f32 limit = ToRadians_l722ab8(self->owner->object->default_fov * 0.5f);
        if (angle < limit) {
            const Vector3 pull = self->view.dir * (Dot(to, self->view.dir) / LengthSq(self->view.dir)) - to;
            const f32 weight = 1.0f - angle / limit;
            self->view.pos.x += pull.x * weight;
            self->view.pos.z += pull.z * weight;
        }
    }
    if (t > 1.0f && self->field_0x240) {
        CCameraComponent* cameras = fn_7100defcec(g_unk_7101d47310);
        fn_7100723120(cameras);
        fn_71010e4168(cameras, &GameManagerIdTable().field_0x17e0, false);
    }
    self->elapsed += dt;
}
