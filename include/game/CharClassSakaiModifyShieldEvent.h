#pragma once

// CharClassSakaiModifyShieldEvent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1838,
// 0x7100bcdd30-0x7100bce864). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/TypeConverter.h"
#include "base/global/CStrId.h"
#include "types.h"
#include "base/reflection/TypeObject.h"

struct UnkReflType;
struct UnkTUHeader;

void fn_7100bcdd30();
void fn_7100bce500(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100bce50c(void* dst, const void* src) __attribute__((visibility("hidden")));
extern char g_unk_7172772cc8;
extern char g_unk_7172772d10;
enum class EShieldAction : s32;
template <> UnkReflType base::reflection::TypeObject<EShieldAction, UnkReflType>::object asm("g_type_EShieldAction");
extern UnkTUHeader g_unk_7172772d18 __attribute__((visibility("hidden")));
extern UnkReflType g_unk_7172772d38 __attribute__((visibility("hidden")));
extern base::reflection::TypeConverter g_unk_7172772cd0;
extern base::reflection::TypeConverter g_unk_7172772cf0;
void fn_7100bcde7c(UnkReflType* self, const base::global::CStrId& name, void (*init)(), void* extra);
