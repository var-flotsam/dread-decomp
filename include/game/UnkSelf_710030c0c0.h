#pragma once

// The ability object CAbilityGhostAura's functions take (src/game/CAbilityGhostAura/): only the part they read
// and write. Inferred names, layouts and comments are unchecked unless marked.
#include "types.h"

struct UnkSelf_710030c0c0 {
    u8 unk_0x0[0x448];
    u32 state;
    u32 field_0x44c;
    u8 unk_0x450[0x34];
    u32 field_0x484;
    f32 reach;  // 0x488
    u8 unk_0x48c[0xf];
    u8 field_0x49b;
};
static_assert(__builtin_offsetof(UnkSelf_710030c0c0, reach) == 0x488, "UnkSelf_710030c0c0 layout");
static_assert(__builtin_offsetof(UnkSelf_710030c0c0, field_0x49b) == 0x49b, "UnkSelf_710030c0c0 layout");
