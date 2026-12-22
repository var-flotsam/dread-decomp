// From unit 2607 of tools/tu_map.py: advances the environment fade's channel 28 (three floats) by the frame time,
// blends its start and end values and hands the result to the render manager. Names and layouts are placeholders.
#include "base/math/CVector4D.h"
#include "game/UnkRenderManager.h"
#include "types.h"

using base::math::CVector4D;

struct UnkEnvironmentFade;

// The render manager's setter that takes the blended three floats (generated, src/lifted/).
char* fn_710021929c(char* p0, char* p1);

struct UnkFadeFloat_f9b170 {
    f32 now;
    f32 from;
    f32 to;
};

struct UnkFadeLayout_f9b170 {
    u8 pad_0x0[0x320];
    UnkFadeFloat_f9b170 f28[3];  // 0x320
    bool flag_0x344;
    u8 pad_0x345[0x3];
    f32 progress[29];  // 0x348
    f32 duration[29];  // 0x3bc
    bool done[29];     // 0x430
};
static_assert(__builtin_offsetof(UnkFadeLayout_f9b170, progress) == 0x348, "placeholder layout");
static_assert(__builtin_offsetof(UnkFadeLayout_f9b170, done) == 0x430, "placeholder layout");

inline f32 UnkBlend_f9b170(f32 from, f32 to, f32 t) {
    if (t >= 1.0f) {
        return to;
    }
    if (t < 0.0f) {
        return from;
    }
    return from * (1.0f - t) + to * t;
}

void fn_7100f9b170(f32 dt, UnkEnvironmentFade* fade) {
    UnkFadeLayout_f9b170* self = reinterpret_cast<UnkFadeLayout_f9b170*>(fade);
    f32 t;
    bool finished = true;
    if (!(self->duration[28] <= 0.001f)) {
        t = dt / self->duration[28] + self->progress[28];
        self->progress[28] = t;
        finished = t >= 0.99f;
    }
    if (finished) {
        t = 1.0f;
        self->progress[28] = 1.0f;
        self->done[28] = true;
    } else {
        self->done[28] = false;
    }
    const f32 x = UnkBlend_f9b170(self->f28[0].from, self->f28[0].to, t);
    self->f28[0].now = x;
    const f32 y = UnkBlend_f9b170(self->f28[1].from, self->f28[1].to, t);
    self->f28[1].now = y;
    const f32 z = UnkBlend_f9b170(self->f28[2].from, self->f28[2].to, t);
    self->f28[2].now = z;
    CVector4D value = {x, y, z, 0.0f};
    fn_710021929c(reinterpret_cast<char*>(g_unk_7101d47300), reinterpret_cast<char*>(&value));
    self->flag_0x344 = false;
}
