#pragma once

// CHydrogigaAttack: functions of this translation unit that other files call (tools/tu_map.py unit 874,
// 0x71005b2920-0x71005b36b0). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkHydrogigaAttack_b63a3;
void fn_71005b2c58(void* self);
bool fn_71005b2ec4(UnkHydrogigaAttack_b63a3* self, void* arg, u32 mode);
extern void* g_unk_7101a504d0[];  // CHydrogigaAttack's vtable
extern void* g_unk_7101a505c8[];  // CHydrogigaBraidAttack's vtable
