#pragma once

// CGooplotJumpAttack: functions and globals of this translation unit that other files use (tools/tu_map.py unit 848,
// 0x7100594088-0x71005965d8). One declaration per symbol: include this instead of declaring one.
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/math/CVector.h"
#include "types.h"

struct UnkGooplotKeys_ovb0123;
struct UnkGooplotJump_ovb0123;
struct UnkGooplotJumpAttack;
void fn_7100594d5c(UnkGooplotJump_ovb0123* self, u32 state);
// Whether a jump towards the target is clear; the direction to it through `dir`.
bool fn_710059462c(UnkGooplotJumpAttack* self, base::math::CVector3D* dir);
void fn_710059531c(UnkGooplotJump_ovb0123* self, u32 arg);
extern UnkGooplotKeys_ovb0123* g_unk_71726e7000 __attribute__((visibility("hidden")));
