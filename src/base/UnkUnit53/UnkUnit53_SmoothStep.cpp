// tools/tu_map.py unit 53 (0x7100075f78-0x71000769f0): the cubic smooth step 3t^2 - 2t^3.
// Inferred names, layouts and comments are unchecked unless marked.
#include "types.h"

f32 SmoothStepCubic(f32 t) {
    return t * 3.0f * t + t * -2.0f * t * t;
}
