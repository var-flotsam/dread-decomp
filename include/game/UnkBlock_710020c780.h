#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// 0x38 bytes, copied member by member. fn_710020c780 and fn_71002076d4 copy one from +0x38 of the object they give to
// fn_71001bdc9c and fn_71001c09c4 respectively to +0x98 of their own object, and pass it to that object's slot 0x30.
struct UnkBlock_710020c780 {
    u32 field_0x0;
    u32 field_0x4;
    u32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;
    u32 field_0x14;
    u32 field_0x18;
    u64 field_0x20;
    u32 field_0x28;
    u32 field_0x2c;
    u32 field_0x30;
    bool field_0x34;
    bool field_0x35;

    UnkBlock_710020c780& operator=(const UnkBlock_710020c780& o) {
        field_0x0 = o.field_0x0;
        field_0x4 = o.field_0x4;
        field_0x8 = o.field_0x8;
        field_0xc = o.field_0xc;
        field_0x10 = o.field_0x10;
        field_0x14 = o.field_0x14;
        field_0x18 = o.field_0x18;
        field_0x20 = o.field_0x20;
        field_0x28 = o.field_0x28;
        field_0x2c = o.field_0x2c;
        field_0x30 = o.field_0x30;
        field_0x34 = o.field_0x34;
        field_0x35 = o.field_0x35;
        return *this;
    }
};
static_assert(sizeof(UnkBlock_710020c780) == 0x38, "UnkBlock_710020c780 layout");
