// Moves an analog-aim value toward the actor's current target: finds the aim-delta track on the
// actor's target, takes how far along it the actor is (or, without one, the gap between two
// stored values), and applies the change to the output signed by the track's direction.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/MovementStep.h"
#include "game/UnkAnimationComponent.h"
#include "types.h"

using UnkAimTarget = UnkAnimationComponent;

struct UnkAimActor_352240 {
    u8 pad_0x0[0x38];
    u8 field_0x38[8];
    u8 pad_0x40[0x1e0];
    UnkAimTarget* field_0x220;
};

struct UnkAimComponent_352240 {
    u8 pad_0x0[0x30];
    UnkAimActor_352240* field_0x30;
    u8 pad_0x38[0x638];
    f32 field_0x670;
    f32 field_0x674;
};

struct UnkAimOutput;

void fn_7100352240(UnkAimComponent_352240* self, UnkAimOutput* output) {
    MovementStep* out = reinterpret_cast<MovementStep*>(output);
    if (!self->field_0x30->field_0x220)
        return;
    UnkTrackQuery query = {fn_7100c50338(), nullptr, -1.0f};
    fn_710117b08c(self->field_0x30->field_0x220, &query);
    f32 delta;
    if (query.result) {
        f32 value = fn_7101177ea0(self->field_0x30->field_0x220, 0xf4061ff25a2163d6) - query.result->start;
        if (!(value > 0.0f))
            return;
        f32 hi = query.result->end;
        f32 total = self->field_0x670;
        delta = value * (total / (hi - query.result->start)) - self->field_0x674;
        if (delta + 0.001f >= 0.0f && delta - 0.001f <= 0.0f)
            return;
    } else {
        if (!(self->field_0x674 < self->field_0x670))
            return;
        if (fn_710117b348(self->field_0x30->field_0x220, fn_7100ceadf8()) &&
            fn_710117b348(self->field_0x30->field_0x220, fn_7100d2b3a8()))
            return;
        delta = self->field_0x670 - self->field_0x674;
    }
    f32 direction = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->field_0x30->field_0x38)).m[2];
    f32 sign = (direction > 0.0f) - (direction < 0.0f);
    out->full_displacement.x = delta * sign;
    out->displacement.x = delta * sign;
    self->field_0x674 = delta + self->field_0x674;
}
