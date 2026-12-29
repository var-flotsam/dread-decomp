// CDemolitionBlockLifeComponent unit (tools/tu_map.py, unit 1374): a colour interpolated over time (fn_71008c6b0c: adds
// the time, then sets the current colour to start + (target - start) * min(elapsed / duration, 1), or to the target once
// the time is up, and returns it). The component update fn_71008c69a4 steps it while it differs from its target.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVectorOps.h"
#include "game/ColorLerp.h"
#include "types.h"

using base::math::UnkVector4D;

struct UnkColorLerp_A4_b75;

UnkVector4D fn_71008c6b0c(UnkColorLerp_A4_b75* self, f32 dt) {
    ColorLerp* lerp = reinterpret_cast<ColorLerp*>(self);
    f32 t = lerp->elapsed + dt;
    lerp->elapsed = t;
    if (t < lerp->duration) {
        t = t / lerp->duration;
        f32 k = t > 1.0f ? 1.0f : t;
        Assign(lerp->current, lerp->start + (lerp->target - lerp->start) * k);
    } else {
        Assign(lerp->current, lerp->target);
    }
    return *static_cast<UnkVector4D*>(&lerp->current);
}
