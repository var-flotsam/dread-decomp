// CChozoCommanderSentenceSphereMovementComponent's unit (673): launches the sphere once, either along
// the actor's facing or towards the target when it is in front and near, and steps the owner one frame.
// Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/UnkActor.h"
#include "game/UnkTU0.h"
#include "types.h"

extern "C" float sqrtf(float);

extern base::reflection::UnkTunable g_unk_71726c91d0;

struct UnkSphereTunable673 {
    u8 pad_0x0[0x30];
    f32 speed;  // 0x30
};

struct UnkFrameTimer673 {
    u8 pad_0x0[0x30];
    f32 delta;  // 0x30
};

struct UnkFlagHolder673 {
    u8 pad_0x0[0x64];
    bool field_0x64;
};

struct UnkActorLink673 {
    u8 pad_0x0[0x10];
    UnkActor* actor;  // 0x10
};

struct UnkSphereMovement673 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x230 - 0x38];
    UnkActorLink673* link;  // 0x230
    u8 pad_0x238[0x4b8 - 0x238];
    f32 velocity_x;  // 0x4b8
    f32 velocity_y;  // 0x4bc
    f32 velocity_z;  // 0x4c0
    u8 pad_0x4c4[0x5d8 - 0x4c4];
    s32 state;  // 0x5d8
    u8 pad_0x5dc[0x5e4 - 0x5dc];
    s32 field_0x5e4;
    u8 pad_0x5e8[0x1];
    bool launched;  // 0x5e9
};
static_assert(__builtin_offsetof(UnkSphereMovement673, launched) == 0x5e9, "layout");

static inline s32 Sign(f32 v) { return (v > 0.0f) - (v < 0.0f); }

static inline f32 FacingSign(UnkSphereMovement673* self) {
    UnkActor* actor = self->link ? self->link->actor : nullptr;
    const base::math::Matrix44& m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38));
    return Sign(m.m[2]);
}

static inline base::math::Vector3 Position(const UnkActor* actor) {
    return base::math::Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

// The projection reads the vector's three floats.
static inline void Project(base::math::CVector2D* out, const base::math::Vector3& v) {
    fn_710007b430(out, reinterpret_cast<const base::math::CVector3D*>(&v));
}

void fn_710045ba68(UnkSphereMovement673* self) {
    if (self->state == 1) {
        return;
    }
    bool launched = self->launched;
    f32 facing = FacingSign(self);
    f32 dir_x;
    f32 dir_y;
    if (launched) {
        dir_x = facing;
        dir_y = 1.0f;
    } else {
        self->launched = true;
        UnkActor* target = fn_7100d7c990(self->owner);
        if (!target) {
            return;
        }
        base::math::CVector2D from2;
        base::math::Vector3 pos = Position(self->owner);
        Project(&from2, pos);
        base::math::CVector2D to2;
        pos = Position(target);
        Project(&to2, pos);
        dir_y = to2.y - from2.y;
        dir_x = to2.x - from2.x;
        f32 side = Sign(dir_x);
        if (side != FacingSign(self) || dir_x * dir_x + dir_y * dir_y > 122500.0f) {
            return;
        }
    }

    UnkFlagHolder673* holder = reinterpret_cast<UnkFlagHolder673*>(self->owner->field_0x1b8);
    if (holder) {
        holder->field_0x64 = false;
    }

    f32 dir_z = 0.0f;
    f32 length = sqrtf(dir_y * dir_y + dir_x * dir_x + dir_z);
    f32 inv = 1.0f / (length + 0.0001f);
    f32 speed = reinterpret_cast<UnkSphereTunable673*>(&g_unk_71726c91d0)->speed;
    f32 vx = speed * (dir_x * inv);
    f32 vy = speed * (dir_y * inv);
    f32 vz = speed * (inv * dir_z);
    UnkActor* owner = self->owner;
    self->velocity_x = vx;
    self->velocity_y = vy;
    self->velocity_z = vz;
    f32 dt = reinterpret_cast<UnkFrameTimer673*>(g_unk_7101d47328)->delta;
    base::math::Vector3 pos(owner->field_0x44 + dt * vx, owner->field_0x54 + dt * vy, owner->field_0x64 + dt * vz);
    owner->vf_0xd0(&pos, true);
    self->state = 1;
    self->field_0x5e4 = 0;
}
