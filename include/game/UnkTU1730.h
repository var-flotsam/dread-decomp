#pragma once

// UnkTU1730: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1730,
// 0x7100b8c7c0-0x7100b8eb60). One declaration per symbol: include this instead of declaring one.
// The globals' names are inferred (data/global_names.csv); their types are in game/AnimTime.h.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/AnimTime.h"
#include "types.h"

// The default blend times: no bone mask (kNoBoneMask), no unit, and -1.0 (0x710164b958) or 0.0 (0x710164b968).
extern ActionBlendTime g_action_blend_time_default;
extern ActionBlendTime g_action_blend_time_zero;

// InitActionEnumStatics' (0x7100b8e430) presets: each origin with each unit.
extern AnimTimeRef g_anim_time_ref_start;                  // absolute, frames, 0.0
extern AnimTimeRef g_anim_time_ref_end;                    // absolute, fraction, 1.0
extern AnimTimeRef g_anim_time_ref_from_playing_frames;    // from the playing animation, frames
extern AnimTimeRef g_anim_time_ref_from_playing_seconds;   // from the playing animation, seconds
extern AnimTimeRef g_anim_time_ref_from_playing_fraction;  // from the playing animation, fraction
extern AnimTimeRef g_anim_time_ref_to_end_frames;          // from the playing animation to its end, frames
extern AnimTimeRef g_anim_time_ref_to_end_seconds;         // from the playing animation to its end, seconds
extern AnimTimeRef g_anim_time_ref_to_end_fraction;        // from the playing animation to its end, fraction
