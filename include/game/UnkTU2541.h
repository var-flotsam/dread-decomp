#pragma once

// UnkTU2541: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2541,
// 0x7100daf1cc-0x7100db23bc). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/TypeConverter.h"
#include "base/global/CStrId.h"
#include "types.h"
#include "base/reflection/TypeObject.h"

struct UnkReflType;
struct UnkTUHeader;

void fn_7100daf1cc();
void fn_7100db2038(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100db2044(void* dst, const void* src) __attribute__((visibility("hidden")));
extern char g_unk_71727bc988;
enum class EAmiibo : s32;
template <> UnkReflType base::reflection::TypeObject<EAmiibo, UnkReflType>::object asm("g_unk_71727bc870");
extern UnkTUHeader g_unk_71727bc9d0 __attribute__((visibility("hidden")));
extern base::reflection::TypeConverter g_unk_71727bc990;
extern base::reflection::TypeConverter g_unk_71727bc9b0;
void fn_7100daf558(UnkReflType* self, const base::global::CStrId& name, void (*init)(), void* extra);
