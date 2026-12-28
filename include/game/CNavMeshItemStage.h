#pragma once

// CNavMeshItemStage: functions of this translation unit that other files call (tools/tu_map.py unit 1483,
// 0x71009c53ec-0x71009c6a90). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkChildOwner;
struct UnkChild_9b7ddc;
struct UnkSource;
struct UnkSourceArg;
void CNavMeshItemStage_AppendIdEntry(UnkSource* src, UnkSourceArg* arg);
void fn_71009c5d6c(UnkSource* src);
void fn_71009c5a24(UnkChild_9b7ddc* self, u32 index, void* arg, UnkChildOwner* owner);
