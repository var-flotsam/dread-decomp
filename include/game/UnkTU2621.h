#pragma once

// UnkTU2621: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2621,
// 0x7100fc3510-0x7100fc71ac). One declaration per symbol: include this instead of declaring one.
// Inferred names, layouts and comments are unchecked unless marked.
#include "types.h"
extern u8 g_unk_71729f0020[] __attribute__((visibility("hidden")));

// Copy-constructs a scenario load request's entry in place from another.
struct UnkEntry_b0235;
void fn_7100fc6fc0(UnkEntry_b0235* self, const UnkEntry_b0235* other);
u64 fn_7100fc3510();
