#pragma once

// CRinkaUnitComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 981,
// 0x710065e7c0-0x7100661678). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector4D.h"
#include "types.h"

struct UnkRinkaEntry_ruc;
extern const base::math::CVector4D g_unk_7101647634;  // A read-only four-float value; the unit hands it to its actor's target.
extern void* g_unk_7101a5bc30[];  // The component's vtable.
extern void* g_unk_7101a5be00[];  // The value holders' vtable.
extern void* g_unk_7101a5be58[];  // The member's vtable.
extern UnkRinkaEntry_ruc* g_unk_71726fd110[2] __attribute__((visibility("hidden")));
