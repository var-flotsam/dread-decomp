#pragma once

// CAnimatedNodeDef: functions and globals of this translation unit that other files use (tools/tu_map.py unit 398,
// 0x71002d32a0-0x71002d4920). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

namespace unk_static_init {
struct UnkEnumType;  // game_5821e4/UnkStaticInit.h: a reflected enum type object
}  // namespace unk_static_init
extern void* g_unk_7101a21718[];  // The base class's vtable.
extern void* g_unk_7101a216e8[];  // The class's vtable.
void fn_71002d3b70(unk_static_init::UnkEnumType* type, const base::global::CStrId& name, void (*factory)(), void* arg);
