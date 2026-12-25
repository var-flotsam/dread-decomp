#pragma once

// UnkTU2180: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2180,
// 0x7100c79130-0x7100c7aaec). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/TypeConverter.h"
#include "base/global/CStrId.h"
#include "types.h"
#include "base/reflection/TypeObject.h"

struct UnkReflType;
struct UnkTUHeader;

void fn_7100c79130();
void fn_7100c7a8c0(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100c7a8cc(void* dst, const void* src) __attribute__((visibility("hidden")));
extern char g_unk_7172792120;
namespace game::curves { enum class EProcessorType : s32; }
template <> UnkReflType base::reflection::TypeObject<game::curves::EProcessorType, UnkReflType>::object asm("g_unk_7172792008");
extern UnkTUHeader g_unk_7172792168 __attribute__((visibility("hidden")));
extern base::reflection::TypeConverter g_unk_7172792128;
extern base::reflection::TypeConverter g_unk_7172792148;
void fn_7100c797bc(UnkReflType* self, const base::global::CStrId& name, void (*init)(), void* extra);
