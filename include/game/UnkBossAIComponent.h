#pragma once

// The AI component of the boss character classes (the unit tools/tu_map.py names after
// CCharClassBossAIComponent). The concrete components derive from it and add their own members
// from +0x528. Only the members the sources share are spelled out; the name and the layout are
// placeholders.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "types.h"

struct UnkBossAIComponent {
    void** vtable;
    u8 unk_0x8[0x399];
    u8 field_0x3a1;
    u8 unk_0x3a2[0x67];
    u8 field_0x409;
    u8 unk_0x40a;
    u8 field_0x40b;
    u8 unk_0x40c[0xd4];
    f32 field_0x4e0;
    u8 unk_0x4e4[0x18];
    u16 field_0x4fc;  // two flag bytes, +0x4fc and +0x4fd (the base constructor clears them as one)
    u8 unk_0x4fe[0xe];
    u8 field_0x50c;
    u8 unk_0x50d[0x1b];
};
static_assert(sizeof(UnkBossAIComponent) == 0x528, "UnkBossAIComponent placeholder layout");
static_assert(__builtin_offsetof(UnkBossAIComponent, field_0x3a1) == 0x3a1, "UnkBossAIComponent placeholder layout");
static_assert(__builtin_offsetof(UnkBossAIComponent, field_0x409) == 0x409, "UnkBossAIComponent placeholder layout");
static_assert(__builtin_offsetof(UnkBossAIComponent, field_0x40b) == 0x40b, "UnkBossAIComponent placeholder layout");
static_assert(__builtin_offsetof(UnkBossAIComponent, field_0x4e0) == 0x4e0, "UnkBossAIComponent placeholder layout");
static_assert(__builtin_offsetof(UnkBossAIComponent, field_0x4fc) == 0x4fc, "UnkBossAIComponent placeholder layout");

// The constructor (the base constructor fn_7100416db8, the vtable, then its flags and defaults).
// Called first by the constructors of the boss components.
void fn_710041a198(UnkBossAIComponent* self);

// The boss AI components' initialisation step: the behaviour-tree step (fn_7100369490) with the same
// argument, then the boss's own part.
u32 fn_71003ac8f4(UnkBossAIComponent* self, void* arg);

// A boss AI components' message step, with the argument (x1) the derived handlers pass on.
void fn_71003aea40(UnkBossAIComponent* self, void* arg);
