#pragma once

// CInfesterAIComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 892,
// 0x71005ca674-0x71005cce80). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "game/UnkVec2f_A5.h"
#include "types.h"

struct UnkInfesterAI_ovb0130;
struct UnkInfesterSelf_l5cc96c;
struct UnkInfesterAI_b57a3;

extern base::reflection::CType g_unk_71726ec448 __attribute__((visibility("hidden")));
void fn_71005cb6b4(UnkInfesterAI_b57a3* self, bool on);
bool fn_71005cbcb4(UnkInfesterAI_ovb0130* self);
UnkVec2f_A5 fn_71005cc96c(UnkInfesterSelf_l5cc96c* self, u32* forward);
