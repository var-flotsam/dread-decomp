// CChozoRobotSoldierUppercutAttack's unit: the attack's update. After the base update, once (flag at +0x40) and
// while neither of two tracks is playing, it sends the owner's animation one of two requests, chosen by
// the target's distance along x.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2702.h"
#include "game_s2/UnkSpitAttack.h"
#include "types.h"

extern base::global::CStrId g_unk_71726cbe80;  // "spinjump2attack_uppercut", reached through the GOT

struct UnkCrsUpParams_l46a5f4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual const base::global::CStrId& vf_0x18(UnkActor* owner);
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual f32 vf_0x30(UnkActor* owner);
    u8 pad_0x8[0xec - 0x8];
    f32 field_0xec;
    f32 field_0xf0;
    f32 field_0xf4;
    f32 field_0xf8;
    f32 field_0xfc;
};
static_assert(__builtin_offsetof(UnkCrsUpParams_l46a5f4, field_0xfc) == 0xfc, "layout");

struct UnkCrsUpAI_l46a5f4 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x3f - 0x8];
    bool field_0x3f;
};

struct UnkCrsUpAttack_l46a5f4 {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x18];
    UnkCrsUpParams_l46a5f4* params;  // 0x28
    f32 start_x;  // 0x30
    u8 pad_0x34[0x8];
    f32 length;  // 0x3c
    bool sent;  // 0x40
};

inline base::math::Vector3 Position_l46a5f4(const UnkActor* actor) {
    return base::math::Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

inline base::math::Vector3 Delta_l46a5f4(const base::math::Vector3& a, const base::math::Vector3& b) {
    return base::math::Vector3(a.x - b.x, a.y - b.y, a.z - b.z);
}

inline f32 Dot_l46a5f4(const base::math::Vector3& a, const base::math::Vector3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline base::math::Vector3 Facing_l46a5f4(const base::math::Matrix44& m) {
    return base::math::Vector3(m.m[2], m.m[6], m.m[10]);
}

// CLEANUP(steering): empty barrier: keeps the address of the owner member in a register across the calls
void fn_710046a5f4(UnkCrsUpAttack_l46a5f4* self, f32 dt) {
    fn_71003609a8(reinterpret_cast<UnkSpitAttack*>(self), dt);
    if (self->sent)
        return;
    UnkActor* owner = self->owner;
    UnkAnimationComponent* animation = static_cast<UnkAnimationComponent*>(owner->field_0x220);
    if (!animation)
        return;
    // Keeps the member's address an operand of its own.
    asm("" : : "r"(&self->owner));
    if (fn_710117ae38(animation, self->params->vf_0x18(owner).data->Key(), false))
        return;
    if (fn_710117ae38(static_cast<UnkAnimationComponent*>(self->owner->field_0x220),
                      g_unk_71726cbe80.data->Key(), false))
        return;
    UnkActor* target = fn_7100d7c990(self->owner);
    auto* ai = static_cast<UnkCrsUpAI_l46a5f4*>(
        static_cast<base::reflection::ReflectedObject*>(self->owner->field_0x240));
    if (!ai || !fn_710009d50c(ai->refl_GetDynamicClass(), fn_710046ea2c()))
        return;
    owner = self->owner;
    void* actions = owner->field_0x220;
    if (!target || !actions)
        return;

    bool ready;
    if (self->params->vf_0x30(owner) > 0.0f &&
        fabsf(self->start_x - self->owner->field_0x44) >=
            self->params->vf_0x30(self->owner) + self->params->field_0xec) {
        ready = true;
    } else {
        f32 value = 0.0f;
        fn_71010fc68c(reinterpret_cast<UnkGoliathAI_b58a3*>(ai), &value);
        ready = value <= self->length + 120.0f;
    }

    owner = self->owner;
    f32 distance = fabsf(target->field_0x44 - owner->field_0x44);
    if (!ready) {
        if (ai->field_0x3f) {
            if (target->field_0x210) {
                if (!(distance < self->params->field_0xf4))
                    return;
            } else if (!(distance < self->params->field_0xf0)) {
                return;
            }
        } else {
            const base::math::Vector3 facing = Facing_l46a5f4(
                fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(owner->field_0x38)));
            const base::math::Vector3 to_target =
                Delta_l46a5f4(Position_l46a5f4(target), Position_l46a5f4(self->owner));
            owner = self->owner;
            if (Dot_l46a5f4(facing, to_target) < 0.0f) {
                if (!(distance > self->params->field_0xf8))
                    return;
            } else if (!(distance < self->params->field_0xf0)) {
                return;
            }
        }
    }

    if (distance < self->params->field_0xfc) {
        UnkSendAction(owner->field_0x220, 0xde6f5a5d963ca497, 0xf4061ff25a2163d6, 0,
                      base::global::timeline::AllLayers().bits);
        self->sent = true;
        return;
    }
    UnkSendAction(owner->field_0x220, 0x98c6fdc80e86d316, 0xf4061ff25a2163d6, 0,
                  base::global::timeline::AllLayers().bits);
    self->sent = true;
}
