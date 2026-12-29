#pragma once

// A reference-counted object released through vf_0x10.
//
// Names, layouts and comments in this file: (checked #1411)
#include "types.h"

struct UnkRefObject {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    s32 ref_count;
};
