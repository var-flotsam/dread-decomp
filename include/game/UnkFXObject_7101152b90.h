#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// What fn_7101152b90 returns, as fn_7100300bd0 and fn_71003014e0 use it.
struct UnkFXObject_7101152b90 {
    void** vtable;
    u8 pad_0x8[3];
    u8 field_0xb;
    void vf_0x90(u32 a) { reinterpret_cast<void (*)(UnkFXObject_7101152b90*, u32)>(vtable[18])(this, a); }
    void vf_0xd0(u32 a, u32 b, void* v, u32 c) {
        reinterpret_cast<void (*)(UnkFXObject_7101152b90*, u32, u32, void*, u32)>(vtable[26])(this, a, b, v, c);
    }
    s32 vf_0xf0() { return reinterpret_cast<s32 (*)(UnkFXObject_7101152b90*)>(vtable[30])(this); }
};
