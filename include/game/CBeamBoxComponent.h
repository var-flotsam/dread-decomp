#pragma once

// CBeamBoxComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1355,
// 0x71008a47e0-0x71008acaa8). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTUProperty.h"
#include "types.h"

struct UnkBeamBoxTU_l8ac5f0;
struct UnkBeamBox_l8a733c;
struct UnkEntry;
struct UnkEntryVector;
void fn_71008ab4e0(UnkEntryVector* v, u32 n);
UnkEntry* fn_71008a84e4(void* self, u32 key);  // Finds or adds the entry for a key (one copy per map type).
void fn_71008ab6b4(UnkEntryVector* v, const UnkEntry* value);
extern void* g_unk_7101a7d4e0[];
void fn_71008a6d40(UnkBeamBox_l8a733c* self, bool flag);
extern UnkProperty g_unk_717272e168;
extern UnkBeamBoxTU_l8ac5f0 g_unk_717272eb48 __attribute__((visibility("hidden")));
