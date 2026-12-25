// CKraidNailMovementComponent's unit (929): after the base update, spins the nail about z at a rate
// that follows its speed, the way its velocity's x points.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CProjectileMovement.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkNailongThornMovement;

struct UnkNailOwner_l6066b4 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x3c0 - 0x94];
    bool dirty;  // 0x3c0
};

struct UnkNailClass_l6066b4 {
    u8 pad_0x0[0x134];
    f32 spin_rate;  // 0x134
};

struct UnkNailMovement_l6066b4 {
    u8 pad_0x0[0x30];
    UnkNailOwner_l6066b4* owner;  // 0x30
    u8 pad_0x38[0x4b8 - 0x38];
    base::math::Vector3 velocity;  // 0x4b8
    u8 pad_0x4c4[0x5d8 - 0x4c4];
    UnkNailClass_l6066b4* char_class;  // 0x5d8
};

// The value held between two bounds.
static inline f32 UnkClamp(f32 value, f32 low, f32 high) {
    if (value <= low)
        return low;
    return !(value >= high) ? value : high;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71006066b4(UnkNailMovement_l6066b4* self, f32 dt) {
    fn_7100ac3a78(reinterpret_cast<UnkNailongThornMovement*>(self), dt);
    base::math::Vector3 angle = self->owner->xform.GetAngle();
    const base::math::Vector3& v = self->velocity;
    f32 share = UnkClamp(__builtin_sqrtf(v.x * v.x + v.y * v.y + v.z * v.z), 0.0f, 1500.0f) / 1500.0f;
    f32 turn = dt * 6.2831855f;
    f32 rate = self->char_class->spin_rate;
    turn *= share;
    if (self->velocity.x < 0.0f)
        angle.z += rate * turn;
    else
        angle.z -= rate * turn;
    UnkNailOwner_l6066b4* owner = self->owner;
    owner->xform.SetAngle(angle);
    owner->dirty = true;
}
