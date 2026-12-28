#pragma once

// UnkTU50: functions and globals of this translation unit that other files use (tools/tu_map.py unit 50,
// 0x7100071dac-0x7100072564). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkRumbleEffect_l073f48;
struct UnkHandle;

void fn_7100072328(void* rumble, f32 time, f32 value);
extern UnkHandle g_unk_7101d586c0;  // The null handle.
void fn_7100072030(void* rumble, void* arg);
void fn_7100071e9c(UnkRumbleEffect_l073f48* effect);
void fn_7100072484(char* p0, char* p1);
