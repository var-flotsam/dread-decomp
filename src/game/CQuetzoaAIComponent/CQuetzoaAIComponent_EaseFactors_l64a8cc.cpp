// CQuetzoaAIComponent unit: after the base update, eases the front-back and up-down factors towards the
// owner's normalized velocity and reports them to the owner's value bag.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "game/PropertyBag.h"
#include "types.h"
#include "game/CBossAIComponent.h"

using base::global::CStrId;
using base::math::CVector3D;

struct UnkBossAI_l3ae15c;

struct UnkQuetzoaBagOwner_l64a8cc {
    u8 pad_0x0[0x80];
    PropertyBag bag;  // 0x80
};

struct UnkQuetzoaMoveState_l64a8cc {
    u8 pad_0x0[0x10];
    s32 kind;  // 0x10
};

struct UnkQuetzoaMoveEntry_l64a8cc {
    u8 pad_0x0[0x10];
    UnkQuetzoaMoveState_l64a8cc* state;  // 0x10
};

struct UnkQuetzoaMoveSlot_l64a8cc {
    UnkQuetzoaMoveEntry_l64a8cc* entry;  // 0x0
    u8 pad_0x8[0x8];
    void* field_0x10;
};

struct UnkQuetzoaMover_l64a8cc {
    u8 pad_0x0[0xb0];
    UnkQuetzoaMoveSlot_l64a8cc* slot;  // 0xb0
};

struct UnkQuetzoaMovement_l64a8cc {
    u8 pad_0x0[0x40];
    CVector3D velocity;  // 0x40
    u8 pad_0x4c[0x7c - 0x4c];
    f32 scale;  // 0x7c

    CVector3D GetVelocity() const { return velocity; }
};

struct UnkQuetzoaOwner_l64a8cc {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x1f0 - 0x78];
    UnkQuetzoaMovement_l64a8cc* movement;  // 0x1f0
    u8 pad_0x1f8[0x220 - 0x1f8];
    UnkQuetzoaBagOwner_l64a8cc* bag_owner;  // 0x220
    u8 pad_0x228[0x298 - 0x228];
    UnkQuetzoaMover_l64a8cc* mover;  // 0x298
};

// The front-back factor and how fast it moves.
struct UnkQuetzoaFrontBack_l64a8cc {
    f32 value;
    f32 speed;
};

struct UnkQuetzoaAI_l64a8cc {
    u8 pad_0x0[0x30];
    UnkQuetzoaOwner_l64a8cc* owner;  // 0x30
    u8 pad_0x38[0x14ad0 - 0x38];
    UnkQuetzoaFrontBack_l64a8cc front_back;  // 0x14ad0
    f32 up_down;                              // 0x14ad8
};
static_assert(__builtin_offsetof(UnkQuetzoaAI_l64a8cc, up_down) == 0x14ad8, "layout");

inline s32 Sign_l64a8cc(f32 v) {
    return (v > 0.0f) - (v < 0.0f);
}

// Moves `value` towards `target` by at most `step`.
inline void Approach_l64a8cc(f32& value, const f32& target, f32 step) {
    if (target > value) {
        const f32 high = value + step;
        value = target < high ? target : high;
    } else {
        const f32 low = value - step;
        value = target > low ? target : low;
    }
}

inline f32 ClampSpeed(f32 speed) {
    const f32 limited = !(speed >= 4.0f) ? speed : 4.0f;
    if (speed <= 1.0f)
        return 1.0f;
    return limited;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710064a8cc(UnkQuetzoaAI_l64a8cc* self, f32 dt) {
    fn_71003ae15c(reinterpret_cast<UnkBossAI_l3ae15c*>(self), dt);
    UnkQuetzoaBagOwner_l64a8cc* bag_owner = self->owner->bag_owner;
    UnkQuetzoaMover_l64a8cc* mover = self->owner->mover;
    UnkQuetzoaMovement_l64a8cc* movement = self->owner->movement;
    if (!bag_owner || !mover || !movement)
        return;

    const CVector3D velocity = movement->GetVelocity();
    const f32 inv = base::math::InvLengthEps(velocity);
    const f32 dir_x = velocity.x * inv;
    const f32 dir_y = velocity.y * inv;
    const f32 facing = fn_710002614c(&self->owner->transform).m[2];
    f32 front_back = movement->scale * (dir_x * Sign_l64a8cc(facing));
    const f32 up_down = dir_y * movement->scale;
    UnkQuetzoaMoveSlot_l64a8cc* slot = mover->slot;
    if (slot->entry && slot->entry->state && slot->entry->state->kind == 2 && slot->field_0x10)
        front_back = front_back > 0.15f ? front_back : 0.15f;

    const f32 settle = dt * 0.5f;
    const f32 up_down_step = dt * 4.0f;
    UnkQuetzoaFrontBack_l64a8cc& factor = self->front_back;
    const f32 speed = ClampSpeed(__builtin_fabsf(factor.speed));
    factor.speed = speed;
    const f32 previous = factor.value;
    const f32 step = speed * dt;
    Approach_l64a8cc(factor.value, front_back, step);
    const f32 moved = (factor.value - previous) / step;
    factor.speed = moved + settle * Sign_l64a8cc(moved);
    Approach_l64a8cc(self->up_down, up_down, up_down_step);

    fn_710033187c(&bag_owner->bag, CStrId("FrontBackFactor", true), self->front_back.value);
    fn_710033187c(&bag_owner->bag, CStrId("UpDownFactor", true), self->up_down);
}
