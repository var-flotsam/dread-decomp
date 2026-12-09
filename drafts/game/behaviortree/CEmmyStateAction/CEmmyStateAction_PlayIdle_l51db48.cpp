// behaviortree::CEmmyStateAction's unit (tools/tu_map.py unit 806): picks one of three animations by a random
// roll against the character class's thresholds (or fixed ones), in one of two sets by the movement's
// direction, and plays it on the actor's animation component. Names and layouts are placeholders.
#include <stdlib.h>
#include "../../../../src/game_s2/UnkSpitSend.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCharacterMovement.h"
#include "game/CEmmyMovement.h"
#include "game/CEnemyMovement.h"
#include "types.h"

struct UnkEmmyStateParams_l51db48 {
    u8 pad_0x0[0x174];
    f32 near_distance;  // 0x174
    f32 second_chance;  // 0x178
    f32 first_chance;   // 0x17c
};

struct UnkCharClassEmmyAI_l51db48 {
    void** vtable;

    const base::reflection::CClass* vf_0x0() {
        return reinterpret_cast<const base::reflection::CClass* (*)(UnkCharClassEmmyAI_l51db48*)>(vtable[0])(this);
    }
    UnkEmmyStateParams_l51db48* vf_0xd8() {
        return reinterpret_cast<UnkEmmyStateParams_l51db48* (*)(UnkCharClassEmmyAI_l51db48*)>(vtable[0xd8 / 8])(this);
    }
};

struct UnkEmmyAI_l51db48 {
    void** vtable;
    u8 pad_0x8[0x8];
    UnkCharClassEmmyAI_l51db48* char_class;  // 0x10

    const base::reflection::CClass* vf_0x0() {
        return reinterpret_cast<const base::reflection::CClass* (*)(UnkEmmyAI_l51db48*)>(vtable[0])(this);
    }
};

struct UnkEmmyTarget_l51db48 {
    u8 pad_0x0[0x54];
    f32 distance;  // 0x54
};

struct UnkEmmyActor_l51db48 {
    u8 pad_0x0[0x1b8];
    UnkEmmyTarget_l51db48* target;  // 0x1b8
    u8 pad_0x1c0[0x30];
    UnkEmmyMovement* movement;  // 0x1f0
    u8 pad_0x1f8[0x20];
    void* tracked;  // 0x218
    void* animation;  // 0x220
    u8 pad_0x228[0x18];
    UnkEmmyAI_l51db48* ai;  // 0x240
};

struct UnkEmmyStateAction_l51db48 {
    u8 pad_0x0[0x18];
    UnkEmmyActor_l51db48* actor;  // 0x18
};

// The movement's direction (vtable slot 0x280).
inline base::math::Vector3 MovementDirection_l51db48(UnkEmmyMovement* movement) {
    return reinterpret_cast<base::math::Vector3 (*)(UnkEmmyMovement*)>(movement->vtable[0x280 / 8])(movement);
}

inline f32 RandomRange_l51db48(f32 min, f32 max) {
    return (f32)((rand() & 0x7fff) * (1.0 / 32767.0)) * (max - min) + min;
}

// The direction flattened to two components, written to `out`.
inline base::math::CVector2D* Flatten_l51db48(base::math::CVector2D* out, const base::math::Vector3& v) {
    fn_710007b430(out, reinterpret_cast<const base::math::CVector3D*>(&v));
    return out;
}

bool fn_710051db48(UnkEmmyStateAction_l51db48* self) {
    UnkEmmyAI_l51db48* ai = self->actor->ai;
    UnkCharClassEmmyAI_l51db48* char_class = nullptr;
    void* animation = nullptr;
    if (ai) {
        animation = self->actor->animation;
        if (fn_710009d50c(ai->vf_0x0(), fn_710053b934())) {
            char_class = ai->char_class;
            if (char_class)
                char_class = fn_710009d50c(char_class->vf_0x0(), fn_710051e010()) ? char_class : nullptr;
        }
    }
    if (!animation || !char_class)
        return false;

    // The request's mode and track mask, filled in once the animation is picked.
    base::reflection::UnkReflTypeIdArg mode;
    base::reflection::UnkReflTypeIdArg mask;
    bool first_set = true;
    UnkEmmyMovement* movement = self->actor->movement;
    if (movement && fn_710009d50c(movement->vf_0x0(), fn_710057134c())) {
        base::math::CVector2D flat;
        void* direction = fn_71010cc3a4(movement) == 1 ? static_cast<void*>(movement->field_0x9e4)
                                                       : Flatten_l51db48(&flat, MovementDirection_l51db48(movement));
        first_set = fn_71005717d4(movement, direction) == 0;
    }

    u64 hash;
    if (fn_7100979ef0(self->actor->tracked)) {
        hash = 0x0f6a0cdc9ef61a2e;
    } else {
        f32 roll = RandomRange_l51db48(0.0f, 1.0f);
        f32 distance = self->actor->target->distance;
        s32 pick;
        if (distance < char_class->vf_0xd8()->near_distance) {
            if (roll < char_class->vf_0xd8()->first_chance)
                pick = 0;
            else if (roll < char_class->vf_0xd8()->first_chance + char_class->vf_0xd8()->second_chance)
                pick = 1;
            else
                pick = 2;
        } else {
            if (roll < 0.33f)
                pick = 0;
            else if (roll < 0.66f)
                pick = 1;
            else
                pick = 2;
        }
        if (pick == 0)
            hash = first_set ? 0xb3d4f216e114a0fb : 0x1775665f6117ac2e;
        else if (pick == 1)
            hash = first_set ? 0x6a964d92bfac14b2 : 0x496b3418fde39a0d;
        else
            hash = first_set ? 0x254a95733f0ceeb0 : 0x624dc0a1495c19ac;
    }

    mode.id = 0;
    mask.id = base::global::timeline::AllLayers().bits;
    return CAnimationComponent_SendActionToTrack(animation, hash, 0xf4061ff25a2163d6, &mode, &g_action_blend_time_default,
                                                 &g_anim_time_ref_start, &mask);
}
