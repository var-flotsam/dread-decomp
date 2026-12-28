#pragma once

// CCollider: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2503,
// 0x7100d361bc-0x7100d454f8). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkColliderShapeHolder_b46a3;
struct UnkColliderShape_b46a3;
// Gives the shape to the collider, which owns it when `owned` (src/game/logic/collision/CCollider/CCollider_SetShape_b46.cpp).
void CCollider_SetShape(UnkColliderShapeHolder_b46a3* self, UnkColliderShape_b46a3* shape, bool owned);
struct UnkPtrArray_ovb0034;
struct UnkPtrArrays_ovb0034;
namespace base::math { struct Matrix44; }
struct UnkShape;
struct UnkObj_71007e44b8;
struct UnkTriggerCollider_b0058;
void fn_7100d36d30(UnkTriggerCollider_b0058* self, void* shape);
void fn_7100d36624(UnkObj_71007e44b8* self);  // Constructor.
struct UnkCollider188;
// Moves `other` into the uninitialised `self` (game/logic/collision/UnkCollider188.h): the base part
// (fn_7100d3678c), a node-by-node copy of the handler list and the used slots; the shape and its owner flag
// are copied and then cleared again.
void fn_7100d36688(UnkCollider188* self, UnkCollider188* other);
extern char g_unk_7101aa85b0[];
extern char g_unk_7101aa8660[];
base::math::Matrix44 fn_7100d36a2c(UnkShape* shape);
void fn_7100d43e70(UnkPtrArrays_ovb0034* self, const UnkPtrArray_ovb0034* value);
void fn_7100d36e24(UnkTriggerCollider_b0058* self, void* shape);
