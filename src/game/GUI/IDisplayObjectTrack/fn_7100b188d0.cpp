// GUI::IDisplayObjectTrack unit: samples a flag track at a time: binary search for the last key not after the time,
// then the key's flag (or the default flag when the time is before the first key). Flags are not interpolated.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkFlagKey_ovb0020;
template <class T>
struct UnkKeyArray_ovb0020;

UnkFlagKey_ovb0020* fn_7100b18bfc(UnkKeyArray_ovb0020<UnkFlagKey_ovb0020>* keys, u32 index);

struct UnkFlagKey_lb188d0 {
    s32 time;
    bool value;  // 0x4
    u8 pad_0x5[3];
};

struct UnkFlagKeys_lb188d0 {
    UnkFlagKey_lb188d0* data;
    u32 count;  // 0x8
};

struct UnkFlagTrack_lb188d0 {
    u8 pad_0x0[0x38];
    u32 field_0x38;
    s32 field_0x3c;
    UnkFlagKeys_lb188d0 keys;
};

// The same object with the key array's fields in line, as the search reads them.
struct UnkFlagTrackView_lb188d0 {
    u8 pad_0x0[0x40];
    UnkFlagKey_lb188d0* data;  // 0x40
    u32 count;                 // 0x48
};

extern u8 g_unk_7172760c81;  // reached through the GOT

inline UnkFlagKey_lb188d0* KeyAt(UnkFlagKeys_lb188d0* keys, s32 index) {
    return reinterpret_cast<UnkFlagKey_lb188d0*>(
        fn_7100b18bfc(reinterpret_cast<UnkKeyArray_ovb0020<UnkFlagKey_ovb0020>*>(keys), index));
}

inline bool Interpolate(const UnkFlagKeys_lb188d0* keys, u32 index, f32 t) {
    return keys->data[index].value;
}

// CLEANUP(steering): parent view: the address of the key array is made again for the calls
bool fn_7100b188d0(UnkFlagTrack_lb188d0* track, s32 time, bool loop) {
    const u8 default_value = g_unk_7172760c81;
    const auto* view = reinterpret_cast<const UnkFlagTrackView_lb188d0*>(track);
    const s32 key_count = view->count;
    if (key_count < 1 || view->data[0].time > time)
        return default_value;

    s32 index = 0;
    if (key_count > 1) {
        s32 end = key_count;
        while (end - index > 1) {
            const s32 mid = (index + end) / 2;
            const bool after = view->data[static_cast<u32>(mid)].time > time;
            index = after ? index : mid;
            end = after ? mid : end;
        }
        if (index < 0)
            return default_value;
    }

    const UnkFlagKey_lb188d0* key = KeyAt(&track->keys, index);
    const bool result = key->value;
    if (track->field_0x38 == 0 || key->time >= time)
        return result;

    s32 next = index + 1;
    const s32 count = track->keys.count;
    if (next > count && loop) {
        const s32 start = track->field_0x3c;
        next = start + (next - count);
    }
    if (static_cast<u32>(next) >= track->keys.count)
        return result;

    const f32 elapsed = static_cast<f32>(time - KeyAt(&track->keys, index)->time);
    const s32 span = KeyAt(&track->keys, next)->time - KeyAt(&track->keys, index)->time;
    const f32 t = elapsed / static_cast<f32>(span);
    return Interpolate(&track->keys, index, t);
}
