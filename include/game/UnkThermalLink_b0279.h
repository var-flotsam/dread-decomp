#pragma once

// UnkThermalLink_b0279: one definition for the 2 sources that each wrote it out. Name and layout are placeholders.
#include "game_s2/UnkWeakHandle.h"
#include "types.h"

struct UnkRef {
    UnkWeakHandle* ptr;
    ~UnkRef() {
        if (ptr && --ptr->ref_count == 0)
            ptr->vf_0x10();
    }
};

struct UnkThermalLink_b0279 {
    u8 pad_0x0[8];
    u8 source[0x28];  // 0x8
    u32 state;        // 0x30
    u8 pad_0x34[4];
    UnkRef handle;    // 0x38
    u32 kind;         // 0x40
    u8 pad_0x44[4];
};
