#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU363.h"
#include "types.h"

// What fn_71002878dc constructs and fn_7100287954 destroys (0x10 bytes). UnkMeshPlace_l54a3a8
// (game/UnkMeshPlace_l54a3a8.h) is another view, with a point at +0x4.
struct UnkBlock_71002878dc {
    s16 field_0x0;
    u8 field_0x2;
    u8 pad_0x3[9];
    f32 field_0xc;

    UnkBlock_71002878dc() { fn_71002878dc(reinterpret_cast<UnkMsg_b152*>(this)); }
    ~UnkBlock_71002878dc() { fn_7100287954(reinterpret_cast<UnkMsg_b152*>(this)); }
    bool IsSet() const { return field_0x0 != -1 && field_0x2 != 0xff; }
};
static_assert(sizeof(UnkBlock_71002878dc) == 0x10, "UnkBlock_71002878dc layout");
