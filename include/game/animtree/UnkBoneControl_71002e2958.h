#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "types.h"

// An animtree::CBoneControl (reflected/animtree/CBoneControl.h) with two slots of its vtable (slot 0 returns its
// class) and the 8 bytes at +0x50. UnkWaterEntry_b57 (game/UnkWaterEntry_b57.h) is another view of one.
struct UnkBoneControl_71002e2958 {
    void** vtable;
    u8 pad_0x8[0x50 - 0x8];
    u8 field_0x50[8];

    const base::reflection::CClass* vf_0x0() {
        return reinterpret_cast<const base::reflection::CClass* (*)(UnkBoneControl_71002e2958*)>(vtable[0])(this);
    }
    void vf_0x78() { reinterpret_cast<void (*)(UnkBoneControl_71002e2958*)>(vtable[0x78 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkBoneControl_71002e2958, field_0x50) == 0x50, "UnkBoneControl_71002e2958 layout");
