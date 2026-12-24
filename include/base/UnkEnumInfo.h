#pragma once

// UnkEnumDesc and UnkEnumInfo: one definition of two types that several sources had each written out with the same
// text (tools/struct_migrate.py). Inferred names, layouts and comments are unchecked unless marked.
#include "types.h"

struct UnkEnumDesc {
    u8 pad_0x0[0x30];
    u64 field_0x30;  // the 64-bit key of the type's name (a TypeConverter's from and to)
};

struct UnkEnumInfo {
    u8 pad_0x0[8];
    UnkEnumDesc* desc_0x8;
};
