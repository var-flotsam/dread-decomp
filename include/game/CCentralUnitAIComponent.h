#pragma once

// CCentralUnitAIComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 614,
// 0x71004030f0-0x7100407b50). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

struct UnkCentralUnitDoor_b46a2;
struct UnkAIComponent;

extern void* g_unk_7101a33fa0[];  // A vtable.
bool fn_7100405d58(UnkAIComponent* component, s32 link, u32 rinka_kind);  // whether a Rinka was shot
void* fn_71004067a4(void*);
extern void* g_unk_7101a337d8[];
UnkCentralUnitDoor_b46a2* fn_71004056fc(void* object);
extern base::global::CStrId g_unk_71726c4110 __attribute__((visibility("hidden")));
extern base::global::CStrId g_unk_71726c4118 __attribute__((visibility("hidden")));
extern base::global::CStrId g_unk_71726c4120 __attribute__((visibility("hidden")));
extern base::global::CStrId g_unk_71726c4130 __attribute__((visibility("hidden")));
extern base::global::CStrId g_unk_71726c4140 __attribute__((visibility("hidden")));
void* fn_7100405ba0(void* object);
void* fn_7100405c7c(void* object);
