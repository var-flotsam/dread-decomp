// Unit 2607 (tools/tu_map.py): starts the environment fade's channel 9, a range of two floats, from the range the
// environment manager's light object has now (from where it goes when there is none).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/reflection.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2607.h"
#include "types.h"

using base::math::CVector2D;

constexpr u32 kFadeChannels = 29;

struct UnkFadeLayout_lf985d8 {
    u8 pad_0x0[0x16c];
    CVector2D from9;  // 0x16c
    CVector2D to9;    // 0x174
    u8 pad_0x17c[0x348 - 0x17c];
    f32 progress[kFadeChannels];  // 0x348
    f32 duration[kFadeChannels];  // 0x3bc
    bool done[kFadeChannels];     // 0x430
};
static_assert(__builtin_offsetof(UnkFadeLayout_lf985d8, progress) == 0x348, "UnkFadeLayout_lf985d8 placeholder layout");
static_assert(__builtin_offsetof(UnkFadeLayout_lf985d8, done) == 0x430, "UnkFadeLayout_lf985d8 placeholder layout");

// A 2D vector returned in memory (its copy constructor is user-provided).
struct UnkFadeRange_lf985d8 {
    f32 x;
    f32 y;

    UnkFadeRange_lf985d8(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkFadeRange_lf985d8(const UnkFadeRange_lf985d8& other) : x(other.x), y(other.y) {}
};

// The light object's range, which may be stored the wrong way round.
struct UnkLightRange_lf985d8 {
    u8 pad_0x0[0x7c];
    f32 low;   // 0x7c
    f32 high;  // 0x80
};

struct UnkLightInner_lf985d8 {
    u8 pad_0x0[0x78];
    UnkLightRange_lf985d8* range;  // 0x78
};

struct UnkLight_lf985d8 {
    u8 pad_0x0[0x140];
    UnkLightInner_lf985d8* inner;  // 0x140
};

struct UnkEnvManager_lf985d8 {
    u8 pad_0x0[0x498];
    UnkLight_lf985d8* light;  // 0x498
};

static inline bool NearlyZero(f32 time) {
    return time - 0.001f <= 0.0f && time + 0.001f >= 0.0f;
}

static inline UnkEnvManager_lf985d8* EnvironmentManager() {
    void* manager = g_unk_7101d47368;
    if (!manager) {
        manager = AllocateObject(0x4c8, 0x3f);
        fn_7100d8ced8(manager);
        g_unk_7101d47368 = manager;
    }
    return static_cast<UnkEnvManager_lf985d8*>(manager);
}

// The range the light object has now, the lower end first; `to` without a light.
static inline UnkFadeRange_lf985d8 CurrentRange(const UnkLight_lf985d8* light, const CVector2D* to) {
    if (light) {
        const UnkLightRange_lf985d8* range = light->inner->range;
        const f32 low = range->low;
        const f32 high = range->high;
        return UnkFadeRange_lf985d8(low < high ? low : high, low < high ? high : low + 0.001f);
    }
    return UnkFadeRange_lf985d8(to->x, to->y);
}

void fn_7100f985d8(f32 time, UnkEnvironmentFade* fade, const CVector2D* to) {
    UnkFadeLayout_lf985d8* self = reinterpret_cast<UnkFadeLayout_lf985d8*>(fade);
    self->done[9] = false;
    self->duration[9] = time;
    self->progress[9] = NearlyZero(time) ? 1.0f : 0.0f;

    const UnkFadeRange_lf985d8 from = CurrentRange(EnvironmentManager()->light, to);
    self->from9.x = from.x;
    self->from9.y = from.y;
    self->to9.x = to->x;
    self->to9.y = to->y;
}
