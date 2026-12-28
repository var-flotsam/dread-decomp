#pragma once

// UnkTU2645: functions of this translation unit that other files call (tools/tu_map.py unit 2645,
// 0x710101e754-0x710101facc). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/snd/SoundHandle.h"
#include "types.h"

// Plays the sound a description (game/sound/UnkSoundDesc.h) describes.
base::snd::SoundHandle fn_710101f154(void* player, const u32* params);
// Plays a sound file at a position unless the player already holds a sound for that path. `mode` is the
// description's second word.
void fn_710101f3d4(void* fx, const base::global::CFilePathStrId* id, const f32* position, bool a, u32 mode, f32 c,
                   f32 d, f32 e, f32 f, f32 g);
