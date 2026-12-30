#pragma once

// UnkTU1118: functions of this translation unit that other files call (tools/tu_map.py unit 1118,
// 0x71006fc4fc-0x71006ff6ec). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkTU1118Object;
struct UnkStartState_l6fc7c4;
struct UnkTU1118Resettable;
struct UnkReadyObject_l6fe894;
struct UnkNavKind2_b66a4;
struct UnkNavPath_b66a4;
void fn_71006fc7c4(UnkStartState_l6fc7c4* self, UnkReadyObject_l6fe894* ready);
UnkNavPath_b66a4* fn_71006fce10(UnkNavKind2_b66a4* obj);
void fn_71006fdba4(UnkTU1118Resettable* self);  // Resets the path-following state.
void fn_71006fc4fc(UnkTU1118Object* self, u32 id);
