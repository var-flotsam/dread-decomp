// From unit 47 of tools/tu_map.py (0x710006f390-0x7100070740, no class hint): the vibration thread's
// loop, which runs the nn::hid vibration nodes' sampling once per sample interval until the thread
// is told to stop. Holds fn_710006f390.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <nn/nn_TimeSpan.h>

#include "base/global/timeline/CEvent.h"
#include "base/input/UnkHidVibration.h"
#include "game/UnkTU0.h"
#include "types.h"

// The SDK's sample interval, an nn::TimeSpan in nanoseconds
// (nn::hid::VibrationNode::DefaultVibrationSampleInterval), named by its symbol: the stand-in class in
// base/input/UnkHidVibration.h has no static data.
extern const nn::TimeSpan g_DefaultVibrationSampleInterval asm("_ZN2nn3hid13VibrationNode30DefaultVibrationSampleIntervalE");

// The engine's clock: milliseconds since its start stamp (src/game_s1/fn_7100080c40.cpp).
struct UnkGfxFrameSource;
struct UnkTimer_7100080c40;
s64 GetMillisecondsSinceTimerStart(const UnkTimer_7100080c40* self);

struct UnkVibrationThread {
    u8 pad_0x0[0x1e4];
    s32 state;  // 3: stop (read with acquire ordering)
};

static inline s64 Now() { return GetMillisecondsSinceTimerStart(reinterpret_cast<const UnkTimer_7100080c40*>(g_unk_7101d47328)); }

// x / 1000000 written out as the high half of a 64x64-bit product built from 32-bit halves, which is
// how the original computes it (a plain division compiles to smulh).
static inline s64 DivideBy1000000(s64 x) {
    const u64 lo = static_cast<u32>(x);
    const s64 hi = x >> 32;
    const u64 mlo = 0xd7b634db;
    const u64 mhi = 0x431bde82;
    const s64 t = hi * static_cast<s64>(mlo) + static_cast<s64>((lo * mlo) >> 32);
    const s64 u = hi * static_cast<s64>(mhi);
    const u64 v = lo * mhi + static_cast<u32>(t);
    const s64 h = u + (t >> 32) + static_cast<s64>(v >> 32);
    return (h >> 18) + static_cast<s64>(static_cast<u64>(x) >> 63);
}

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

// The function-local static (the interval in milliseconds, computed once) and its guard.
struct UnkIntervalStatic_l06f390 {
    s64 interval;
    u64 guard;  // 0x8
};
extern UnkIntervalStatic_l06f390 g_unk_7101d583c0 __attribute__((visibility("hidden")));

static inline s64 IntervalMs() {
    UnkIntervalStatic_l06f390* state = &g_unk_7101d583c0;
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&state->guard), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&state->guard)) {
            state->interval = DivideBy1000000(g_DefaultVibrationSampleInterval.nanoseconds);
            __cxa_guard_release(&state->guard);
        }
    }
    return state->interval;
}

void fn_710006f390(UnkVibrationThread* self) {
    s64 last = Now();
    while (__atomic_load_n(&self->state, __ATOMIC_ACQUIRE) != 3) {
        s64 start = Now();
        if (start != last)
            nn::hid::VibrationNode::Update();
        const u64 spent = Now() - start;
        const u64 interval = IntervalMs();
        if (interval > spent)
            fn_7100066854(self, (s32)(interval - spent));
        last = start;
    }
}
