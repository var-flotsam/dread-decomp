#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkWords_7100701560 {
    u32 field_0x0;
    u32 field_0x4;
    u32 field_0x8;
};

struct UnkObject_7100701560 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual const UnkWords_7100701560* vf_0x18();
    virtual void vf_0x20();
    virtual u32 vf_0x28();
    virtual UnkObject_7100701560* vf_0x30(u32 index);
};
