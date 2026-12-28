#pragma once

// UnkTU2528: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2528,
// 0x7100d975d8-0x7100d9cf1c). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTUInit.h"
#include "base/reflection/TypeConverter.h"
#include "base/global/CStrId.h"
#include "base/global/CFilePathStrId.h"
#include "types.h"
#include "base/reflection/TypeObject.h"

struct UnkPathId_ovb0109;
struct UnkIdRecord60;
struct UnkLightsElem_b42a3;
struct UnkReflType;
struct UnkTUHeader;

void fn_7100d975d8();
void fn_7100d97964();
void fn_7100d97db0();
void fn_7100d9b7a4(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100d9b7b0(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100d9b7bc(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100d9b7c8(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100d9b7d4(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100d9b7e0(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100d9b7ec(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100d9b7f8(void* dst, const void* src) __attribute__((visibility("hidden")));
extern char g_unk_71727ba3f8;
extern char g_unk_71727ba598;
extern char g_unk_71727ba758;
extern char g_unk_71727ba759;
extern char g_unk_71727ba75a;
UnkReflType* fn_7100d9af70();
UnkReflType* fn_7100d9b04c();
extern UnkReflType g_type_CLightInfo;
extern UnkTUHeader g_unk_71727ba980 __attribute__((visibility("hidden")));
enum class ELightType : u32;
template <> UnkReflType base::reflection::TypeObject<ELightType, UnkReflType>::object asm("g_type_ELightType");
enum class ELightAttachment : u32;
template <> UnkReflType base::reflection::TypeObject<ELightAttachment, UnkReflType>::object asm("g_type_ELightAttachment");
extern base::reflection::TypeConverter g_unk_71727ba400;
extern base::reflection::TypeConverter g_unk_71727ba420;
extern base::reflection::TypeConverter g_unk_71727ba440;
extern base::reflection::TypeConverter g_unk_71727ba460;
extern base::reflection::TypeConverter g_unk_71727ba5a0;
extern base::reflection::TypeConverter g_unk_71727ba5c0;
extern base::reflection::TypeConverter g_unk_71727ba5e0;
extern base::reflection::TypeConverter g_unk_71727ba600;
void fn_7100d977e4(UnkReflType* self, const base::global::CStrId& name, void (*init)(), void* extra);
void fn_7100d97c30(UnkReflType* self, const base::global::CStrId& name, void (*init)(), void* extra);
void fn_7100d99934(UnkReflType* self, const base::global::CStrId& name, UnkReflType* base, void* a, void (*init)(), void* b);
void fn_7100d9b18c(UnkIdRecord60* self, UnkIdRecord60* other);
void fn_7100d9bffc(UnkLightsElem_b42a3* self, const UnkLightsElem_b42a3* other);
void fn_7100d9b128(UnkLightsElem_b42a3* self);
base::global::CFilePathStrId fn_7100d9b3e0(const UnkPathId_ovb0109& path);
