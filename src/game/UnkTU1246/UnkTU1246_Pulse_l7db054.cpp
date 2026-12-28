// In the CEvacuationCountDown unit: fn_71007db054 reads three curves at the share of the countdown that has
// passed and, while the countdown pulses, sets the pulse colour's strength from a sine of a running phase.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU1246.h"
#include "game/UnkTU315.h"
#include "game/UnkTU53.h"
#include "types.h"

#include <math.h>

using base::math::CVector4D;

struct UnkCountDownTunables_ovb0259;

// The part of the tunable block this function reads: three ranges, each with its curve.
struct UnkPulseTunables_l7db054 {
    u8 pad_0x0[0x38];
    f32 total;  // 0x38
    u8 pad_0x3c[0x2c];
    f32 timer_min;  // 0x68
    f32 timer_max;  // 0x6c
    base::global::CStrId timer_curve;  // 0x70
    f32 speed_min;  // 0x78
    f32 speed_max;  // 0x7c
    base::global::CStrId speed_curve;  // 0x80
    f32 amplitude_min;  // 0x88
    f32 amplitude_max;  // 0x8c
    base::global::CStrId amplitude_curve;  // 0x90
};

struct UnkCountDown_ovb0259;

struct UnkPulseCountDown_l7db054 {
    u8 pad_0x0[0xc0];
    f32 elapsed;  // 0xc0
    u8 pad_0xc4[0x2d];
    bool pulsing;  // 0xf1
};

extern f32 g_unk_717271e8f4 __attribute__((visibility("hidden")));
extern f32 g_unk_7101a72d38 __attribute__((visibility("hidden")));
extern const u64 g_unk_710164ab18;

static inline f32 Lerp(f32 from, f32 to, f32 t) {
    if (t >= 1.0f)
        return to;
    if (t < 0.0f)
        return from;
    return (1.0f - t) * from + t * to;
}

void fn_71007db054(UnkCountDown_ovb0259* countdown, f32 dt) {
    auto* self = reinterpret_cast<UnkPulseCountDown_l7db054*>(countdown);
    auto* t = reinterpret_cast<UnkPulseTunables_l7db054*>(&g_tunable_evacuation_count_down);
    CVector4D other;
    other.x = 2.0f;
    other.y = 0.0f;
    other.z = 0.0f;
    other.w = 0.0f;
    CVector4D color;
    color.x = 1.0f;
    color.y = 1.0f;
    color.z = 1.0f;
    color.w = 0.0f;

    f32 share = self->elapsed / t->total;
    share = !(share <= 0.0f) ? (!(share >= 1.0f) ? share : 1.0f) : 0.0f;
    f32 v = fn_7100076020(share, t->timer_curve.Text());
    f32 timer = Lerp(t->timer_min, t->timer_max, v);
    v = fn_7100076020(share, t->speed_curve.Text());
    f32 speed = Lerp(t->speed_min, t->speed_max, v);
    v = fn_7100076020(share, t->amplitude_curve.Text());
    f32 amplitude = Lerp(t->amplitude_min, t->amplitude_max, v);

    if (self->pulsing) {
        fn_710007b518(&color, &other);
        g_unk_717271e8f4 = speed * dt + g_unk_717271e8f4;
        if (g_unk_7101a72d38 < 0.0f) {
            f32 strength = amplitude * sinf(g_unk_717271e8f4);
            if (strength <= -1.0f)
                color.w = -1.0f;
            else if (strength >= 1.0f)
                color.w = 1.0f;
            else
                color.w = strength;
            if (color.w < 0.0f) {
                g_unk_7101a72d38 = timer;
                color.w = 0.0f;
            }
        } else {
            g_unk_7101a72d38 -= dt;
            if (timer > 0.0f && g_unk_7101a72d38 < 0.0f)
                g_unk_717271e8f4 = 0.0f;
        }
    } else {
        g_unk_717271e8f4 = 0.0f;
    }
    fn_710021a0b4(g_unk_7101d47300, &g_unk_710164ab18, &color);
}
