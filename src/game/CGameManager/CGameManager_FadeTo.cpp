// CGameManager unit: starts the curve at +0x650 from the current value (+0x6a4) towards `target`
// over `duration` with the modifiers in g_empty_rnt_string, takes the target at once when the duration
// is 0, then runs fn_7100df6688.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/UnkTimedCurve.h"
#include "game/UnkTU2553.h"
#include "types.h"


struct UnkGameManagerFade {
    u8 pad_0x0[0x650];
    UnkTimedCurve curve;  // 0x650
    u8 pad_0x6a0[0x6a4 - 0x650 - sizeof(UnkTimedCurve)];
    f32 value;  // 0x6a4
};

void fn_7100df6688(UnkGameManagerFade* self);

void fn_7100df6c78(UnkGameManagerFade* self, f32 target, f32 duration) {
    UnkTimedCurve* curve = &self->curve;
    fn_7100075f78(self->value, target, duration, curve, &g_empty_rnt_string);
    if (duration == 0.0f)
        self->value = target;
    fn_7100df6688(self);
}
