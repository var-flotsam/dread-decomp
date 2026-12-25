// GUI::IDisplayObjectTrack unit: samples a float track at a time, finding the key by binary search and
// interpolating towards the next key (wrapping when looping).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/GUI/IDisplayObjectTrack.h"
#include "types.h"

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
    u32 mode;       // 0x38
    s32 loopStart;  // 0x3c
    UnkTrackKeys_lb17198 keys;
};

// The same object with the key array's fields in line, as the search reads them.
struct UnkFloatTrackView_lb17198 {
    u8 pad_0x0[0x40];
    UnkTrackKey_lb17198* data;  // 0x40
    u32 count;                  // 0x48
};

f32 fn_7100b174b0(u32 mode, UnkTrackKeys_lb17198* keys, u32 index, bool wrap, f32 t);

inline UnkTrackKey_lb17198* KeyAt(UnkTrackKeys_lb17198* keys, s32 index) {
    return reinterpret_cast<UnkTrackKey_lb17198*>(fn_7100b172f8(keys, index));
}

inline s32 FindKey(const UnkFloatTrackView_lb17198* track, s32 time) {
    const s32 count = track->count;
    if (count < 1 || track->data[0].time > time)
        return -1;
    s32 lo = 0;
    s32 hi = count;
    while (hi - lo > 1) {
        const s32 mid = (lo + hi) / 2;
        if (track->data[static_cast<u32>(mid)].time > time)
            hi = mid;
        else
            lo = mid;
    }
    return lo;
}

inline f32 Interpolate(UnkFloatTrack_lb17198* track, s32 index, bool wrap, f32 t) {
    return fn_7100b174b0(track->mode, &track->keys, index, wrap, t);
}

// CLEANUP(steering): parent view: the address of the key array is made again for the calls
f32 fn_7100b17198(UnkFloatTrack_lb17198* track, s32 time, bool loop) {
    const s32 index = FindKey(reinterpret_cast<const UnkFloatTrackView_lb17198*>(track), time);
    if (index < 0)
        return 0.0f;

    const UnkTrackKey_lb17198* key = KeyAt(&track->keys, index);
    const f32 value = key->value;
    if (track->mode == 0 || key->time >= time)
        return value;

    s32 next = index + 1;
    const s32 count = track->keys.count;
    if (next > count && loop) {
        const s32 start = track->loopStart;
        next = start + (next - count);
    }
    if (static_cast<u32>(next) >= track->keys.count)
        return value;

    const f32 elapsed = static_cast<f32>(time - KeyAt(&track->keys, index)->time);
    const s32 span = KeyAt(&track->keys, next)->time - KeyAt(&track->keys, index)->time;
    const f32 t = elapsed / static_cast<f32>(span);
    return Interpolate(track, index, loop, t);
}
