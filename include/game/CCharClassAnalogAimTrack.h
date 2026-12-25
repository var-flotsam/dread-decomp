#pragma once

// CCharClassAnalogAimTrack: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2320,
// 0x7100cead10-0x7100ceb800). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/TypeConverter.h"
#include "base/global/CStrId.h"
#include "types.h"
#include "base/reflection/TypeObject.h"

struct UnkReflType;
struct UnkTUHeaderAndClass;

void fn_7100ceb15c();
void fn_7100ceb4cc(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100ceb4d8(void* dst, const void* src) __attribute__((visibility("hidden")));
extern char g_unk_71727a0730;
extern char g_unk_71727a0850;
namespace CCharClassAnalogAimTrack { enum class EAbortAnalogAimInput : s32; }
template <> UnkReflType base::reflection::TypeObject<CCharClassAnalogAimTrack::EAbortAnalogAimInput, UnkReflType>::object asm("g_type_CCharClassAnalogAimTrack_EAbortAnalogAimInput");
extern UnkTUHeaderAndClass g_unk_71727a0898 __attribute__((visibility("hidden")));
extern base::reflection::TypeConverter g_unk_71727a0858;
extern base::reflection::TypeConverter g_unk_71727a0878;
void fn_7100ceb308(UnkReflType* self, const base::global::CStrId& name, void (*init)(), void* extra);
