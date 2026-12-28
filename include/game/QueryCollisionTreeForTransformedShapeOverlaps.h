#pragma once

// QueryCollisionTreeForTransformedShapeOverlaps: functions of this translation unit that other files call (tools/tu_map.py unit 2510,
// 0x7100d5761c-0x7100d5d23c). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "base/math/CVector.h"
#include "types.h"

struct UnkBvhShape;
struct UnkBvhTree;

UnkColliderResult fn_7100d58ab4(void* a, void* b, base::reflection::ReflectedObject* obj, void* c, void* d, u32 layers, void* e, bool flag);
bool fn_7100d5b720(UnkBvhTree* self, u32 layers, UnkBvhShape* shape, const base::math::CVector2D* delta, void* arg);
