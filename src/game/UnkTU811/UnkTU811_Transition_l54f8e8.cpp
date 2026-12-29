// Unit 811 (CEmmyAIComponent hint): takes a pending state change once the target point is within the tuned
// range of the enemy movement, or lies directly behind it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CEnemyMovement.h"
#include "types.h"

struct UnkRanges_l54f8e8 {
    u8 pad_0x0[0x194];
    f32 field_0x194;
    f32 field_0x198;
};

struct UnkContext_l54f8e8 {
    void** vtable;
    UnkRanges_l54f8e8* Ranges() {
        return reinterpret_cast<UnkRanges_l54f8e8* (*)(UnkContext_l54f8e8*)>(vtable[0xd8 / 8])(this);
    }
};

struct UnkMovement_l54f8e8 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x974 - 0x8];
    base::math::CVector2D position;  // 0x974
    u8 pad_0x97c[0x9dc - 0x97c];
    base::math::CVector2D direction;  // 0x9dc
};

struct UnkOwner_l54f8e8 {
    u8 pad_0x0[0x1f0];
    UnkMovement_l54f8e8* movement;
};

struct UnkTransition_l54f8e8 {
    bool pending;
    s32 state;     // 0x4
    s32 next;      // 0x8
    s32 previous;  // 0xc
    base::math::CVector2D target;  // 0x10
    UnkContext_l54f8e8* context;  // 0x18
};

struct UnkEmmyAI_l54f8e8 {
    u8 pad_0x0[0x30];
    UnkOwner_l54f8e8* owner;
    u8 pad_0x38[0x29ec8 - 0x38];
    UnkTransition_l54f8e8 transition;  // 0x29ec8
};

struct UnkEmmyAI_l55aaa0;
void fn_710055aaa0(UnkEmmyAI_l55aaa0* self, bool mode, u32* arg);

inline bool IsNear_l54f8e8(f32 a, f32 b) {
    return b - 0.1f <= a && b + 0.1f >= a;
}

inline f32 Square_l54f8e8(f32 v) {
    return v * v;
}

void fn_710054f8e8(UnkEmmyAI_l54f8e8* self) {
    UnkTransition_l54f8e8& transition = self->transition;
    if (!transition.pending)
        return;
    UnkMovement_l54f8e8* movement = self->owner->movement;
    if (!movement || !fn_710009d50c(movement->refl_GetDynamicClass(), fn_71010c74e0()) ||
        fn_71010cc3a4(movement) != 1)
        return;

    const base::math::CVector2D position = movement->position;
    s32 state = transition.state;
    UnkRanges_l54f8e8* ranges = transition.context->Ranges();
    base::math::CVector2D delta = transition.target - position;
    f32 range = state == 1 ? ranges->field_0x198 : ranges->field_0x194;
    f32 distance_sq = Square_l54f8e8(transition.target.x - position.x) +
                      Square_l54f8e8(transition.target.y - position.y);

    u32 mode;
    if (distance_sq < 1000000.0f && !(distance_sq < Square_l54f8e8(range))) {
        const f32 dot = Dot(delta, movement->direction);
        if (!(dot < 0.0f && IsNear_l54f8e8(distance_sq, Square_l54f8e8(dot))))
            return;
        mode = 0;
    } else {
        if (!(distance_sq < Square_l54f8e8(range)))
            return;
        mode = 1;
    }

    transition.pending = false;
    transition.previous = transition.state;
    transition.state = transition.next;
    fn_710055aaa0(reinterpret_cast<UnkEmmyAI_l55aaa0*>(self), mode, nullptr);
}
