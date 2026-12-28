// CAction's unit (timeline motion): applies the motion an action makes from `time` over `step` seconds, when it has one
// of the motions asked for. An action that loops goes on from its start with what is left of the step.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>
#include <cmath>

#include "../../game_s7/UnkIter.h"
#include "base/math/IsNear.h"
#include "game/UnkStruct_71007142e8.h"
#include "game/UnkTU1134.h"
#include "game/UnkTU1141.h"
#include "game/UnkTU1728.h"
#include "game/UnkTimeline.h"
#include "types.h"

// The part of an action the motion reads.
struct UnkActionClock_lb8b0dc {
    u8 pad_0x0[0x14];
    s32 loop;  // 0x14: 1, looping
    u8 pad_0x18[0xc];
    s32 frame_count;  // 0x24
    f32 length;       // 0x28
    u8 pad_0x2c[0x8];
    u32 motions;  // 0x34: bit 0, has a first motion; bit 1, has a second
    u8 pad_0x38[0x20];
    UnkTimeKeys keys;  // 0x58
};
static_assert(__builtin_offsetof(UnkActionClock_lb8b0dc, keys) == 0x58, "layout");

using KeyIter = UnkIter<UnkTimeKey>;

static inline KeyIter Begin(const UnkTimeKeys& keys) {
    return KeyIter{keys.data};
}
static inline KeyIter End(const UnkTimeKeys& keys) {
    return KeyIter{keys.data + keys.count};
}

static inline bool Differs(f32 a, f32 b) {
    return !IsNear(a, b);
}

// `value`, or `target` when it is as good as there.
static inline f32 SnapTo(f32 value, f32 target) {
    return Differs(value, target) ? value : target;
}

// The frame at `seconds`, rounded to hundredths.
static inline f32 FrameAt(UnkActionClock_lb8b0dc* self, f32 seconds) {
    if (seconds == 0.0f)
        return 0.0f;
    if (self->length == seconds)
        return static_cast<f32>(self->frame_count);
    UnkTimeKeys* keys = &self->keys;
    f32 frames;
    if (keys->count == 1) {
        frames = seconds * GetTimeKeyAtGrowingWithDefaults(keys, 0)->frame_time;
    } else {
        // The first key past `seconds`; the one before it holds it.
        KeyIter after = std::lower_bound(Begin(*keys), End(*keys), seconds,
                                         [](const UnkTimeKey& key, f32 value) { return key.frame <= value; });
        const UnkTimeKey& key = *(after - 1);
        frames = key.time + (seconds - key.frame) * key.frame_time;
    }
    return roundf(frames * 100.0f) / 100.0f;
}

void fn_7100b8b0dc(UnkTimeline* timeline, void* target, UnkMotionTracks* tracks, const u32* flags, f32 time,
                   f32 step) {
    if (step == 0.0f)
        return;
    UnkActionClock_lb8b0dc* self = reinterpret_cast<UnkActionClock_lb8b0dc*>(timeline);
    const u32 wanted = *flags;
    const u32 has = self->motions;
    if (!(((wanted & 2) && (has & 1)) || ((wanted & 4) && (has & 2))))
        return;

    for (;;) {
        f32 end = step + time;
        if (self->loop != 1)
            end = SnapTo(end, self->length);
        const bool past_end = end > self->length;
        const bool wraps = self->loop == 1 && past_end;
        const f32 stop = past_end ? self->length : end;

        UnkStruct_71007142e8 motion;
        fn_71007142e8(&motion);
        const f32 from = FrameAt(self, time);
        const f32 to = FrameAt(self, stop);
        fn_7100b8b3bc(timeline, &motion, tracks, flags, from, to);
        fn_7100714808(target, reinterpret_cast<UnkStruct_71007142e8_ovb0257*>(&motion), 1);
        if (!wraps)
            return;

        step = SnapTo((end - time) - (stop - time), 0.0f);
        time = 0.0f;
    }
}
