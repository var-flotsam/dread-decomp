// Unit 2607 (tools/tu_map.py): the per-frame update of the environment fade's channel 28 (three floats, each beside
// its start and its end): it advances the channel by the frame time, blends the values and gives them to the render
// manager.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector4D.h"
#include "game/UnkRenderManager.h"
#include "types.h"

using base::math::CVector4D;

struct UnkEnvironmentFade;

// The render manager's setter that takes the blended floats (generated, src/lifted/).
char* fn_710021929c(char* p0, char* p1);

// A float faded from `from` to `to`.
struct UnkFadeFloat_lf9b170 {
    f32 now;
    f32 from;
    f32 to;
};

struct UnkFadeLayout_lf9b170 {
    u8 pad_0x0[0x320];
    UnkFadeFloat_lf9b170 channel28[3];  // 0x320
    bool field_0x344;
    u8 pad_0x345[0x3];
    f32 progress[29];  // 0x348
    f32 duration[29];  // 0x3bc
    bool done[29];     // 0x430
};
static_assert(__builtin_offsetof(UnkFadeLayout_lf9b170, done) == 0x430, "placeholder layout");

static inline f32 Blend(f32 from, f32 to, f32 t) {
    if (t >= 1.0f)
        return to;
    if (t < 0.0f)
        return from;
    return from * (1.0f - t) + to * t;
}

void fn_7100f9b170(f32 dt, UnkEnvironmentFade* fade) {
    UnkFadeLayout_lf9b170* self = reinterpret_cast<UnkFadeLayout_lf9b170*>(fade);
    bool finished = true;
    if (!(self->duration[28] <= 0.001f)) {
        self->progress[28] = dt / self->duration[28] + self->progress[28];
        finished = self->progress[28] >= 0.99f;
    }
    if (finished) {
        self->progress[28] = 1.0f;
        self->done[28] = true;
    } else {
        self->done[28] = false;
    }
    const f32 x = Blend(self->channel28[0].from, self->channel28[0].to, self->progress[28]);
    self->channel28[0].now = x;
    const f32 y = Blend(self->channel28[1].from, self->channel28[1].to, self->progress[28]);
    self->channel28[1].now = y;
    const f32 z = Blend(self->channel28[2].from, self->channel28[2].to, self->progress[28]);
    self->channel28[2].now = z;
    CVector4D value = {x, y, z, 0.0f};
    fn_710021929c(reinterpret_cast<char*>(g_unk_7101d47300), reinterpret_cast<char*>(&value));
    self->field_0x344 = false;
}
