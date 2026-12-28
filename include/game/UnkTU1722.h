#pragma once

// UnkTU1722: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1722,
// 0x7100b81620-0x7100b84da4). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

struct UnkLabelSource;
struct UnkLabelVec2;
struct UnkReflType;
struct UnkTUHeader;

void fn_7100b81620();
void fn_7100b818b0();
void fn_7100b81cf8();
void fn_7100b822dc();
extern char g_unk_7172767ce8;
extern char g_unk_7172767e28;
extern char g_unk_7172767e29;
extern char g_unk_7172767e2a;
extern char g_unk_7172767e2b;
extern char g_unk_7172767f68;
extern char g_unk_7172767f69;
extern char g_unk_71727680a8;
extern char g_unk_71727680a9;
extern char g_unk_7172768220;
UnkReflType* fn_7100b81b40();
UnkReflType* fn_7100b81c1c();
UnkReflType* fn_7100b82200();
UnkReflType* fn_7100b827e4();
UnkLabelVec2 fn_7100b82b18(const UnkLabelSource* source, s32 frame);
extern UnkReflType g_unk_7172767bb0;
extern UnkReflType g_unk_7172767cf0;
extern UnkReflType g_unk_7172767e30;
extern UnkReflType g_unk_7172767f70;
extern UnkReflType g_type_CRntVector_GUI_CSpriteSheetItem_ptr;
extern UnkTUHeader g_unk_7172768668 __attribute__((visibility("hidden")));
void fn_7100b828c0(UnkReflType* self, const base::global::CStrId& name, void* a, void* b);
void fn_7100b8172c(UnkReflType* self, const base::global::CStrId& name, UnkReflType* base, void* a, void (*init)(), void* b);
void fn_7100b819bc(UnkReflType* self, const base::global::CStrId& name, UnkReflType* base, void* a, void (*init)(), void* b);
void fn_7100b8207c(UnkReflType* self, const base::global::CStrId& name, UnkReflType* base, void* a, void (*init)(), void* b);
void fn_7100b82660(UnkReflType* self, const base::global::CStrId& name, UnkReflType* base, void* a, void (*init)(), void* b);
