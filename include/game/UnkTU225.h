#pragma once

// UnkTU225: functions of this translation unit that other files call (tools/tu_map.py unit 225,
// 0x710019dcac-0x710019e76c). One declaration per function: include this instead of declaring one.
// Inferred names, layouts and comments are unchecked unless marked.
#include "types.h"

struct UnkKeySetOwner;
struct UnkKeyOwner;
bool fn_710019e100(UnkKeyOwner* self, u64 key);
bool fn_710019e4fc(UnkKeySetOwner* self, u64 key);

struct UnkGfxSceneRegistry;  // game/UnkGfxSceneRegistry.h
void fn_710019dcac(UnkGfxSceneRegistry* self);
void fn_710019e088(UnkGfxSceneRegistry* self);
