// Unit 1442 of tools/tu_map.py: turns the owner to face toward (or away from) the player, flipping its
// facing when the player is behind it, and hands the new direction to the owner's navigation.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/UnkAIComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "game_s2/UnkParams.h"
#include "types.h"

struct UnkUnit1442Step;
void fn_710096eee8(UnkUnit1442Step* self);

struct UnkFaceAI_l96f2b8 {
    u8 pad_0x0[0x16e5];
    u8 field_0x16e5;
};

struct UnkFaceActor_l96f2b8 {
    void** vtable;
    u8 pad_0x8[0x30];
    Transform xform;  // 0x38
    u8 pad_0x94[0x1ac];
    UnkFaceAI_l96f2b8* ai;  // 0x240
    u8 pad_0x248[0x178];
    u8 field_0x3c0;

    void OnTransformChanged(Transform* x, u32* kind) {
        reinterpret_cast<void (*)(UnkFaceActor_l96f2b8*, Transform*, u32*)>(vtable[0x118 / 8])(this, x, kind);
    }

    void SetAngle(const base::math::Vector3& angle) {
        xform.SetAngle(angle);
        u32 kind = 2;
        OnTransformChanged(&xform, &kind);
        field_0x3c0 = 1;
    }
};
static_assert(__builtin_offsetof(UnkFaceActor_l96f2b8, ai) == 0x240, "ai");
static_assert(__builtin_offsetof(UnkFaceActor_l96f2b8, field_0x3c0) == 0x3c0, "0x3c0");

struct UnkFaceTarget_l96f2b8 {
    void** vtable;
    u8 pad_0x8[0x68];
    base::math::CVector3D field_0x70;

    base::math::Vector3 GetAngle() {
        return reinterpret_cast<base::math::Vector3 (*)(UnkFaceTarget_l96f2b8*)>(vtable[0x360 / 8])(this);
    }
    void SetFacing(f32 x, f32 y, f32 z) {
        field_0x70.x = x;
        field_0x70.y = y;
        field_0x70.z = z;
    }
    void SetDirection(const base::math::CVector3D* dir) {
        reinterpret_cast<void (*)(UnkFaceTarget_l96f2b8*, const base::math::CVector3D*)>(vtable[0x208 / 8])(this, dir);
    }
};

struct UnkFaceParams_l96f2b8 {
    void** vtable;
    base::math::CVector3D dir;  // 0x8
    u8 field_0x14;
    u8 pad_0x15[7];
    u8 field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20;
    u64 field_0x28;
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 kind;  // 0x34
    u8 pad_0x38;
    u8 field_0x39;
    u8 pad_0x3a;
    u8 field_0x3b;
    u8 pad_0x3c;
    u8 field_0x3d;
};

struct UnkFaceSelf_l96f2b8 {
    u8 pad_0x0[0x30];
    UnkFaceActor_l96f2b8* owner;  // 0x30
    UnkFaceTarget_l96f2b8* target;  // 0x38
    u8 pad_0x40[0x49];
    bool field_0x89;
    u8 pad_0x8a[0x1e];
    u8 useAngle_0xa8;
    u8 pad_0xa9[3];
    f32 angle_0xac;
    u8 pad_0xb0[0x44];
    base::math::CVector2D dir_0xf4;
    base::math::CVector2D facing_0xfc;
    u8 pad_0x104[0x20];
    bool field_0x124;
    u8 pad_0x125[0xb];
    base::math::CVector3D toPlayer_0x130;
    u8 field_0x13c;

    // Which side of the way the owner faces `v` lies on: the sign of the cross product.
    f32 SideOf(const base::math::CVector3D& v) const {
        base::math::CVector2D flat;
        fn_710007b430(&flat, &v);
        return facing_0xfc.y * flat.x - facing_0xfc.x * flat.y;
    }
};
static_assert(__builtin_offsetof(UnkFaceSelf_l96f2b8, useAngle_0xa8) == 0xa8, "0xa8");
static_assert(__builtin_offsetof(UnkFaceSelf_l96f2b8, field_0x124) == 0x124, "0x124");
static_assert(__builtin_offsetof(UnkFaceSelf_l96f2b8, field_0x13c) == 0x13c, "0x13c");

// The size of `v` with the sign of `sign`, or zero when that is zero.
static inline f32 WithSign(f32 v, f32 sign) {
    return fabsf(v) * (f32)((sign > 0.0f) - (sign < 0.0f));
}

static inline bool IsNearZero(f32 v) {
    return v - 0.001f <= 0.0f && v + 0.001f >= 0.0f;
}

// The way along the polygon's edges: the owner's own, turned round when `reversed`.
static inline bool WalksForward(bool reversed, bool forward) {
    return reversed != forward;
}

void fn_710096f2b8(UnkFaceSelf_l96f2b8* self, bool enabled, bool towardPlayer, bool reverse) {
    if (!enabled)
        return;

    UnkFaceActor_l96f2b8* player = reinterpret_cast<UnkFaceActor_l96f2b8*>(fn_7100dec788(g_unk_7101d47310));
    UnkFaceActor_l96f2b8* owner = self->owner;
    base::math::Vector3 playerPos = player->xform.GetTranslation();
    base::math::Vector3 ownerPos = owner->xform.GetTranslation();
    base::math::CVector3D diff;
    diff.x = playerPos.x - ownerPos.x;
    diff.y = playerPos.y - ownerPos.y;
    diff.z = playerPos.z - ownerPos.z;
    if (!towardPlayer) {
        diff.x = -diff.x;
        diff.y = -diff.y;
        diff.z = -diff.z;
    }
    self->toPlayer_0x130.x = diff.x;
    self->toPlayer_0x130.y = diff.y;
    self->toPlayer_0x130.z = diff.z;
    self->field_0x13c = 0;

    if (!owner)
        return;
    UnkFaceAI_l96f2b8* ai = owner->ai;
    if (!ai)
        return;
    UnkNavigation* navigation = fn_71010fccf8(reinterpret_cast<UnkAIComponent*>(ai));
    if (!navigation)
        return;

    base::math::CVector3D dir;
    dir.x = self->dir_0xf4.x;
    dir.y = self->dir_0xf4.y;
    dir.z = 0.0f;
    bool flipped = false;
    if (diff.x * dir.x + diff.y * dir.y + diff.z * dir.z < 0.0f) {
        dir.x = -dir.x;
        dir.y = -dir.y;
        dir.z = -dir.z;
        flipped = true;
    }
    if (reverse) {
        dir.x = -dir.x;
        dir.y = -dir.y;
        dir.z = -dir.z;
        flipped = true;
    }

    base::math::Vector3 angle = self->target->GetAngle();
    f32 side = self->SideOf(diff);
    angle.y = WithSign(angle.y, side);

    UnkFaceTarget_l96f2b8* target = self->target;
    if (!IsNearZero(dir.x) || !IsNearZero(dir.y) || !IsNearZero(dir.z)) {
        target->SetFacing(dir.x, dir.y, dir.z);
    }

    if (self->useAngle_0xa8) {
        if (flipped) {
            fn_710096eee8(reinterpret_cast<UnkUnit1442Step*>(self));
            f32 x, y;
            if (self->useAngle_0xa8) {
                x = cosf(self->angle_0xac);
                y = sinf(self->angle_0xac);
            } else {
                x = self->facing_0xfc.x;
                y = self->facing_0xfc.y;
            }
            f32 yaw = atan2f(y, x) - 1.5707964f;
            f32 pitch = WalksForward(self->field_0x124, self->field_0x89) ? 1.5707964f : -1.5707964f;
            base::math::Vector3 raw(0.0f, pitch, yaw);
            angle = WrapAngles3ToPi(&raw);
            u8 saved = ai->field_0x16e5;
            ai->field_0x16e5 = 1;
            self->owner->SetAngle(angle);
            ai->field_0x16e5 = saved;
        }
    } else if (flipped) {
        fn_710096eee8(reinterpret_cast<UnkUnit1442Step*>(self));
        self->owner->SetAngle(angle);
    }

    self->target->SetDirection(&dir);

    UnkFaceParams_l96f2b8 params;
    params.field_0x1c = 0;
    params.field_0x20 = 0;
    params.field_0x28 = 0;
    params.field_0x30 = 0;
    params.vtable = g_unk_7101a25b10 + 2;
    params.field_0x39 = 0;
    params.field_0x3b = 0;
    params.field_0x3d = 0;
    params.kind = 5;
    params.dir = dir;
    params.field_0x14 = 1;
    fn_71006f4b0c(navigation, &params, 0);
}
