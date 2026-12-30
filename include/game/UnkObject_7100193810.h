#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkArrays_7100193810 {
    u8 pad_0x0[0x18];
    f32* field_0x18;       // one float an index
    f32 (*field_0x20)[3];  // three floats an index
};

struct UnkObject2_7100193810 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(u32 index);
};

// What fn_7100193810, fn_7100193974, fn_7100194508 and fn_71001946c0 take: each reads an index's floats, calls
// vtable slot 0x10 of the object at +0x10 with the index, then combines the floats read before with those there
// after the call.
struct UnkObject_7100193810 {
    void* field_0x0;
    UnkArrays_7100193810* field_0x8;
    UnkObject2_7100193810* field_0x10;
};
