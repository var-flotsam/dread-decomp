#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// A uniform block: one buffer per frame (from +0x40), the size checked at +0x38, a dirty flag.
struct UnkGfxUniformBlock {
    u8 pad_0x0[0x30];
    s32 field_0x30;
    u8 pad_0x34[0x4];
    void* field_0x38;
    u8* buffers[0x12];  // 0x40
    bool dirty;         // 0xd0
    u8 pad_0xd1[0x7];
};
static_assert(__builtin_offsetof(UnkGfxUniformBlock, field_0x30) == 0x30, "UnkGfxUniformBlock placeholder layout");

// A uniform: its offset (+0x30) and size (+0x34) in its block, and the block's index (+0x38).
struct UnkGfxUniform {
    u8 pad_0x0[0x30];
    u32 offset;
    u32 size;
    u32 block;
    u8 pad_0x3c[0x4];
};

struct UnkGfxStageProgram {
    u8 pad_0x0[0xa8];
    UnkGfxUniform* uniforms;      // 0xa8, by location - 15
    UnkGfxUniformBlock* blocks;   // 0xb0
    bool dirty;                   // 0xb8
};
