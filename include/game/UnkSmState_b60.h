// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

#include "types.h"

struct UnkSmState_b60 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    u32 id;
};
