// nn::atk unit: fills a small result struct from seven flags and two counts: which of the flag cases apply
// and the two numbers derived from them.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkAtkWeighed {
    u8 pad_0x00[0x10];
    s32 field_0x10;
    s32 field_0x14;
    u8 pad_0x18;
    bool field_0x19;
    bool field_0x1a;
    u8 pad_0x1b[3];
    bool field_0x1e;
    u8 pad_0x1f[9];
    bool field_0x28;
};

void fn_7101213798(UnkAtkWeighed* out, bool a, bool b, bool c, bool d, bool e, bool f, s32 g, s32 h) {
    bool whole = c && f && !(d || e);
    out->field_0x28 = whole;
    out->field_0x1e = c & !whole;
    out->field_0x19 = d && !out->field_0x28;
    out->field_0x1a = e && !out->field_0x28;
    s32 base = a ? 2 : 6;
    if (whole) {
        base += h;
    } else {
        s32 value = b ? 30 : base * 2;
        value += d ? (b ? 6 : 2) : 0;
        s32 count = d ? 2 : 1;
        if (e) {
            value += b ? base : 0;
            count += 1;
        }
        base = c ? value : base;
        g = c ? count : 0;
    }
    out->field_0x10 = g;
    out->field_0x14 = base;
}
