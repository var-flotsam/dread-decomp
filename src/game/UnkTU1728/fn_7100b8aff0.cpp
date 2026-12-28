// Unit 1728 (timeline motion): seconds on an animation's clock turned into frames through its table of
// time keys, found by binary search, rounded to hundredths.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>
#include <cmath>

#include "game/UnkTU1728.h"
#include "game/UnkTimeline.h"
#include "types.h"

// The part of an animation's timing these conversions read.
struct UnkAnimClock_b8aff0 {
    u8 pad_0x0[0x24];
    s32 frame_count;
    f32 length;
    u8 pad_0x2c[0x2c];
    UnkTimeKeys keys;  // 0x58
};

// NON_MATCHING(functional): Operations differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
f32 fn_7100b8aff0(f32 seconds, const UnkAnimTiming* timing) {
    if (seconds == 0.0f)
        return 0.0f;
    auto* clock = reinterpret_cast<UnkAnimClock_b8aff0*>(const_cast<UnkAnimTiming*>(timing));
    if (clock->length == seconds)
        return (f32)clock->frame_count;
    UnkTimeKeys* keys = &clock->keys;
    f32 frames;
    if (keys->count == 1) {
        frames = GetTimeKeyAtGrowingWithDefaults(keys, 0)->frame_time * seconds;
    } else {
        // The first key past `seconds`; the one before it holds it.
        UnkTimeKey* after = std::lower_bound(keys->data, keys->data + keys->count, seconds,
                                             [](const UnkTimeKey& key, f32 value) { return key.frame <= value; });
        const UnkTimeKey& key = after[-1];
        frames = key.time + (seconds - key.frame) * key.frame_time;
    }
    return roundf(frames * 100.0f) / 100.0f;
}
