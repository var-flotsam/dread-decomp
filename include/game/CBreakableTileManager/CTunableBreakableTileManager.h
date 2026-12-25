#pragma once

// CTunableBreakableTileManager: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2215,
// 0x7100ca3be4-0x7100ca6844). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTUProperty.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "types.h"

struct UnkReflType;
struct UnkTUHeader;

void fn_7100ca3be4(void* p);
void fn_7100ca3c84();
void fn_7100ca408c();
void fn_7100ca50bc();
void fn_7100ca56a0();
void fn_7100ca5e60(void*) __attribute__((visibility("hidden")));  // Destroys g_unk_7172796d70.
extern char g_unk_71727967d8;
extern char g_unk_71727967d9;
extern char g_unk_7172796918;
extern char g_unk_7172796919;
extern char g_unk_717279691a;
extern char g_unk_7172796971;
extern char g_unk_7172796972;
extern char g_unk_7172796ab0;
extern char g_unk_7172796ab1;
extern char g_unk_7172796bf0;
extern char g_unk_7172796bf1;
extern char g_unk_7172796d68;
UnkReflType* fn_7100ca3fb0();
UnkReflType* fn_7100ca4214();
UnkReflType* fn_7100ca4f04();
UnkReflType* fn_7100ca4fe0();
UnkReflType* fn_7100ca55c4();
UnkReflType* fn_7100ca5ba8();
extern UnkReflType g_unk_71727966a0;
extern UnkReflType g_type_CBreakableTileManager_STileGroupGroup;
extern UnkReflType g_unk_7172796978;
extern UnkReflType g_unk_7172796ab8;
extern UnkReflType g_type_CRntPooledDictionary_CStrId_CBreakableTileManager_STileGroupGroup;
extern UnkTUHeader g_unk_7172797460 __attribute__((visibility("hidden")));
extern UnkTunable g_tunable_breakable_tile_manager;
extern base::global::CFilePathStrId g_unk_7172796d70[10];  // The breakable block models' paths.
void fn_7100ca5c84(UnkReflType* self, const base::global::CStrId& name, void* a, void* b);
extern base::global::CStrId g_unk_7172796388;
void fn_7100ca3e50(UnkReflType* self, const base::global::CStrId& name, UnkReflType* base, void* a, void (*init)(), void* b);
void fn_7100ca4090(UnkReflType* self, const base::global::CStrId& name, UnkReflType* base, void* a, void (*init)(), void* b);
void fn_7100ca5440(UnkReflType* self, const base::global::CStrId& name, UnkReflType* base, void* a, void (*init)(), void* b);
void fn_7100ca5a24(UnkReflType* self, const base::global::CStrId& name, UnkReflType* base, void* a, void (*init)(), void* b);
