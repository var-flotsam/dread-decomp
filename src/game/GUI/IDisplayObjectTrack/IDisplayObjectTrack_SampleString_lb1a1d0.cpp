// GUI::IDisplayObjectTrack unit: samples a string track at a time, finding the last key at or before the time by
// binary search; strings are not interpolated, so it answers that key's text.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/GUI/UnkStringTrack.h"
#include "types.h"

struct UnkWordStringVector;
struct UnkWordMovedString;

// The same object with the key array's fields in line, as the search reads them.
struct UnkStringTrackView_lb1a1d0 {
    u8 pad_0x0[0x40];
    UnkStringKey_lb1a1d0* data;  // 0x40
    u32 count;                   // 0x48
};

extern const char* g_unk_7101a9a4b8;
UnkWordMovedString* fn_7100b1a568(UnkWordStringVector* self, u32 index);

inline UnkStringKey_lb1a1d0* KeyAt(UnkStringKeys_lb1a1d0* keys, s32 index) {
    return reinterpret_cast<UnkStringKey_lb1a1d0*>(fn_7100b1a568(reinterpret_cast<UnkWordStringVector*>(keys), index));
}

inline s32 FindKey(const UnkStringTrackView_lb1a1d0* track, s32 time) {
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

inline base::global::CRntString Interpolate(const UnkStringKeys_lb1a1d0* keys, u32 index, f32 t) {
    return keys->data[index].value;
}

inline void Assign(base::global::CRntString& to, const base::global::CRntString& from) {
    CRntString_Assign(&to, &from);
}

// CLEANUP(steering): parent view: the address of the key array is made again for the calls
base::global::CRntString fn_7100b1a1d0(UnkStringTrack_lb1a1d0* track, s32 time, bool loop) {
    base::global::CRntString result(g_unk_7101a9a4b8);
    const s32 index = FindKey(reinterpret_cast<const UnkStringTrackView_lb1a1d0*>(track), time);
    if (index < 0)
        return result;

    const UnkStringKey_lb1a1d0* key = KeyAt(&track->keys, index);
    Assign(result, key->value);
    if (track->mode == 0 || key->time >= time)
        return result;

    s32 next = index + 1;
    const s32 count = track->keys.count;
    if (next > count && loop) {
        const s32 start = track->loopStart;
        next = start + (next - count);
    }
    if (static_cast<u32>(next) >= track->keys.count)
        return result;

    const f32 elapsed = static_cast<f32>(time - KeyAt(&track->keys, index)->time);
    const s32 span = KeyAt(&track->keys, next)->time - KeyAt(&track->keys, index)->time;
    const f32 t = elapsed / static_cast<f32>(span);
    Assign(result, Interpolate(&track->keys, index, t));
    return result;
}
