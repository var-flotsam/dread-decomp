// Unit 2607 (tools/tu_map.py): the per-frame update of the environment fade's channel 5 (two colours, each float
// beside the one it goes to): it advances the channel by the frame time, blends the colours and gives them to the
// render manager.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector4D.h"
#include "game/UnkRenderManager.h"
#include "types.h"

using base::math::CVector4D;

struct UnkEnvironmentFade;

// The render manager's setters that take the two blended colours (generated, src/lifted/).
char* fn_71002192b0(char* p0, char* p1);
char* fn_71002192bc(char* p0, char* p1);

// A float faded from `from` to `to`.
struct UnkFadePair_lf9a560 {
    f32 from;
    f32 to;
};

// A colour fade; the fourth component is not blended.
struct UnkFadeColour_lf9a560 {
    UnkFadePair_lf9a560 r;
    UnkFadePair_lf9a560 g;
    UnkFadePair_lf9a560 b;
    UnkFadePair_lf9a560 a;
};

struct UnkFadeLayout_lf9a560 {
    u8 pad_0x0[0xa4];
    UnkFadeColour_lf9a560 first;   // 0xa4
    UnkFadeColour_lf9a560 second;  // 0xc4
    u8 pad_0xe4[0x348 - 0xe4];
    f32 progress[29];  // 0x348
    f32 duration[29];  // 0x3bc
    bool done[29];     // 0x430
};
static_assert(__builtin_offsetof(UnkFadeLayout_lf9a560, progress) == 0x348, "placeholder layout");
static_assert(__builtin_offsetof(UnkFadeLayout_lf9a560, done) == 0x430, "placeholder layout");

static inline f32 Blend(f32 from, f32 to, f32 t) {
    if (t >= 1.0f)
        return to;
    if (t < 0.0f)
        return from;
    return from * (1.0f - t) + to * t;
}

static inline void SetFirstColour(UnkRenderManager* manager, f32 r, f32 g, f32 b, f32 a) {
    CVector4D colour = {r, g, b, a};
    fn_71002192b0(reinterpret_cast<char*>(manager), reinterpret_cast<char*>(&colour));
}

static inline void SetSecondColour(UnkRenderManager* manager, f32 r, f32 g, f32 b, f32 a) {
    CVector4D colour = {r, g, b, a};
    fn_71002192bc(reinterpret_cast<char*>(manager), reinterpret_cast<char*>(&colour));
}

void fn_7100f9a560(f32 dt, UnkEnvironmentFade* fade) {
    UnkFadeLayout_lf9a560* self = reinterpret_cast<UnkFadeLayout_lf9a560*>(fade);
    bool finished = true;
    if (!(self->duration[5] <= 0.001f)) {
        self->progress[5] = dt / self->duration[5] + self->progress[5];
        finished = self->progress[5] >= 0.99f;
    }
    if (finished) {
        self->progress[5] = 1.0f;
        self->done[5] = true;
    } else {
        self->done[5] = false;
    }
    const f32 r0 = Blend(self->first.r.from, self->first.r.to, self->progress[5]);
    const f32 g0 = Blend(self->first.g.from, self->first.g.to, self->progress[5]);
    const f32 b0 = Blend(self->first.b.from, self->first.b.to, self->progress[5]);
    const f32 r1 = Blend(self->second.r.from, self->second.r.to, self->progress[5]);
    const f32 g1 = Blend(self->second.g.from, self->second.g.to, self->progress[5]);
    const f32 b1 = Blend(self->second.b.from, self->second.b.to, self->progress[5]);
    SetFirstColour(g_unk_7101d47300, r0, g0, b0, self->first.a.to);
    SetSecondColour(g_unk_7101d47300, r1, g1, b1, self->second.a.to);
}
