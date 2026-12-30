#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkObjectBase_71001a080c {
    virtual void vf_0x0();
    u8 pad_0x8[0x18];
};
struct UnkObjectBase2_71001a080c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual s32 vf_0x20();
};

// What +0x390 of the object fn_710019ffe8 returns and fn_71001a080c takes points to: both compare what vtable slot 0x20
// of its second base (at +0x20) returns with 1.
struct UnkObject_71001a080c : UnkObjectBase_71001a080c, UnkObjectBase2_71001a080c {};
