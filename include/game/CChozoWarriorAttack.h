#pragma once

// CChozoWarriorAttack: functions of this translation unit that other files call (tools/tu_map.py unit 728,
// 0x7100493388-0x7100493ed8). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkSelf;
struct UnkSelf_7100480928;
void fn_71004936a0(UnkSelf_7100480928* self);
bool fn_7100493b00(void* self, void* arg, u32 mode);
// CChozoWarriorAttack's vtable: its own and its subclasses' constructors and destructors store it.
extern void* g_unk_7101a3c6c8[];
