// Per-frame step of the charge: sets the rate at +0x7c (as fn_7100502628 does), runs the two update
// helpers, then moves the charge at +0x5dc toward the tunable's limit by 100 per second (via
// fn_71005026d0, capped at the limit); nothing to do when the charge is already there.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CEmmyWaveMovementComponent.h"
#include "game/CProjectileMovement.h"
#include "game_s2/UnkChargeComponent.h"

void fn_71005028e4(UnkChargeComponent* self, f32 time) {
    f32 rate = self->field_0x579 ? g_tunable_emmy_ai_component.field_0xac : g_tunable_emmy_ai_component.field_0xa8;
    self->field_0x7c = rate * self->field_0x5f8 / self->field_0x5d0->field_0xd4;
    fn_7100ac38fc(self);
    fn_7100ac40fc(self, time);
    f32 current = self->field_0x5dc;
    f32 limit = g_tunable_emmy_ai_component.field_0xa0;
    if (current != limit) {
        f32 next = time * 100.0f + current;
        CEmmyWaveMovementComponent_SetSizeAndRescaleShapeAndFX(self, 0, next > limit ? limit : next);
    }
}
