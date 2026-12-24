// Unit 2607 (tools/tu_map.py): the per-frame update of the environment fade's channel 26 (a vector of four): it
// advances the channel by the frame time, blends the value from its start to its end and flags it.
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/math/CVectorOps.h"
#include "game/UnkFadeChannel.h"
#include "types.h"

using base::math::UnkVector4D;

struct UnkEnvironmentFade;

void fn_7100f9b038(f32 dt, UnkEnvironmentFade* fade) {
    UnkFadeState* self = reinterpret_cast<UnkFadeState*>(fade);
    f32 t = self->Step(26, dt);
    UnkVector4D value = UnkFadeBlend(t, self->channel26.from, self->channel26.to);
    Assign(self->channel26.now, value);
    self->channel26_changed = true;
}
