#pragma once

// IPath: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2532,
// 0x7100da3810-0x7100da4084). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/TypeConverter.h"
#include "base/global/CStrId.h"
#include "types.h"
#include "base/reflection/TypeObject.h"

struct UnkReflType;
struct UnkTUHeader;

void fn_7100da3810();
void fn_7100da3e00(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100da3e0c(void* dst, const void* src) __attribute__((visibility("hidden")));
extern char g_unk_71727bba00;
extern char g_unk_71727bba48;
namespace IPath { enum class EType : s32; }
template <> UnkReflType base::reflection::TypeObject<IPath::EType, UnkReflType>::object asm("g_type_IPath_EType");
extern UnkTUHeader g_unk_71727bba50 __attribute__((visibility("hidden")));
extern UnkReflType g_unk_71727bba70 __attribute__((visibility("hidden")));
extern base::reflection::TypeConverter g_unk_71727bba08;
extern base::reflection::TypeConverter g_unk_71727bba28;
void fn_7100da3a1c(UnkReflType* self, const base::global::CStrId& name, void (*init)(), void* extra);
