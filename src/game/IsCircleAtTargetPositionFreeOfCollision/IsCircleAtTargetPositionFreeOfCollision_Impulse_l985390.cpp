// Unit 1454: tracks the swing from the input's swing value. Near the rest point (or when the swing turns
// against the current direction) it re-arms the swing; away from it, it starts a swing in the input's
// direction, or advances the running one's timer. Returns whether a swing is running within the tunable's
// time.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CSamusGrappleMovementState.h"
#include "game/UnkGrappleSwing_TU1454.h"
#include "game/UnkTU1454.h"
#include "types.h"

// The grapple movement tunable (g_tunable_samus_grapple_movement_state).
struct UnkGrappleTunable_l985390 {
    u8 pad_0x0[0x58];
    f32 max_time;  // 0x58
};

static inline const UnkGrappleTunable_l985390& GrappleTunable() {
    return reinterpret_cast<const UnkGrappleTunable_l985390&>(g_tunable_samus_grapple_movement_state);
}

static inline bool NearRest(f32 v) {
    f32 low = v - 0.1f;
    f32 high = v + 0.1f;
    return high >= 0.0f && low <= 0.0f;
}

bool fn_7100985390(UnkGrappleSwing_TU1454* self, const UnkGrappleInput_TU1454* input,
                   const UnkGrappleRope_TU1454* rope, const f32* dt) {
    if (NearRest(input->field_0x4) || input->field_0x4 * self->dir < 0.0f) {
        self->active = true;
        self->dir = 0.0f;
        self->mode = 0;
        self->timer = 0.0f;
    }
    f32 v = input->field_0x4;
    if (!NearRest(v) && self->active) {
        if (self->mode == 0 || self->timer <= GrappleTunable().max_time) {
            switch (self->mode) {
            case 1:
                if (self->delay > 0.0f)
                    self->delay -= *dt;
                else
                    self->timer += *dt;
                break;
            case 2:
                if (rope->field_0x48 && rope->field_0x49)
                    self->active = false;
                else
                    self->timer += *dt;
                break;
            case 0: {
                f32 sign = static_cast<f32>((v > 0.0f) - (v < 0.0f));
                if ((rope->field_0x49 && rope->field_0x48) || v * rope->field_0x0 >= 0.0f) {
                    fn_7100984e54(self, rope, sign, 1);
                } else {
                    if (v * rope->field_0x3c >= 0.0f) {
                        self->active = false;
                        self->mode = 1;
                    } else {
                        self->mode = 2;
                        self->active = true;
                    }
                    self->dir = sign;
                    self->timer = 0.0f;
                    self->delay = 0.0f;
                }
                break;
            }
            }
        } else {
            self->active = false;
        }
    }
    return self->mode != 0 && self->active && self->timer <= GrappleTunable().max_time;
}
