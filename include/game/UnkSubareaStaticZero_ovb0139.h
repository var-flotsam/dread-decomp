#pragma once

#include "types.h"

// A zero whose constructor isn't constexpr, so its function-local static is guarded; and the mask of all nine
// subarea bits built from it (both guarded statics of the subarea manager's unit). Names are placeholders.
struct UnkSubareaStaticZero_ovb0139 {
    u32 value;
    UnkSubareaStaticZero_ovb0139() : value(0) {}
};

inline const UnkSubareaStaticZero_ovb0139& UnkSubareaStaticZero() {
    static UnkSubareaStaticZero_ovb0139 s_value asm("g_unk_7172719980");
    return s_value;
}

inline u32 UnkSubareaAllMask() {
    static u32 s_mask asm("g_unk_7172719970") = ~UnkSubareaStaticZero().value & 0x1ff;
    return s_mask;
}
