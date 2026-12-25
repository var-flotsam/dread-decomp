// Unit 101: how loud a playing sound is at the listener's position: 1 when the sound doesn't fall off, otherwise a
// linear or an exponential fade between its two radii.
// Known from the later tries (which score lower only because everything is shifted): the first test matches as a
// helper HasFade(outer, inner) returning !(outer <= 0 || outer < inner); the near test and the two subtractions match
// as a helper Fraction(v, from, to) with a division of its own on each path: return v / to where to + 0.001 >= from
// and to - 0.001 <= from, else (v - from) / (to - from). Still open: the original branches on fade <= 0 where
// ours selects, and keeps the 1.0 result in s8 over the calls.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "types.h"

// As src/base/snd/UnkSoundVoicePlay_b56.cpp defines it.
struct UnkSoundVoice_b56;

struct UnkFalloff_l105074 {
    u8 pad_0x0[0x98];
    base::math::CVector3D position;  // 0x98
    u8 pad_0xa4[0x1c];
    s32 curve;  // 0xc0: 0 exponential, 1 linear
    u8 pad_0xc4[0x20];
    f32 outer;  // 0xe4: silent from here on
    f32 inner;  // 0xe8: full volume up to here
    u8 pad_0xec[0x33];
    bool enabled;  // 0x11f
};
static_assert(__builtin_offsetof(UnkFalloff_l105074, enabled) == 0x11f, "UnkFalloff_l105074 layout");

static inline f32 Clamp01(f32 v) {
    return v <= 0.0f ? 0.0f : (v >= 1.0f ? 1.0f : v);
}

f32 fn_7100105074(UnkSoundVoice_b56* voice, const f32* listener) {
    const auto* self = reinterpret_cast<const UnkFalloff_l105074*>(voice);
    f32 volume = 1.0f;
    if (self->enabled) {
        f32 outer = self->outer;
        f32 inner = self->inner;
        if (!(outer <= 0.0f || outer < inner)) {
            f32 distance =
                base::math::Distance(self->position, *reinterpret_cast<const base::math::CVector3D*>(listener));
            f32 range = self->outer;
            // The two radii may be the same.
            if (!(self->outer + 0.001f >= self->inner && self->outer - 0.001f <= self->inner)) {
                distance -= self->inner;
                range -= self->inner;
            }
            f32 fade = Clamp01(1.0f - distance / range);
            if (self->curve == 1)
                volume = fade;
            else if (self->curve == 0)
                volume = expf(fade * 4.6051702f) * 0.01f;
        }
    }
    return volume;
}
