#pragma once

// UnkTable: one definition for the 2 sources that each wrote it out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkRefCounted_2f7324.h"
#include "game_s2/UnkKey.h"
#include "types.h"

struct UnkTable {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual UnkRefCounted_2f7324* vf_0x48(UnkKey* key, u32 a, void* b);
    u8 field_0x8[8];
    u32 field_0x10;
    u32 field_0x14;
};
