#pragma once

// An actor's attack component (the slot at +0x278 of game/UnkActor.h) as the hand-written AI sources
// see it: fn_7101136308 (game/CAttackComponent.h, in the unit tools/tu_map.py names after
// CAttackComponent) reads its flag at +0x48, which the callers take as "an attack is running", and
// +0x1a0 is the attack it runs now (the CBigFistAIComponent sources test its class). The AI actors'
// is a CAIAttackComponent (0x348 bytes). Only the members the callers share are spelled out; the
// names and the layout are placeholders.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "types.h"

struct UnkAttackComponent {
    void** vtable;
    u8 pad_0x8[0x198];
    void* field_0x1a0;  // the attack running now

    // vtable slot 0x178, which the GoliathX and Autsniper AI components call with no arguments.
    void vf_0x178() { reinterpret_cast<void (*)(UnkAttackComponent*)>(vtable[0x178 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkAttackComponent, field_0x1a0) == 0x1a0, "UnkAttackComponent placeholder layout");
