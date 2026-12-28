#pragma once

// UnkTU2203: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2203,
// 0x7100c94244-0x7100c948bc). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/TypeConverter.h"
#include "base/global/CStrId.h"
#include "types.h"

struct UnkReflType;
struct UnkTUHeader;

void fn_7100c94244();
void fn_7100c94690(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100c9469c(void* dst, const void* src) __attribute__((visibility("hidden")));
extern char g_unk_71727953c0;
extern UnkTUHeader g_unk_7172795408 __attribute__((visibility("hidden")));
extern base::reflection::TypeConverter g_unk_71727953c8;
extern base::reflection::TypeConverter g_unk_71727953e8;
void fn_7100c94510(UnkReflType* self, const base::global::CStrId& name, void (*init)(), void* extra);
