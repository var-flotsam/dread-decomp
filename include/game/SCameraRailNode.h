#pragma once

// SCameraRailNode: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1934,
// 0x7100bfe300-0x7100c0cbe0). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkRailNode_b43a3;
struct UnkArgObj;
struct UnkInsertTarget;
void fn_7100c0c10c(UnkInsertTarget* target, const UnkArgObj* obj, u32 value);
extern char g_unk_7101aa2888[];
extern void* g_unk_7101aa28d8[];
void fn_7100c090cc(base::global::CRntVector<UnkRailNode_b43a3>* self, const UnkRailNode_b43a3* value);
