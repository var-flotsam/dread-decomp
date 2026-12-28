#pragma once

// UnkTU367: functions of this translation unit that other files call (tools/tu_map.py unit 367,
// 0x71002af630-0x71002b106c). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkRegion_710027a41c;
struct UnkDoorLock;
struct UnkNavMeshCell;
struct UnkWeakTarget;
UnkDoorLock* fn_71002af860(UnkWeakTarget*);
u32 fn_71002b009c(UnkNavMeshCell* cell);  // A word of the cell's +0x68 object, or 0.
void fn_71002af630(UnkNavMeshCell* self);  // A cell's constructor.
void fn_71002af6a0(UnkNavMeshCell* self);
bool fn_71002af6fc(UnkRegion_710027a41c* region, u32 flags);
bool fn_71002b007c(UnkNavMeshCell* cell);
// Sets the cell's flag, telling its mesh when it changes (src/game/UnkNavMeshCell_SetFlag.cpp).
void fn_71002af93c(UnkNavMeshCell* self, bool flag);
// Whether the cell's edge on side `*index` lets `flags` across (fn_71002afcd8 of that edge).
bool fn_71002afc84(UnkNavMeshCell* cell, const u8* index, u32 flags);
