// Unit 101: how loud a playing sound is at the listener's position: 1 when the sound doesn't fall off, otherwise a
// linear or an exponential fade between its two radii.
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

static inline bool HasFade(f32 outer, f32 inner) {
    return !(outer <= 0.0f || outer < inner);
}

static inline f32 Min(f32 v, f32 max) {
    return !(v >= max) ? v : max;
}

// What is left of the fade at `distance`; the two radii may be the same.
static inline f32 Fade(f32 distance, f32 inner, f32 outer) {
    if (outer + 0.001f >= inner && outer - 0.001f <= inner) {
        f32 fade = 1.0f - distance / outer;
        if (fade <= 0.0f)
            return 0.0f;
        return Min(fade, 1.0f);
    }
    f32 fade = 1.0f - (distance - inner) / (outer - inner);
    if (fade <= 0.0f)
        return 0.0f;
    return Min(fade, 1.0f);
}

f32 fn_7100105074(UnkSoundVoice_b56* voice, const f32* listener) {
    const auto* self = reinterpret_cast<const UnkFalloff_l105074*>(voice);
    f32 volume = 1.0f;
    if (self->enabled && HasFade(self->outer, self->inner)) {
        f32 distance =
            base::math::Distance(self->position, *reinterpret_cast<const base::math::CVector3D*>(listener));
        f32 fade = Fade(distance, self->inner, self->outer);
        if (self->curve == 1)
            volume = fade;
        else if (self->curve == 0)
            volume = expf(fade * 4.6051702f) * 0.01f;
    }
    return volume;
}
