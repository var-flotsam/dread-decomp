#pragma once

// CChozoCommanderAirAttack: functions of this translation unit that other files call (tools/tu_map.py unit 642,
// 0x7100424840-0x7100424de0). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkRequester;
bool fn_7100424b50(UnkRequester* self, void* request, u32 flag);

// CChozoCommanderAirAttack's vtable (stored after CChozoCommanderAttack's by the copy constructors of
// the air attacks).
extern void* g_unk_7101a35018[];
