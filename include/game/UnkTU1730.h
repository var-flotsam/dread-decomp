#pragma once

// UnkTU1730: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1730,
// 0x7100b8c7c0-0x7100b8eb60). One declaration per symbol: include this instead of declaring one.
// Names of the globals are placeholders; their types are in game/AnimTime.h.
#include "game/AnimTime.h"
#include "types.h"

// The default blend times: key -1, no unit, and -1.0 (0x710164b958) or 0.0 (0x710164b968).
extern ActionBlendTime g_unk_710164b958;
extern ActionBlendTime g_unk_710164b968;

// InitActionEnumStatics' (0x7100b8e430) presets: each origin with each unit.
extern AnimTimeRef g_unk_7172769740;  // absolute, frames, 0.0
extern AnimTimeRef g_unk_717276974c;  // absolute, fraction, 1.0
extern AnimTimeRef g_unk_7172769758;  // from the player, frames
extern AnimTimeRef g_unk_7172769764;  // from the player, seconds
extern AnimTimeRef g_unk_7172769770;  // from the player, fraction
extern AnimTimeRef g_unk_717276977c;  // from the player to the end, frames
extern AnimTimeRef g_unk_7172769788;  // from the player to the end, seconds
extern AnimTimeRef g_unk_7172769794;  // from the player to the end, fraction
