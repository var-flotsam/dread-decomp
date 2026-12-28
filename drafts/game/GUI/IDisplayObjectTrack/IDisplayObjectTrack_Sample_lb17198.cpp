// GUI::IDisplayObjectTrack unit: samples a float track at a time, finding the key by binary search and
// interpolating towards the next key (wrapping when looping).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

u64* fn_7100b172f8(void* self, u32 key);
f32 fn_7100b174b0(s32 mode, void* keys, s32 index, bool loop, f32 t);

struct UnkTrackKey_lb17198 {
    s32 time;
    f32 value;
};

struct UnkTrackKeys_lb17198 {
    UnkTrackKey_lb17198* data;
    u32 count;
};

struct UnkFloatTrack_lb17198 {
    u8 pad_0x0[0x38];
    s32 mode;
    s32 loopStart;
    UnkTrackKeys_lb17198 keys;
};

static inline UnkTrackKey_lb17198* KeyAt(UnkTrackKeys_lb17198* keys, s32 index) {
    return reinterpret_cast<UnkTrackKey_lb17198*>(fn_7100b172f8(keys, index));
}

f32 fn_7100b17198(UnkFloatTrack_lb17198* track, s32 time, bool loop) {
    s32 count = track->keys.count;
    if (count < 1 || track->keys.data[0].time > time)
        return 0.0f;

    s32 lo = 0;
    s32 hi = count;
    while (hi - lo > 1) {
        s32 mid = (lo + hi) / 2;
        if (track->keys.data[(u32)mid].time <= time)
            lo = mid;
        else
            hi = mid;
    }
    if (lo < 0)
        return 0.0f;

    UnkTrackKey_lb17198* key = KeyAt(&track->keys, lo);
    f32 value = key->value;
    if (track->mode == 0 || key->time >= time)
        return value;

    s32 next = lo + 1;
    s32 n = track->keys.count;
    if (next > n && loop)
        next = next - n + track->loopStart;
    if ((u32)next >= track->keys.count)
        return value;

    f32 elapsed = (f32)(time - KeyAt(&track->keys, lo)->time);
    s32 span = KeyAt(&track->keys, next)->time - KeyAt(&track->keys, lo)->time;
    return fn_7100b174b0(track->mode, &track->keys, lo, loop, elapsed / (f32)span);
}
