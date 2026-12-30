#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkFxObjectVtable_ovb0041.h"
#include "types.h"

struct UnkSlots;

// What fn_7100846678 (game/CHyperBeamGun.h) returns: another view of UnkFxObject_ovb0041
// (game/UnkFxObject_ovb0041.h).
struct UnkObject_7100846678 {
    UnkFxObjectVtable_ovb0041* vtable;
    u8 pad_0x8[0x11d];
    bool field_0x125;
    u8 pad_0x126[0x12];
    f32 field_0x138;
    u8 pad_0x13c[0x24];
    UnkSlots* slots;  // 0x160
};
static_assert(__builtin_offsetof(UnkObject_7100846678, slots) == 0x160, "layout");
