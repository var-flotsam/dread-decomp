// Unit 169: evaluates four curves (sorted keys, Hermite between them) at a time and stores the results.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkCurve_l152c1c.h"
#include "types.h"

struct UnkCurves4_l152e4c {
    f32 values[4];
    UnkCurve_l152c1c curves[4];
};

void fn_7100152e4c(UnkCurves4_l152e4c* self, f32 t) {
    self->curves[0].Evaluate(t, self->values[0]);
    self->curves[1].Evaluate(t, self->values[1]);
    self->curves[2].Evaluate(t, self->values[2]);
    self->curves[3].Evaluate(t, self->values[3]);
}
