#pragma once

// UnkTU2571: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2571,
// 0x7100ec65fc-0x7100eca4ec). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

struct UnkMusicEntry_b0166;
struct UnkMusicList_b0166;

void fn_7100ec65fc(u8* self);
extern base::global::CStrId g_unk_71729ce198 __attribute__((visibility("hidden")));
extern base::global::CStrId g_unk_71729ce1a0[3] __attribute__((visibility("hidden")));
f32 fn_7100ec73b4(u8* self);
UnkMusicEntry_b0166* fn_7100ec9780(UnkMusicList_b0166* self, u32 index);

// The progress statistics' three counters.
struct UnkCounters2571 {
    u32* values;   // three
    bool enabled;  // 0x8

    u32 Get(s32 index) const { return values[index]; }
};
// Stores one counter under its name in the blackboard.
void fn_7100ec6a6c(UnkCounters2571* self, u32 index);
