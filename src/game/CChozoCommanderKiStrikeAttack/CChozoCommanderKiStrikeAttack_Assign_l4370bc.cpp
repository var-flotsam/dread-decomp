// CChozoCommanderKiStrikeAttack unit: copy assignment of a record of plain fields (an assignment
// to itself changes nothing). Names and layouts are placeholders.
#include "types.h"

struct UnkBlock40_4370bc {
    u64 words[8];
};

struct UnkBlock1c_4370bc {
    u32 words[7];
};

struct UnkRecord_4370bc {
    u8 pad_0x0[8];
    UnkBlock40_4370bc field_0x8;
    u64 field_0x48;
    UnkBlock1c_4370bc field_0x50;
    u32 field_0x6c;
    u32 field_0x70;
    u32 field_0x74;
    u32 field_0x78;
    u32 field_0x7c;
    u32 field_0x80;
    u8 field_0x84;

    UnkRecord_4370bc& operator=(const UnkRecord_4370bc& other) {
        if (this == &other)
            return *this;
        field_0x8 = other.field_0x8;
        field_0x48 = other.field_0x48;
        field_0x50 = other.field_0x50;
        field_0x6c = other.field_0x6c;
        field_0x70 = other.field_0x70;
        field_0x74 = other.field_0x74;
        field_0x78 = other.field_0x78;
        field_0x7c = other.field_0x7c;
        field_0x80 = other.field_0x80;
        field_0x84 = other.field_0x84;
        return *this;
    }
};

void fn_71004370bc(UnkRecord_4370bc* self, const UnkRecord_4370bc* other) {
    *self = *other;
}

// The same code as fn_71004370bc, at another address.
void fn_7100437038(UnkRecord_4370bc* self, const UnkRecord_4370bc* other) {
    *self = *other;
}
