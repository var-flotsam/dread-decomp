#pragma once

// UnkTU174: functions and globals of this translation unit that other files use (tools/tu_map.py unit 174,
// 0x7100153f40-0x7100154538). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkHeap_71001541a0;
struct UnkObj_71001541a0;
struct UnkUnit174Singleton;
void fn_71001541a0(UnkObj_71001541a0* obj);
void fn_7100154420(void* object);
void fn_7100154020(UnkObj_71001541a0** out, u32 size, const u32* count, void* data, u32 a, u32 b);
UnkUnit174Singleton* fn_7100154470();
extern UnkObj_71001541a0* g_unk_716e27ab38[];  // Slot table.
extern u32 g_unk_716e29ab40;  // Live count.
extern UnkHeap_71001541a0* g_unk_716e29ab50;
extern UnkHeap_71001541a0* g_unk_716e29ab58;
extern const u32 g_unk_7101647e48[] __attribute__((visibility("hidden")));  // element size per format
