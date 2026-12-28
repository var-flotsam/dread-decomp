#pragma once

// GetPositionPlusParentTranslationAndOffset: functions of this translation unit that other files call (tools/tu_map.py unit 1161,
// 0x7100745a7c-0x710074607c). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "types.h"

struct UnkBillboardEntry_be;
struct UnkSwarmMember_l73f888;
void fn_7100745f10(UnkSwarmMember_l73f888* group, f32 radius);
void fn_7100745e74(UnkBillboardEntry_be* self, const base::math::CVector3D* target, bool keep_items);
