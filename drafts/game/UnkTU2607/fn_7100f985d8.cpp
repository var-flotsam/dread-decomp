// Unit 2607: starts the fade of channel 9 of the render settings, a pair of floats, from the range
// the environment manager's current object has (or from the target when there is none).
// Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/reflection.h"
#include "game/UnkTU0.h"
#include "types.h"

struct UnkFadeRangeSource {
    u8 pad_0x0[0x7c];
    f32 low;
    f32 high;
};

struct UnkFadeRangeMid {
    u8 pad_0x0[0x78];
    UnkFadeRangeSource* source;
};

struct UnkFadeRangeHolder {
    u8 pad_0x0[0x140];
    UnkFadeRangeMid* mid;
};

struct UnkFadeEnvManager {
    u8 pad_0x0[0x498];
    UnkFadeRangeHolder* holder;
};

struct UnkFadeRangeSettings {
    u8 pad_0x0[0x16c];
    f32 from[2];
    f32 to[2];
    u8 pad_0x17c[0x1f0];
    f32 progress9;
    u8 pad_0x370[0x70];
    f32 duration9;
    u8 pad_0x3e4[0x55];
    bool done9;
};
static_assert(__builtin_offsetof(UnkFadeRangeSettings, progress9) == 0x36c, "placeholder layout");
static_assert(__builtin_offsetof(UnkFadeRangeSettings, duration9) == 0x3e0, "placeholder layout");
static_assert(__builtin_offsetof(UnkFadeRangeSettings, done9) == 0x439, "placeholder layout");

struct UnkFadeVec2 {
    f32 x;
    f32 y;
};

static inline bool NearlyZero(f32 time) {
    return time - 0.001f <= 0.0f && time + 0.001f >= 0.0f;
}

static inline UnkFadeEnvManager* GetFadeEnvManager() {
    if (!g_unk_7101d47368) {
        void* m = AllocateObject(0x4c8, 0x3f);
        fn_7100d8ced8(m);
        g_unk_7101d47368 = m;
    }
    return static_cast<UnkFadeEnvManager*>(g_unk_7101d47368);
}

void fn_7100f985d8(f32 time, UnkFadeRangeSettings* self, const UnkFadeVec2* to) {
    self->done9 = false;
    self->duration9 = time;
    self->progress9 = NearlyZero(time) ? 1.0f : 0.0f;
    UnkFadeRangeHolder* holder = GetFadeEnvManager()->holder;
    UnkFadeVec2 range;
    if (holder) {
        UnkFadeRangeSource* src = holder->mid->source;
        f32 a = src->low;
        f32 b = src->high;
        range.x = a < b ? a : b;
        range.y = a < b ? b : a + 0.001f;
    } else {
        range = *to;
    }
    self->from[0] = range.x;
    self->from[1] = range.y;
    self->to[0] = to->x;
    self->to[1] = to->y;
}
