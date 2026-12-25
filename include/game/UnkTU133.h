#pragma once

// UnkTU133: functions and globals of this translation unit that other files use (tools/tu_map.py unit 133,
// 0x7100145bdc-0x710014699c). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkSwitchObject;

extern char g_unk_7101a1c7d8[];
void fn_7100145f28(UnkSwitchObject* self, const base::math::Vector3* position);
void fn_7100145f3c(UnkSwitchObject* self, const base::math::Vector3* angles);
void fn_7100146380(UnkSwitchObject* self);
