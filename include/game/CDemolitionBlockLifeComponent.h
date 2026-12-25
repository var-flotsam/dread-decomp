#pragma once

// CDemolitionBlockLifeComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1374,
// 0x71008c4220-0x71008c94d0). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTUProperty.h"
#include "base/math/CVector4D.h"
#include "types.h"

struct UnkDemolitionBlockLifeTU;
struct UnkColorLerp_A4_b75;

extern UnkProperty g_unk_7172730c98;
base::math::UnkVector4D fn_71008c6b0c(UnkColorLerp_A4_b75* self, f32 dt);
extern void* g_unk_7101a7e3c8[];
extern UnkProperty g_unk_7172730cc0;  // "HuskRemoved"
// The unit's other statics, merged into one block.
extern UnkDemolitionBlockLifeTU g_unk_7172730d30 __attribute__((visibility("hidden")));
// The colour of each phase, from the first to the third.
extern const base::math::CVector4D g_unk_710164b020[3] __attribute__((visibility("hidden")));
