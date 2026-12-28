#pragma once

// UnkTU2201: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2201,
// 0x7100c932c4-0x7100c93ff8). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/TypeConverter.h"
#include "base/global/CStrId.h"
#include "types.h"
#include "base/reflection/TypeObject.h"

struct UnkReflType;
struct UnkTUHeader;
struct UnkMaskedId;
void fn_7100c932c4();
void fn_7100c935f0();
void fn_7100c939dc(UnkMaskedId* self);
void fn_7100c93c48(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100c93c54(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100c93c60(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100c93c6c(void* dst, const void* src) __attribute__((visibility("hidden")));
extern char g_unk_71727950c8;
extern char g_unk_7172795228;
namespace cutscene { enum class ETakePlayMode : s32; }
template <> UnkReflType base::reflection::TypeObject<cutscene::ETakePlayMode, UnkReflType>::object asm("g_unk_7172794fb0");
namespace cutscene { enum class EDevelopmentState : s32; }
template <> UnkReflType base::reflection::TypeObject<cutscene::EDevelopmentState, UnkReflType>::object asm("g_type_cutscene_EDevelopmentState");
extern UnkTUHeader g_unk_7172795270 __attribute__((visibility("hidden")));
extern base::reflection::TypeConverter g_unk_71727950d0;
extern base::reflection::TypeConverter g_unk_71727950f0;
extern base::reflection::TypeConverter g_unk_7172795230;
extern base::reflection::TypeConverter g_unk_7172795250;
void fn_7100c93470(UnkReflType* self, const base::global::CStrId& name, void (*init)(), void* extra);
void fn_7100c9385c(UnkReflType* self, const base::global::CStrId& name, void (*init)(), void* extra);
