#pragma once

// UnkTU2578: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2578,
// 0x7100ef3494-0x7100f02740). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkStruct_0x128;
void fn_7100ef3494(UnkStruct_0x128* self);
// Plays the sound or video `channel`, resuming one that waits in the list at +0xb0. True when it was playing already or
// has been started from the beginning; false when it was resumed or could not be played.
bool fn_7100f01838(UnkStruct_0x128* self, u32 channel);
// Appends `channel` to the manager's list at +0xb0 when it is known and not listed yet (loading it through
// fn_7100f00af4 first if needed); returns false when it cannot. Not decompiled yet.
bool fn_7100f014e8(UnkStruct_0x128* self, u32 channel);
void fn_7100f00714(UnkStruct_0x128* self);
bool fn_7100f00f4c(UnkStruct_0x128*, u32, bool);
void fn_7100f003e8(UnkStruct_0x128* self, s32 value);
bool fn_7100f00a24(UnkStruct_0x128* self, u32 mode);
extern void* g_unk_7101caa208[];
extern void* g_unk_7101caa228[];
void fn_7100f011c4(UnkStruct_0x128* self, u32 mode);
bool fn_7100f00778(UnkStruct_0x128* self);
bool fn_7100f0220c(UnkStruct_0x128*, u32);
