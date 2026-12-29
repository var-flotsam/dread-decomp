#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkTU2702ComponentVtbl;
struct UnkTU2702Owner;
struct UnkTU2702Settings;

struct UnkTU2702Component {
    UnkTU2702ComponentVtbl* vtable;
    u8 pad_0x8[0x28];
    UnkTU2702Owner* owner;  // 0x30
    u8 pad_0x38[0x1610 - 0x38];
    UnkTU2702Settings* settings;  // 0x1610
    u8 pad_0x1618[0x14688 - 0x1618];
    bool field_0x14688;
};
static_assert(__builtin_offsetof(UnkTU2702Component, field_0x14688) == 0x14688, "");
