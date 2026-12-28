// CHecathonPlanktonFXComponent (tools/tu_map.py unit 1271): resets the effect. Every point of the ten
// emitters gets a render instance of the emitter's model at the origin, then the flags at +0x1288, the
// four fade times and the layer toggle are set to their defaults.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/math/UnkZeroVector3.h"
#include "game/UnkPlanktonFX_l808234.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU315.h"
#include "game/UnkTU54.h"
#include "types.h"

void fn_710080d024(UnkPlanktonFX_l808234* self) {
    for (u32 i = 0; i < 10; ++i) {
        for (u32 j = 0; j < 17; ++j) {
            const base::math::Vector3& zero = reinterpret_cast<const base::math::Vector3&>(g_unk_710164779c);
            base::math::Matrix44 m = fn_71000791a8(zero, zero, zero);
            fn_7100219dd0(g_unk_7101d47300, reinterpret_cast<u64>(self->emitters.At(i).model), &m, 0, 1,
                          &self->emitters.At(i).points.At(j).handle, 0);
        }
    }
    self->field_0x1288 = true;
    self->stripActive = false;
    self->field_0x128a = false;
    self->fadeInTime = 0.1f;
    self->fadeOutTime = 0.1f;
    self->fadeInTimer = 0.1f;
    self->fadeOutTimer = 0.1f;
    self->toggle = 0;
}
