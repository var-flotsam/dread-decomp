#pragma once

// UnkTU1325: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1325,
// 0x710086f350-0x710087043c). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
void fn_710086f870(void* block, void* arg);
struct UnkTimedList_b0169;
struct UnkTimedEntry_b0169;
// Appends the entry's contents to the list as a new node (src/game/UnkTU1325/UnkTU1325_keyedlist_ovb0169.cpp).
void fn_710086f9e0(UnkTimedList_b0169* self, UnkTimedEntry_b0169* other);
void fn_7100870150(void* block, void* arg);
extern void* g_unk_7101a7a548[];
