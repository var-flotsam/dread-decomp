#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CCameraBoundaryCtrl.h"
#include "types.h"

// The base fn_7100763ed4 (game/CCameraBoundaryCtrl.h) constructs. It starts with a CCameraCtrl
// (reflected/CCameraCtrl.h), whose priority, update_mode and update_period are spelled out by offset.
struct UnkObject_7100763ed4 {
    void* vtable;
    u8 unk_0x8[0x20];
    u32 field_0x28;
    u8 unk_0x2c[0x9c - 0x2c];
    u32 field_0x9c;
    u8 unk_0xa0[4];
    u32 field_0xa4;
    u8 unk_0xa8[0x2a0 - 0xa8];
    UnkObject_7100763ed4() { fn_7100763ed4(reinterpret_cast<UnkStruct_7100763ed4*>(this)); }
};
static_assert(sizeof(UnkObject_7100763ed4) == 0x2a0, "UnkObject_7100763ed4 layout");
