#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "types.h"

struct UnkLiquidPoolObject_0xc88 {
    u8 pad_0x0[0x10];
    void* field_0x10;
};

struct UnkLiquidPoolComponent_ovb0075 {
    void** vtable;
    u8 pad_0x8[0x9b0];
    s32 field_0x9b8;
    u8 pad_0x9bc[0x24c];
    u32 field_0xc08;
    u8 pad_0xc0c[0x7c];
    UnkLiquidPoolObject_0xc88* field_0xc88;

    base::math::Vector3 vf_0x178() {
        return reinterpret_cast<base::math::Vector3 (*)(UnkLiquidPoolComponent_ovb0075*)>(vtable[0x178 / 8])(this);
    }
    base::math::Vector3 vf_0x180() {
        return reinterpret_cast<base::math::Vector3 (*)(UnkLiquidPoolComponent_ovb0075*)>(vtable[0x180 / 8])(this);
    }
    s32 vf_0x258() { return reinterpret_cast<s32 (*)(UnkLiquidPoolComponent_ovb0075*)>(vtable[0x258 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkLiquidPoolComponent_ovb0075, field_0xc88) == 0xc88,
              "UnkLiquidPoolComponent_ovb0075 layout");
