// CChozoRobotSoldierUppercutAttack's unit: the attack's update. After the base update, once (flag at +0x40) and
// while neither of two tracks is playing, it sends the owner's animation one of two requests when the target
// is in reach.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2702.h"
#include "game_s2/UnkSpitAttack.h"
#include "types.h"

struct UnkCrsUpHashed_l46a5f4 {
    u8 pad_0x0[0x30];
    u64 hash;
};

extern UnkCrsUpHashed_l46a5f4* g_unk_71726cbe80;  // reached through the GOT

struct UnkCrsUpParams_l46a5f4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual UnkCrsUpHashed_l46a5f4** vf_0x18(UnkActor* owner);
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

struct UnkCrsUpTarget_l46a5f4 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x210 - 0x68];
    void* field_0x210;
};

struct UnkCrsUpAttack_l46a5f4 {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x18];
    UnkCrsUpParams_l46a5f4* params;  // 0x28
    f32 field_0x30;
    u8 pad_0x34[0x8];
    f32 field_0x3c;
    bool sent;  // 0x40
};

// Sends an action; the flags and the layers each have an 8-byte slot of the caller's.
static inline void Send(void* animation, u64 hash, u32* flags, u32* layers) {
    *flags = 0;
    *layers = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(animation, hash, 0xf4061ff25a2163d6,
                                          reinterpret_cast<base::reflection::UnkReflTypeIdArg*>(flags),
                                          &g_action_blend_time_default, &g_anim_time_ref_start,
                                          reinterpret_cast<base::reflection::UnkReflTypeIdArg*>(layers));
}

// CLEANUP(steering): barrier: keeps the address of the owner member in a register across the calls
void fn_710046a5f4(UnkCrsUpAttack_l46a5f4* self, f32 dt) {
    fn_71003609a8(reinterpret_cast<UnkSpitAttack*>(self), dt);
    if (self->sent)
        return;
    UnkActor** slot = &self->owner;
    UnkActor* owner = *slot;
    // Keeps the member's address an operand of its own.
    asm("" : "+r"(slot));
    UnkAnimationComponent* animation = static_cast<UnkAnimationComponent*>(owner->field_0x220);
    if (!animation)
        return;
    if (fn_710117ae38(animation, (*self->params->vf_0x18(owner))->hash, false))
        return;
    if (fn_710117ae38(static_cast<UnkAnimationComponent*>((*slot)->field_0x220), g_unk_71726cbe80->hash, false))
        return;
    auto* target = reinterpret_cast<UnkCrsUpTarget_l46a5f4*>(fn_7100d7c990(*slot));
    auto* ai = static_cast<UnkCrsUpAI_l46a5f4*>(static_cast<base::reflection::ReflectedObject*>((*slot)->field_0x240));
    if (!ai || !fn_710009d50c(ai->refl_GetDynamicClass(), fn_710046ea2c()))
        return;
    owner = *slot;
    if (!target || !owner->field_0x220)
        return;

    f32 height;
    bool in_range;
    if (self->params->vf_0x30(owner) > 0.0f &&
        fabsf(self->field_0x30 - self->owner->field_0x44) >=
            self->params->vf_0x30(self->owner) + self->params->field_0xec) {
        in_range = true;
    } else {
        height = 0.0f;
        fn_71010fc68c(reinterpret_cast<UnkGoliathAI_b58a3*>(ai), &height);
        in_range = height <= self->field_0x3c + 120.0f;
    }

    owner = *slot;
    f32 distance = fabsf(target->x - owner->field_0x44);
    if (!in_range) {
        if (ai->field_0x3f) {
            if (target->field_0x210) {
                if (!(distance < self->params->field_0xf4))
                    return;
            } else if (!(distance < self->params->field_0xf0)) {
                return;
            }
        } else {
            const base::math::Matrix44& m =
                fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(owner->field_0x38));
            owner = self->owner;
            f32 dx = target->x - owner->field_0x44;
            f32 dy = target->y - owner->field_0x54;
            f32 dz = target->z - owner->field_0x64;
            if (m.m[2] * dx + m.m[6] * dy + m.m[10] * dz < 0.0f) {
                if (distance <= self->params->field_0xf8)
                    return;
            } else if (!(distance < self->params->field_0xf0)) {
                return;
            }
        }
    }

    void* sender = owner->field_0x220;
    switch (static_cast<int>(distance < self->params->field_0xfc)) {
    case 1:
        alignas(8) u32 near_flags;
        alignas(8) u32 near_layers;
        Send(sender, 0xde6f5a5d963ca497, &near_flags, &near_layers);
        break;
    default:
        alignas(8) u32 far_flags;
        alignas(8) u32 far_layers;
        Send(sender, 0x98c6fdc80e86d316, &far_flags, &far_layers);
        break;
    }
    self->sent = true;
}
