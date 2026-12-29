#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

struct UnkNamedEntry_7100772cb0 {
    u8 pad_0x0[0x8];
    base::global::CStrId id;
    u8 pad_0x10[0x48];
    u8 field_0x58[0x60];
};
static_assert(__builtin_offsetof(UnkNamedEntry_7100772cb0, field_0x58) == 0x58, "layout");

struct UnkNamedList_7100772cb0 {
    u8 pad_0x0[0x610];
    UnkNamedEntry_7100772cb0** data;
    u32 count;
};
