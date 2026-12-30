#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// Unit 116's switch object: UnkSwitchObject (game/UnkSwitchObject.h) on a layout whose later members sit 0x58 bytes
// further on. It keeps UnkSwitchObject's member names, which the template UnkSwitchSet uses.
struct UnkSwitchObject_7100140e4c {
    u8 pad_0x0[0x28];
    u8 field_0x28[0xf9];
    bool field_0x121;
    u8 pad_0x122[0x9e];
    char field_0x168[0xd8];  // at 0x1c0
    bool field_0x240;        // at 0x298
    u8 pad_0x299[3];
    s32 field_0x244;  // at 0x29c
};
static_assert(__builtin_offsetof(UnkSwitchObject_7100140e4c, field_0x244) == 0x29c, "layout");
