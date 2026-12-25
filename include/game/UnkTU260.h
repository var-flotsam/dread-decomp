#pragma once

// UnkTU260: functions and globals of this translation unit that other files use (tools/tu_map.py unit 260,
// 0x71001d948c-0x71001e115c). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector4D.h"
#include "types.h"

struct UnkRenderOwner_b0237;
struct UnkRenderOwner_l1da83c;
extern u32 g_unk_716e595ff4;
extern u32 g_unk_716e595ff8;
extern u32 g_unk_716e596050[16] __attribute__((visibility("hidden")));
void fn_71001da83c(UnkRenderOwner_l1da83c* self, bool a, bool b, u32* values, f32 scale);
extern u8 g_unk_7101a1e970 __attribute__((visibility("hidden")));
extern base::math::CVector4D g_unk_7101a1e98c __attribute__((visibility("hidden")));
extern base::math::CVector4D g_unk_7101a1e99c __attribute__((visibility("hidden")));
extern bool g_unk_716e596028 __attribute__((visibility("hidden")));
extern u8 g_unk_716e596034 __attribute__((visibility("hidden")));
