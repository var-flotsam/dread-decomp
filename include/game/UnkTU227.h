#pragma once

// UnkTU227: functions of this translation unit that other files call (tools/tu_map.py unit 227,
// 0x710019ea5c-0x710019fe7c). One declaration per symbol: include this instead of declaring one.
// Names and layouts are placeholders.
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkSphereSource;
// The source's centre and radius (the radius stays -1 when it has none).
void fn_710019fc40(UnkSphereSource* self, base::math::CVector3D* center, f32* radius);
