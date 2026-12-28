// Scales a 4x4 matrix along y by `scale` (a default scale when it is not positive), then flips
// the sign of element [7].
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/tunable/CTunable.h"
#include "game/UnkTU178.h"
#include "types.h"

void fn_710015bf40(base::math::Matrix44* self, f32 scale) {
    if (!(scale > 0.0f))
        scale = fn_7100132fa0();
    base::math::CopyMatrix(self, fn_71000127c8(fn_7100079138(1.0f, scale, 1.0f), *self));
    self->m[7] = -self->m[7];
}
