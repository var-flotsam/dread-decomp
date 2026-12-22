// Unit 2607: per-frame update of the environment fade's channel 5 (two colours, each float interleaved with
// its end value): advances the channel, blends and hands both to the render manager. Names and layouts are placeholders.
#include "base/math/CVector4D.h"
#include "game/UnkRenderManager.h"
#include "types.h"

using base::math::CVector4D;

struct UnkEnvironmentFade;

// The render manager's setters that take the two blended vectors (generated, src/lifted/).
void fn_71002192b0(UnkRenderManager* self, const CVector4D* value);
void fn_71002192bc(UnkRenderManager* self, const CVector4D* value);

struct UnkFadePair_f9a560 {
    f32 from;
    f32 to;

    f32 At(f32 t) const {
        const f32 end = to;
        if (t >= 1.0f)
            return end;
        if (t < 0.0f)
            return from;
        return from * (1.0f - t) + end * t;
    }
};

struct UnkFadeColor_f9a560 {
    UnkFadePair_f9a560 r;
    UnkFadePair_f9a560 g;
    UnkFadePair_f9a560 b;
    UnkFadePair_f9a560 a;
};

struct UnkFadeLayout_f9a560 {
    u8 pad_0x0[0xa4];
    UnkFadeColor_f9a560 field_0xa4;  // 0xa4
    UnkFadeColor_f9a560 field_0xc4;  // 0xc4
    u8 pad_0xe4[0x264];
    f32 progress[29];  // 0x348
    f32 duration[29];  // 0x3bc
    bool done[29];     // 0x430
};
static_assert(__builtin_offsetof(UnkFadeLayout_f9a560, progress) == 0x348, "placeholder layout");
static_assert(__builtin_offsetof(UnkFadeLayout_f9a560, done) == 0x430, "placeholder layout");

void fn_7100f9a560(f32 dt, UnkEnvironmentFade* fade) {
    UnkFadeLayout_f9a560* self = reinterpret_cast<UnkFadeLayout_f9a560*>(fade);
    f32 t;
    if (!(self->duration[5] <= 0.001f) &&
        !(t = dt / self->duration[5] + self->progress[5], self->progress[5] = t, t >= 0.99f)) {
        self->done[5] = false;
    } else {
        t = 1.0f;
        self->progress[5] = 1.0f;
        self->done[5] = true;
    }
    const UnkFadeColor_f9a560& first = self->field_0xa4;
    const UnkFadeColor_f9a560& second = self->field_0xc4;
    const f32 r0 = first.r.At(t);
    const f32 g0 = first.g.At(t);
    const f32 b0 = first.b.At(t);
    const f32 r1 = second.r.At(t);
    const f32 g1 = second.g.At(t);
    const f32 b1 = second.b.At(t);
    CVector4D value = {r0, g0, b0, first.a.to};
    fn_71002192b0(g_unk_7101d47300, &value);
    value = {r1, g1, b1, second.a.to};
    fn_71002192bc(g_unk_7101d47300, &value);
}
