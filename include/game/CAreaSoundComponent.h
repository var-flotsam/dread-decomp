#pragma once

// CAreaSoundComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2721,
// 0x710117f300-0x7101181990). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkSoundCtl_l199ac4;

extern char g_unk_7101cb48a0[];
void fn_7100718388(void* self, void* arg);
void fn_71011814dc(UnkSoundCtl_l199ac4* self, f32 volume, f32 time);
void fn_7101181520(UnkSoundCtl_l199ac4* self, f32 volume, f32 time);
void fn_7101181564(UnkSoundCtl_l199ac4* self, f32 volume, f32 time);
