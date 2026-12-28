#pragma once

// CDoorShieldLifeComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1377,
// 0x71008db1d8-0x71008df16c). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkDoorShieldStore_A4_b76;
void fn_71008db4e4(UnkDoorShieldStore_A4_b76* self);
extern void* g_unk_7101a7ebf8[];
struct UnkDoorLock;
// Turn the door's shield to face `actor`, from the front or from the back.
void fn_71008db24c(UnkDoorLock* door, void* actor);
void fn_71008db440(UnkDoorLock* door, void* actor);
