#pragma once

// CLandmarkComponent: functions of this translation unit that other files call (tools/tu_map.py unit 1353,
// 0x71008a2d6c-0x71008a3674). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkLuaNode_b0160;
UnkLuaNode_b0160* CLandmarkComponent_FindById(const base::global::CStrId* id);
// The landmark's position and its angles.
base::math::Vector3 fn_71008a32f8(UnkLuaNode_b0160* node);
base::math::Vector3 fn_71008a3314(UnkLuaNode_b0160* node);
