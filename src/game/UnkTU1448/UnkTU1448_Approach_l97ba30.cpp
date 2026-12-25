// Unit 1448: copies the two integer fields of a grapple pose from a target pose and moves each of its three
// floats towards the target's by at most the tunable's rate times dt.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CSamusGrappleMovementState.h"
#include "types.h"

// The grapple movement tunable (g_tunable_samus_grapple_movement_state).
struct UnkGrappleTunable_l97ba30 {
    u8 pad_0x0[0x9c];
    f32 field_0x9c;
    f32 field_0xa0;
    f32 field_0xa4;
};

inline const UnkGrappleTunable_l97ba30& GrappleTunable() {
    return reinterpret_cast<const UnkGrappleTunable_l97ba30&>(g_tunable_samus_grapple_movement_state);
}

struct UnkGrapplePose_l97ba30 {
    u32 field_0x0;
    f32 field_0x4;
    f32 field_0x8;
    u32 field_0xc;
    f32 field_0x10;
};

// Moves `value` towards `target` by at most `step`.
inline void Approach(f32& value, const f32& target, f32 step) {
    if (target > value) {
        const f32 hi = step + value;
        value = target < hi ? target : hi;
    } else {
        const f32 lo = value - step;
        value = target > lo ? target : lo;
    }
}

void fn_710097ba30(UnkGrapplePose_l97ba30* self, const UnkGrapplePose_l97ba30* target, f32 dt) {
    self->field_0x0 = target->field_0x0;
    self->field_0xc = target->field_0xc;
    Approach(self->field_0x4, target->field_0x4, GrappleTunable().field_0x9c * dt);
    Approach(self->field_0x8, target->field_0x8, GrappleTunable().field_0xa0 * dt);
    Approach(self->field_0x10, target->field_0x10, GrappleTunable().field_0xa4 * dt);
}
