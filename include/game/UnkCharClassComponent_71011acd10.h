#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CCharClassComponent.h"
#include "types.h"

// CCharClassComponent (reflected/CCharClassComponent.h) as a base, built by fn_71011acd10.
struct UnkCharClassComponent_71011acd10 {
    void** vtable;
    u8 pad_0x8[0x50];

    UnkCharClassComponent_71011acd10() { fn_71011acd10(reinterpret_cast<UnkStruct_71008bca30*>(this)); }
};
static_assert(sizeof(UnkCharClassComponent_71011acd10) == 0x58, "UnkCharClassComponent_71011acd10 layout");
