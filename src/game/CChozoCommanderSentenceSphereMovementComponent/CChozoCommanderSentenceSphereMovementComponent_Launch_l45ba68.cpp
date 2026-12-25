// CChozoCommanderSentenceSphereMovementComponent's unit (673): launches the sphere once, along the facing
// or towards the target when it is in front and near, and moves the owner one frame.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CCharClassChozoCommanderAIComponent.h"
#include "game/CChozoCommanderSentenceSphereMovementComponent.h"
#include "game/UnkActor.h"
#include "game/UnkTU0.h"
#include "types.h"

// The commander's tunable (g_tunable_char_class_chozo_commander_ai_component) as this unit reads it.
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
    base::math::Vector3 velocity;  // 0x4b8
    u8 pad_0x4c4[0x5d8 - 0x4c4];
    s32 state;  // 0x5d8
    u8 pad_0x5dc[0x5e4 - 0x5dc];
    s32 field_0x5e4;
    u8 pad_0x5e8[0x1];
    bool launched;  // 0x5e9
};
static_assert(__builtin_offsetof(UnkSphereMovement673, launched) == 0x5e9, "layout");

inline f32 Sign(f32 v) { return (v > 0.0f) - (v < 0.0f); }

inline f32 FacingSign(const UnkSphereMovement673* self) {
    UnkActor* actor = self->link ? self->link->actor : nullptr;
    const base::math::Matrix44& m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38));
    return Sign(m.m[2]);
}

inline base::math::CVector3D Position_l45ba68(const UnkActor* actor) {
    return base::math::CVector3D{actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

inline base::math::CVector2D Project(const base::math::CVector3D& v) {
    base::math::CVector2D out;
    fn_710007b430(&out, &v);
    return out;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710045ba68(UnkSphereData_l45b078* data) {
    UnkSphereMovement673* self = reinterpret_cast<UnkSphereMovement673*>(data);
    if (self->state == 1) {
        return;
    }
    const bool launched = self->launched;
    const f32 facing = FacingSign(self);
    f32 x;
    f32 y;
    if (launched) {
        x = facing;
        y = 1.0f;
    } else {
        self->launched = true;
        UnkActor* target = fn_7100d7c990(self->owner);
        if (!target) {
            return;
        }
        base::math::CVector2D from;
        fn_710007b430(&from, &static_cast<const base::math::CVector3D&>(Position_l45ba68(self->owner)));
        base::math::CVector2D to;
        fn_710007b430(&to, &static_cast<const base::math::CVector3D&>(Position_l45ba68(target)));
        const base::math::CVector2D delta = to - from;
        const f32 side = Sign(delta.x);
        if (!(side == FacingSign(self) && LengthSq(delta) <= 122500.0f)) {
            return;
        }
        x = delta.x;
        y = delta.y;
    }

    UnkFlagHolder673* holder = static_cast<UnkFlagHolder673*>(self->owner->field_0x1b8);
    if (holder) {
        holder->field_0x64 = false;
    }

    const base::math::CVector3D direction = base::math::Normalized(base::math::CVector3D{x, y, 0.0f});
    const f32 speed = reinterpret_cast<const UnkSphereTunable673&>(g_tunable_char_class_chozo_commander_ai_component).speed;
    self->velocity = base::math::Vector3(speed * direction.x, speed * direction.y, speed * direction.z);

    UnkActor* owner = self->owner;
    const base::math::CVector3D position = Position_l45ba68(owner);
    const f32 dt = reinterpret_cast<const UnkFrameTimer673*>(g_unk_7101d47328)->delta;
    const base::math::Vector3 next(position.x + dt * self->velocity.x, position.y + dt * self->velocity.y,
                                   position.z + dt * self->velocity.z);
    owner->vf_0xd0(&next, true);
    self->state = 1;
    self->field_0x5e4 = 0;
}
