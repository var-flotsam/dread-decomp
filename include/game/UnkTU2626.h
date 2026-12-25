#pragma once

// UnkTU2626: functions of this translation unit that other files call (tools/tu_map.py unit 2626,
// 0x7100fcd380-0x7100fce7dc). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/snd/SoundHandle.h"
#include "types.h"
// A voice call on the sound player.
base::snd::SoundHandle fn_7100fcdf00(void* player, f32 volume, const base::global::CStrId& name, bool arg3);
