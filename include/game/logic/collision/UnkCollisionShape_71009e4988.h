#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkBox3.h"
#include "types.h"

struct UnkCollisionShape_71009e4988 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual UnkBox3 GetBounds(const void* transform);  // vf_0x28
    u8 transform[0x40];  // 0x8
};
