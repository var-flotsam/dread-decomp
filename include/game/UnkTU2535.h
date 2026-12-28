#pragma once

// UnkTU2535: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2535,
// 0x7100da4720-0x7100da56a4). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/TypeConverter.h"
#include "types.h"

struct UnkReflType;
struct UnkTUHeader;
struct UnkPair16;

void fn_7100da4720();
void* fn_7100da5184(void*, char*) __attribute__((visibility("hidden")));
extern char g_unk_71727bbfa0;
extern char g_unk_71727bbfa1;
extern UnkPair16 g_unk_71727bbfd8;
UnkReflType* fn_7100da4cf0();
extern UnkTUHeader g_unk_71727bc0f8 __attribute__((visibility("hidden")));
extern base::global::CStrId g_unk_71727bbfc8;
extern base::global::CStrId g_unk_71727bbfd0;
extern base::reflection::TypeConverter g_unk_71727bbfa8;
void fn_7100da4a08(UnkReflType* self, const base::global::CStrId& name, UnkReflType* base, void* a, void (*init)(), void* b);
