#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU2702NavRequest.h"
#include "types.h"

struct UnkTU2702NavRequest4 : UnkTU2702NavRequest {  // vtable g_unk_7101a264a8
    virtual void vf_0x0();
    u32 field_0x108;
    bool has_0x10c = false;
    u32 field_0x110;
    bool has_0x114 = false;
    bool field_0x115;
    bool has_0x116 = false;
    bool field_0x117;
    bool has_0x118 = false;
    bool field_0x119;
    bool has_0x11a = false;
    u32 field_0x11c;
    bool has_0x120 = false;
    u32 field_0x124;
    bool has_0x128 = false;
    bool field_0x129;
    bool has_0x12a = false;
    u32 field_0x12c;
    bool has_0x130 = false;
    u32 field_0x134;
    bool has_0x138 = false;
    bool field_0x139;
    bool has_0x13a = false;
    bool field_0x13b;
    bool has_0x13c = false;
    u32 field_0x140;
    bool has_0x144 = false;
    u32 field_0x148;
    bool has_0x14c = false;
    bool field_0x14d;
    bool has_0x14e = false;
    bool field_0x14f;
    bool has_0x150 = false;
    u32 field_0x154;
    bool has_0x158 = false;
    u32 field_0x15c;
    bool has_0x160 = false;
    u32 field_0x164;
    bool has_0x168 = false;
    u32 field_0x16c;
    bool has_0x170 = false;

    UnkTU2702NavRequest4() { kind = 4; }
};
static_assert(__builtin_offsetof(UnkTU2702NavRequest4, has_0x10c) == 0x10c, "");
static_assert(__builtin_offsetof(UnkTU2702NavRequest4, has_0x170) == 0x170, "");
static_assert(sizeof(UnkTU2702NavRequest4) == 0x178, "");
