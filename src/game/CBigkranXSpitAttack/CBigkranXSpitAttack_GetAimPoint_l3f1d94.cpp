// CBigkranXSpitAttack unit: the point the spit is aimed at. A stored point of (0, 0, 666) means
// "the target's position"; it is then offset by the target's state and by the spit origin.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/CCharacterMovement.h"
#include "game/UnkActor.h"
#include "game/UnkTU1501.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkSpitOffset_l3f1d94 {
    f32 x, y, z;
};

struct UnkSpitParams_l3f1d94 {
    u8 pad_0x0[0x148];
    UnkSpitOffset_l3f1d94* offsets;  // 0x148
};

struct UnkSpitAttack_l3f1d94 {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x18];
    UnkSpitParams_l3f1d94* params;  // 0x28
    u8 pad_0x30[0xb8];
    u32 origin;                     // 0xe8
    base::math::Vector3 aim_point;  // 0xec
};

static inline Transform* GetActorXform(UnkActor* actor) {
    return reinterpret_cast<Transform*>(actor->field_0x38);
}

static inline bool Near_l3f1d94(f32 a, f32 b) {
    return a - 0.1f <= b && a + 0.1f >= b;
}

// 1 for a negative value, -1 for a positive one.
static inline f32 AwaySign_l3f1d94(f32 value) {
    return static_cast<f32>((value < 0.0f) - (value > 0.0f));
}

base::math::Vector3 fn_71003f1d94(UnkSpitAttack_l3f1d94* self, bool keepOffset) {
    base::math::Vector3 r = self->aim_point;
    UnkActor* owner = self->owner;
    if (!owner)
        return r;
    UnkActor* target = fn_7100d7c990(owner);
    if (!target)
        return r;
    if (Near_l3f1d94(r.x, 0.0f) && Near_l3f1d94(r.y, 0.0f) && Near_l3f1d94(r.z, 666.0f))
        r = GetActorXform(target)->GetTranslation();
    void* movement = target->field_0x208;
    void* other = target->field_0x210;
    if (!movement || !fn_71009e12d0(movement)) {
        if (!other) {
            r.y -= 50.0f;
        } else if (fn_7100979ef0(other)) {
            f32 side = AwaySign_l3f1d94(target->field_0x44 - self->owner->field_0x44) * 0.5f;
            r.x += fn_7100977b20(other) * side;
        }
    } else {
        if (self->owner->field_0x54 < target->field_0x54)
            r.y -= 50.0f;
        if (GetActorXform(target)->GetAngle().y > 0.0f)
            r.x += 20.0f;
        else
            r.x -= 20.0f;
    }
    if (!keepOffset) {
        const UnkSpitOffset_l3f1d94& offset = self->params->offsets[self->origin];
        f32 offset_x = offset.x;
        f32 offset_y = offset.y;
        const base::math::Matrix44& m =
            fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38));
        r.x += m.m[2] > 0.0f ? offset_x : -offset_x;
        r.y = offset_y + r.y;
    }
    return r;
}
