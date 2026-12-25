#pragma once

// UnkTU358: functions of this translation unit that other files call (tools/tu_map.py unit 358,
// 0x71002871cc-0x710028739c). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkNavMesh;
struct UnkNavPathPoint;
struct UnkNavPathNode;
void fn_71002872f4(UnkNavPathNode* self);  // The node's destructor (destroys the payload).
void fn_71002871cc(UnkNavPathNode* self);  // the node's constructor
// Sets the cell, side, kind and position (and, with a mesh and a cell, +0x108 from the cell).
void fn_7100287298(UnkNavPathNode* self, UnkNavMesh* mesh, u16 cell, u8 side, u32 kind, const UnkNavPathPoint* pos);
