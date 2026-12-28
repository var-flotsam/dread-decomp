#pragma once

// CEvent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 41,
// 0x7100066630-0x71000684e4). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "types.h"

struct UnkWideTextCmp;
struct UnkLayoutText;
struct UnkTextCommand;
void fn_71000673e8(UnkLayoutText* text, const UnkTextCommand* command);
struct UnkWideStr_0x20;
void fn_7100067ea4(void* self);  // The event base's constructor.
void fn_7100066e44(void* text);
void fn_7100066b38(UnkWideStr_0x20* self, const char* str);
void fn_710006663c(u64* out, const char* str);
void fn_7100066828(void* thread, u32 a);
void fn_7100067ed4(void* self);  // Derived classes call it as their base's destructor.
void fn_710006686c(void* thread);
void fn_7100066cac(void* self, const void* other);
u32 fn_7100066930(u32 n);
bool fn_71000669a0(u32 n);
void fn_7100066a50(void* text, const char32_t* value);
extern char g_unk_7101a1a0d0[];  // The text's vtable (the object points 0x10 past it).
void fn_7100066af0(UnkLayoutText* self, const char32_t* text);
u64* fn_7100066630(u64* out, const base::global::CRntString* str);  // The string's key (its CRC-64) into *out.
bool fn_7100066744(void* thread, const char* name, void (*entry)(void*), u32 a, u32 b, void* arg);
void fn_7100066854(void*, s32 ms);
void fn_7100066674(void* event, bool flag);
namespace nn::os {
struct LightEventType;
}
void fn_7100066698(nn::os::LightEventType* event);  // Signals a light event (a call of nn::os::SignalLightEvent).
void fn_710006669c(nn::os::LightEventType* event);  // Waits on a light event (the engine's wrapper).
// The empty wide string in .rodata that this unit's wide-text functions fall back to and compare against.
extern const wchar_t g_unk_7101647684[] __attribute__((visibility("hidden")));
void fn_7100066d4c(UnkLayoutText* self, const UnkLayoutText* other);
char* fn_7100066a30(char* p0, char* p1);
void fn_7100066eac(char* p0);
bool fn_7100067130(const UnkWideTextCmp* self, const UnkWideTextCmp* other);
void fn_7100067430(UnkLayoutText* self, u32 c);
