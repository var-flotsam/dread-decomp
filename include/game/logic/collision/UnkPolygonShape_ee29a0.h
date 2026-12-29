#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkPolygonEntry_b46a3 {
    u8 data[0x48];
};

struct UnkPolygonEntries_b46a3 {
    UnkPolygonEntry_b46a3* data;
    u32 count;
};

struct UnkShape_ee29a0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 Kind();  // 0x18, 0x10 for the polygon shape
};

struct UnkPolygonShape_ee29a0 : UnkShape_ee29a0 {
    u8 pad_0x8[0xa0];
    UnkPolygonEntries_b46a3 field_0xa8;
};
static_assert(__builtin_offsetof(UnkPolygonShape_ee29a0, field_0xa8) == 0xa8, "layout");
