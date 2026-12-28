#pragma once

// CLogicShapeComponent: functions of this translation unit that other files call (tools/tu_map.py unit 1402,
// 0x7100912a34-0x7100917364). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkCentralUnitList;
struct UnkReflType;
UnkReflType* fn_7100913068();  // base::reflection::refl_GetType<std::unique_ptr<game::logic::collision::CShape>>.
UnkReflType* fn_71009155a8();  // base::reflection::refl_GetType<game::logic::collision::CShape*>.

namespace unk_static_init {
struct UnkEnumType;  // game_5821e4/UnkStaticInit.h: a reflected type object
}
// The reflected type of CRntSmallDictionary<CStrId, bool> (refl_InitType), built by this unit's static
// initialiser; other units register properties of that type with it.
extern unk_static_init::UnkEnumType g_unk_7172735f58;
UnkCentralUnitList* fn_7100914230();
