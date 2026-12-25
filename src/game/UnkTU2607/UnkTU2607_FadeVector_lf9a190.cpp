// Unit 2607 (tools/tu_map.py): the per-frame update of the environment fade's channel 0 (a vector of four): it
// advances the channel by the frame time, blends the value from its start to its end and gives it to the render
// manager.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVectorOps.h"
#include "game/UnkFadeChannel.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU315.h"
#include "types.h"

using base::math::UnkVector4D;

struct UnkEnvironmentFade;

void fn_7100f9a190(f32 dt, UnkEnvironmentFade* fade) {
    UnkFadeState* self = reinterpret_cast<UnkFadeState*>(fade);
    f32 t = self->Step(0, dt);
    UnkVector4D value = UnkFadeBlend(t, self->channel0.from, self->channel0.to);
    fn_7100219ef4(g_unk_7101d47300, &value.x, 0);
}
