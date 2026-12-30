// Unit 169: evaluates two curves (sorted keys, Hermite between them) at a time and stores both results.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkCurve_l152c1c.h"
#include "types.h"

struct UnkVec2_710016d7c8;

struct UnkCurves2_l152c1c {
    f32 values[2];
    UnkCurve_l152c1c curves[2];
};

void fn_7100152c1c(UnkVec2_710016d7c8* out, f32 t) {
    UnkCurves2_l152c1c* self = reinterpret_cast<UnkCurves2_l152c1c*>(out);
    self->curves[0].Evaluate(t, self->values[0]);
    self->curves[1].Evaluate(t, self->values[1]);
}
