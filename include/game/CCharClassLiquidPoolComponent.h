#pragma once

// CCharClassLiquidPoolComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1394,
// 0x71008fdfb8-0x71009058b0). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkWaterPoolComponent_b53;

namespace base {
template <class Tag, class K, class V>
struct UnkKeyedArray;
}
struct UnkValue_0x10;
struct UnkKeyedValues_71009046bc;
struct UnkWaterPoolComponent_b0086;
struct UnkLiquidPoolComponent_ovb0075;
struct UnkLiquidPoolActor_ovb0075;
struct UnkLiquidPoolMover_ovb0075;
struct UnkBaseComponent;
struct UnkPropertyArrays;
struct UnkLavaPool_b48;
struct UnkLiquidPoolLevel;
struct UnkLiquidPool_b44a2;
void fn_7100900928(UnkLiquidPoolLevel* self, f32 fill);
void fn_7100900cf4(UnkLiquidPool_b44a2* self);
void fn_7100901260(UnkLavaPool_b48* self);
f32 fn_7100902abc(void* a);
void CCharClassLiquidPoolComponent_Destroy(UnkBaseComponent* self);
void fn_7100904c48(UnkPropertyArrays* self, u32 capacity);  // Reserve.
extern void* g_unk_7101a80ae8[];
extern base::reflection::CType g_unk_7172733a70;
void CCharClassLiquidPoolComponent_ResetLevelAndSurfaceBox(UnkWaterPoolComponent_b0086* self);
void fn_71009014a8(UnkLiquidPoolComponent_ovb0075* self, base::math::Vector3 pos);
UnkLiquidPoolMover_ovb0075* fn_71009019bc(UnkLiquidPoolActor_ovb0075* actor);
void* fn_7100901264(base::UnkKeyedArray<UnkKeyedValues_71009046bc, u64, UnkValue_0x10>* a, UnkValue_0x10* value);  // erases one entry
void fn_71009000bc(UnkWaterPoolComponent_b53* object);
