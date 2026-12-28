#pragma once

// UnkTU1629: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1629,
// 0x7100acd79c-0x7100ad2c70). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

struct UnkReflType;
struct UnkTUHeader;

void fn_7100ad04c4(void* self);
void fn_7100acf988(void* self, void* other);
void fn_7100acd79c();
void fn_7100acea3c();
void fn_7100acf020();
extern char g_unk_7172755fa8;
extern char g_unk_7172755fa9;
extern char g_unk_7172755faa;
extern char g_unk_71727560e8;
extern char g_unk_71727560e9;
extern char g_unk_7172756228;
extern char g_unk_7172756229;
extern char g_unk_71727563a0;
extern char g_unk_71727563a1;
extern UnkReflType g_type_SWorldGraphNode;
UnkReflType* fn_7100ace884();
UnkReflType* fn_7100ace960();
UnkReflType* fn_7100acef44();
UnkReflType* fn_7100acf528();
UnkReflType* fn_7100acf7f8();
extern UnkReflType g_unk_7172755fb0;
extern UnkReflType g_unk_71727560f0;
extern UnkReflType g_type_CRntVector_SWorldGraphNode;
extern UnkTUHeader g_unk_71727568f8 __attribute__((visibility("hidden")));
void fn_7100acf604(UnkReflType* self, const base::global::CStrId& name, void* a, void* b);
void fn_7100ace28c(UnkReflType* self, const base::global::CStrId& name, UnkReflType* base, void* a, void (*init)(), void* b);
void fn_7100acedc0(UnkReflType* self, const base::global::CStrId& name, UnkReflType* base, void* a, void (*init)(), void* b);
void fn_7100acf3a4(UnkReflType* self, const base::global::CStrId& name, UnkReflType* base, void* a, void (*init)(), void* b);
