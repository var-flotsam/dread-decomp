#pragma once

// UnkTU270: functions and globals of this translation unit that other files use (tools/tu_map.py unit 270,
// 0x71001ea860-0x71001ec8bc). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkTreeNode_ovb0254;

extern char g_unk_7101a1eeb0[];
alignas(8) extern const char g_unk_7101a20090[0xd8];  // the box class's vtable
void fn_71001ec680(base::global::CRntVector<UnkTreeNode_ovb0254>* self, u32 n);
