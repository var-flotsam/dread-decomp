// GUI::IDisplayObjectTrack unit: samples a flag track at a time: binary search for the last key not after the time,
// then the key's flag (or the default flag when the time is before the first key).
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
    s32 count;  // 0x8
};

struct UnkFlagTrack_lb188d0 {
    u8 pad_0x0[0x38];
    u32 field_0x38;
    u32 field_0x3c;
    UnkFlagKeys_lb188d0 keys;  // 0x40
};

extern u8 g_unk_7172760c81;  // reached through the GOT

// NON_MATCHING(functional): Operations differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
bool fn_7100b188d0(UnkFlagTrack_lb188d0* self, s32 time, bool wrap) {
    s32 count = self->keys.count;
    u8 defaultFlag = g_unk_7172760c81;
    if (count < 1 || self->keys.data[0].time > time)
        return defaultFlag != 0;
    s32 lo = 0;
    if (count >= 2) {
        s32 hi = count;
        do {
            s32 mid = (lo + hi) / 2;
            if (self->keys.data[(u32)mid].time > time)
                hi = mid;
            else
                lo = mid;
        } while (hi - lo > 1);
        if (lo < 0)
            return defaultFlag != 0;
    }
    auto* keys = reinterpret_cast<UnkKeyArray_ovb0020<UnkFlagKey_ovb0020>*>(&self->keys);
    auto* key = reinterpret_cast<UnkFlagKey_lb188d0*>(fn_7100b18bfc(keys, lo));
    bool flag = key->value;
    if (self->field_0x38 == 0)
        return flag;
    if (time <= key->time)
        return flag;
    s32 end = self->keys.count;
    u32 next = lo + 1;
    if (lo >= end && wrap)
        next = next - end + self->field_0x3c;
    if (next >= (u32)end)
        return flag;
    fn_7100b18bfc(keys, lo);
    fn_7100b18bfc(keys, next);
    fn_7100b18bfc(keys, lo);
    return self->keys.data[lo].value;
}
