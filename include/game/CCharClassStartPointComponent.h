#pragma once

// CCharClassStartPointComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2717,
// 0x710116aa9c-0x710116d334). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkXformNode.h"
#include "game/UnkTUProperty.h"
#include "types.h"

struct UnkGeneratorTarget_ovb0120;

void fn_710116c5dc(void* target, void* object);
bool fn_710116c128(UnkGeneratorTarget_ovb0120* self, const base::math::Vector3* offset, const base::math::Vector3* angle, bool flag);
extern UnkPropertyEx<> g_unk_7172a0a5e8;

namespace unk_static_init {
struct UnkEnumType;  // game_5821e4/UnkStaticInit.h: a reflected enum type object
}  // namespace unk_static_init
// The start points' reflected enum type object.
extern unk_static_init::UnkEnumType g_unk_7172a0a4a8;
