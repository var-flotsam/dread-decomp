// base::animation::CBlendSpace1D's unit (unit 13): the blend's phase, recomputed when its dirty flag (bit 2
// of +0x40) is set: the weighted sum of each input source's vf_0x38, snapped up to the next whole number when
// within 0.01 of it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/animation/CBlendSpace1D.h"
#include "types.h"

struct UnkPhaseSource13 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual f32 vf_0x38(f32 at);
};

struct UnkPhaseTrack13 {
    u32 field_0x0;
    f32 length;
    UnkPhaseSource13* source;
};

struct UnkPhaseInput13 {
    f32 weight;
    UnkPhaseTrack13* track;
};

struct UnkPhaseBlend13 {
    u8 pad_0x0[0x8];
    UnkPhaseInput13 inputs[2];  // 0x8
    u8 pad_0x28[0x14];
    f32 phase;  // 0x3c
    u32 flags;  // 0x40
};
static_assert(__builtin_offsetof(UnkPhaseBlend13, flags) == 0x40, "UnkPhaseBlend13 layout");

static inline void AddPhase(f32& total, UnkPhaseInput13& input) {
    if (input.weight > 0.0f && input.track)
        total += input.track->source->vf_0x38(input.weight) * input.weight;
}

static inline bool IsNear(f32 a, f32 b, f32 tolerance) {
    f32 low = a - tolerance;
    f32 high = a + tolerance;
    return low <= b && high >= b;
}

static inline f32 SnapToCeil(f32 value) {
    f32 up = __builtin_ceilf(value);
    return IsNear(value, up, 0.01f) ? up : value;
}

f32 fn_7100007198(UnkPhaseBlend13* self) {
    fn_7100006e98(reinterpret_cast<UnkBlend13*>(self), 0);
    if (!(self->flags & 4))
        return self->phase;
    f32 total = 0.0f;
    self->flags &= ~4u;
    AddPhase(total, self->inputs[0]);
    AddPhase(total, self->inputs[1]);
    f32 phase = SnapToCeil(total);
    self->phase = phase;
    return phase;
}
