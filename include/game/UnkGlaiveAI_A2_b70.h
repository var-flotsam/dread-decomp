#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "game/UnkActor.h"
#include "types.h"

// The Chozo Warrior X's AI component.
struct UnkGlaiveAI_A2_b70 {
    virtual const base::reflection::CClass* vf_0x0();
    u8 pad_0x8[0x28];
    UnkActor* actor;  // 0x30
    u8 pad_0x38[0x149a4 - 0x38];
    f32 height;  // 0x149a4
};
static_assert(__builtin_offsetof(UnkGlaiveAI_A2_b70, height) == 0x149a4, "layout");
