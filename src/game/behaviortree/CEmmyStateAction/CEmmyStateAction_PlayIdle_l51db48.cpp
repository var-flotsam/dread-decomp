// behaviortree::CEmmyStateAction's unit (tools/tu_map.py unit 806): picks an animation by a random roll against
// the character class's thresholds (or fixed ones), in one of two sets by the movement's direction, and plays
// it on the actor's animation component.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdlib.h>
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCharacterMovement.h"
#include "game/CEmmyMovement.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActionSend.h"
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
    void* tracked;    // 0x218
    void* animation;  // 0x220
    u8 pad_0x228[0x18];
    UnkEmmyAI_l51db48* ai;  // 0x240
};

struct UnkEmmyStateAction_l51db48 {
    u8 pad_0x0[0x18];
    UnkEmmyActor_l51db48* actor;  // 0x18
};

// The movement's direction (vtable slot 0x280).
static inline base::math::Vector3 MovementDirection_l51db48(UnkEmmyMovement* movement) {
    return reinterpret_cast<base::math::Vector3 (*)(UnkEmmyMovement*)>(movement->vtable[0x280 / 8])(movement);
}

// The character class as an E.M.M.I.'s, or null when it is of another class.
static inline UnkCharClassEmmyAI_l51db48* CastToEmmyClass_l51db48(UnkCharClassEmmyAI_l51db48* char_class) {
    if (!char_class)
        return nullptr;
    return fn_710009d50c(char_class->vf_0x0(), fn_710051e010()) ? char_class : nullptr;
}

static inline f32 RandomRange_l51db48(f32 min, f32 max) {
    return (f32)((rand() & 0x7fff) * (1.0 / 32767.0)) * (max - min) + min;
}

bool fn_710051db48(UnkEmmyStateAction_l51db48* self) {
    UnkEmmyAI_l51db48* ai = self->actor->ai;
    if (!ai)
        return false;
    void* animation = self->actor->animation;
    if (!fn_710009d50c(ai->vf_0x0(), fn_710053b934()))
        return false;
    UnkCharClassEmmyAI_l51db48* char_class = CastToEmmyClass_l51db48(ai->char_class);
    if (animation == nullptr || char_class == nullptr)
        return false;

    bool first_set = true;
    UnkEmmyMovement* movement = self->actor->movement;
    if (movement && fn_710009d50c(movement->vf_0x0(), fn_710057134c())) {
        base::math::CVector2D flat;
        if (fn_71010cc3a4(movement) == 1) {
            first_set = fn_71005717d4(movement, movement->field_0x9e4) == 0;
        } else {
            base::math::Vector3 heading = MovementDirection_l51db48(movement);
            fn_710007b430(&flat, reinterpret_cast<const base::math::CVector3D*>(&heading));
            first_set = fn_71005717d4(movement, &flat) == 0;
        }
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

    return UnkSendAction(animation, hash, 0xf4061ff25a2163d6, 0, base::global::timeline::AllLayers().bits);
}
