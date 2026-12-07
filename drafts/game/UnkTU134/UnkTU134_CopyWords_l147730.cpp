// tools/tu_map.py unit 134: a secondary base's method (this is the sub-object at +0x20 of the full
// object) that copies the full object's 23 words at +0x40 into the destination unless it is that very
// block; always returns 1. Names and layouts are placeholders.
#include "types.h"

struct UnkPrimary134_l147730 {
    u8 pad_0x0[0x20];
};

struct UnkSecondary134_l147730 {
    u8 pad_0x0[0x20];
    u32 words[23];  // 0x20
};

struct UnkFull134_l147730 : UnkPrimary134_l147730, UnkSecondary134_l147730 {
    u32 words[23];  // 0x40
};

u64 fn_7100147730(UnkSecondary134_l147730& self, u32* out) {
    UnkFull134_l147730& full = static_cast<UnkFull134_l147730&>(self);
    if (self.words != out) {
        for (u32 i = 0; i < 23; ++i)
            out[i] = full.words[i];
    }
    return 1;
}
