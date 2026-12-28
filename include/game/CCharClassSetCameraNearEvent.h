#pragma once

// CCharClassSetCameraNearEvent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2278,
// 0x7100cd11d0-0x7100cd2190). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/TypeConverter.h"
#include "base/global/CStrId.h"
#include "types.h"
#include "base/reflection/TypeObject.h"

struct UnkReflType;
struct UnkTUHeaderAndClass;

void fn_7100cd17a8();
void fn_7100cd1c90(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100cd1c9c(void* dst, const void* src) __attribute__((visibility("hidden")));
extern char g_unk_717279caf8;
extern char g_unk_717279cc18;
namespace CCharClassSetCameraNearEvent { enum class EDir : s32; }
template <> UnkReflType base::reflection::TypeObject<CCharClassSetCameraNearEvent::EDir, UnkReflType>::object asm("g_type_CCharClassSetCameraNearEvent_EDir");
extern UnkTUHeaderAndClass g_unk_717279cc60 __attribute__((visibility("hidden")));
extern base::reflection::TypeConverter g_unk_717279cc20;
extern base::reflection::TypeConverter g_unk_717279cc40;
void fn_7100cd1954(UnkReflType* self, const base::global::CStrId& name, void (*init)(), void* extra);
