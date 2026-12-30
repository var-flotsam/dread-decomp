#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "types.h"

struct UnkPathPoint_7100658310 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual const base::math::Vector3* Position();  // 0x18
};

// A path: its point count (vf_0x28) and points (vf_0x30).
struct UnkRedenkiPath_ovb0084 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual u32 Count();                                 // 0x28
    virtual UnkPathPoint_7100658310* Point(u32 i);  // 0x30
};
