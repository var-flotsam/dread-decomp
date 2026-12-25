#pragma once

// lua_bind: functions of this translation unit that other files call (tools/tu_map.py unit 2667,
// 0x7101097e40-0x710109c64c). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "game/UnkGuiDisplayObject.h"
#include "types.h"

struct lua_State;

const base::global::CRntString** fn_710109c444(void* vec, u32 index);
UnkGuiDisplayObject* fn_710109b870(lua_State* L, int index);
