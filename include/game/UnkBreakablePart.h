#pragma once

// A breakable part of a scenario area (0x40 bytes; arrays of them in CBreakableScenarioComponent and
// CBreakableTileGroupComponent): slot 0x20 says whether it is already broken.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkBreakablePart {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual bool vf_0x20();
    u8 pad_0x8[0x38];
};
static_assert(sizeof(UnkBreakablePart) == 0x40, "UnkBreakablePart placeholder layout");
