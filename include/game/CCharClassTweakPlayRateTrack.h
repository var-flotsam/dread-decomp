#pragma once

// CCharClassTweakPlayRateTrack: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2163,
// 0x7100c5eb80-0x7100c61e68). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// The tunable g_tunable_char_class_tweak_play_rate_track, as far as its readers and writers go.
struct UnkGlobal2 {
    u8 pad_0x0[0x40];
    u32 field_0x40;
    u8 pad_0x44[0x38];
    f32 field_0x7c;
    f32 field_0x80;
};
extern UnkGlobal2 g_tunable_char_class_tweak_play_rate_track;
