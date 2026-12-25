#pragma once

// UnkTU2559: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2559,
// 0x7100e16e60-0x7100e1bc3c). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/TypeConverter.h"
#include "types.h"
#include "base/reflection/TypeObject.h"

struct UnkReflType;
struct UnkTUHeader;
struct UnkLoadCheckPointSingleton_ovb0118;
void fn_7100e16e60();
void fn_7100e1793c();
void fn_7100e17cc8(UnkLoadCheckPointSingleton_ovb0118* self);
void fn_7100e19954(UnkLoadCheckPointSingleton_ovb0118* self, bool flag);
void fn_7100e1b5c8(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100e1b5d4(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100e1b5e0(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100e1b5ec(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100e1b5f8(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100e1b604(void* dst, const void* src) __attribute__((visibility("hidden")));
extern char g_unk_71727c0cd8;
extern char g_unk_71727c0e10;
extern char g_unk_71727c0f70;
enum class ETooltipCond : s32;
template <> UnkReflType base::reflection::TypeObject<ETooltipCond, UnkReflType>::object asm("g_unk_71727c0bc0");
// A set of tooltip conditions, one bit each.
struct TTooltipConditions {
    u32 bits;

    TTooltipConditions() : bits(0) {}
    TTooltipConditions(const TTooltipConditions& other) : bits(other.bits) {}

    void Set(ETooltipCond condition) { bits |= 1u << static_cast<u32>(condition); }
    bool Test(u32 i) const { return ((bits >> i) & 1) != 0; }
};
TTooltipConditions fn_7100e1a27c();  // the conditions that hold now
template <> UnkReflType base::reflection::TypeObject<TTooltipConditions, UnkReflType>::object asm("g_unk_71727c0d20");
enum class ETooltipType : s32;
template <> UnkReflType base::reflection::TypeObject<ETooltipType, UnkReflType>::object asm("g_unk_71727c0e58");
extern UnkTUHeader g_unk_71727c0fb8 __attribute__((visibility("hidden")));
void fn_7100e177ec(UnkReflType* self, const base::global::CStrId& name, void* extra);
extern base::reflection::TypeConverter g_unk_71727c0ce0;
extern base::reflection::TypeConverter g_unk_71727c0d00;
extern base::reflection::TypeConverter g_unk_71727c0e18;
extern base::reflection::TypeConverter g_unk_71727c0e38;
extern base::reflection::TypeConverter g_unk_71727c0f78;
extern base::reflection::TypeConverter g_unk_71727c0f98;
void fn_7100e1766c(UnkReflType* self, const base::global::CStrId& name, void (*init)(), void* extra);
void fn_7100e17b48(UnkReflType* self, const base::global::CStrId& name, void (*init)(), void* extra);
