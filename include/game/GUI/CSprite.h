#pragma once

// CSprite: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2756,
// 0x71011f688c-0x71011fb0b0). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGuiDisplayObject.h"
#include "types.h"
extern const char* const g_unk_7101cb6858[2];
void fn_71011f9878(UnkGuiDisplayObject* sprite);
// A GUI::CSprite's constructor (the object is 0x1f0 bytes).
void fn_71011f890c(UnkGuiDisplayObject* self);
