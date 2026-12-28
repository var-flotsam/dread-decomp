// Unit 1448 (tools/tu_map.py): moves a grapple pose towards a target one, copying its two integer fields and
// stepping each of its three floats towards the target's by at most the tunable's rate times dt.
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

static inline const UnkGrappleTunable_l97ba30& GrappleTunable() {
    return reinterpret_cast<const UnkGrappleTunable_l97ba30&>(g_tunable_samus_grapple_movement_state);
}

struct UnkGrapplePose_l97ba30 {
    u32 field_0x0;
    f32 field_0x4;
    f32 field_0x8;
    u32 field_0xc;
    f32 field_0x10;
};

// Steps `cur` towards `target` by at most `step`.
static inline void StepTowards(f32& cur, f32 step, const f32& target) {
    f32 to = target;
    f32 from = cur;
    f32 lo = from - step;
    f32 hi = from + step;
    f32 down = to > lo ? to : lo;
    f32 up = to < hi ? to : hi;
    cur = to <= from ? down : up;
}

void fn_710097ba30(UnkGrapplePose_l97ba30* self, const UnkGrapplePose_l97ba30* target, f32 dt) {
    self->field_0x0 = target->field_0x0;
    self->field_0xc = target->field_0xc;
    StepTowards(self->field_0x4, GrappleTunable().field_0x9c * dt, target->field_0x4);
    StepTowards(self->field_0x8, GrappleTunable().field_0xa0 * dt, target->field_0x8);
    StepTowards(self->field_0x10, GrappleTunable().field_0xa4 * dt, target->field_0x10);
}
