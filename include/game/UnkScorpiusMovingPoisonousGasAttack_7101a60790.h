#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// Another view of CScorpiusMovingPoisonousGasAttack (reflected/CScorpiusMovingPoisonousGasAttack.h), with its vtables
// (g_unk_7101a60790, and g_unk_7101a22d48 at +0x78) as members.
struct UnkScorpiusMovingPoisonousGasAttack_7101a60790 {
    void** vtable;
    u8 pad_0x8[0x28];
    u8 field_0x30;
    u8 pad_0x31[0x47];
    void** vtable_0x78;
    u64 field_0x80;
    u64 field_0x88;
    u64 field_0x90;
};
