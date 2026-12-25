#pragma once

// CTunableArenaManager: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2558,
// 0x7100e140c0-0x7100e16e60). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNoArg.h"
#include "base/global/CStrId.h"
#include "game/UnkTUProperty.h"
#include "base/global/CRntString.h"
#include "types.h"

struct CBlackboard;
struct UnkArenaEntry_ovb0108;
struct UnkGameManagerSub_0x608;
struct UnkArenaItemDef_ovb0108;
struct UnkProperty;
struct UnkTUHeader;

void fn_7100e140c0(void* p);
extern void* g_unk_7101aa9c38[];
extern void* g_unk_7101aa9c90[];
extern char g_unk_71727c09c0;
extern UnkProperty g_unk_71727c0970;  // "AllDead".
void fn_7100e165e8(UnkProperty* p);
// Finds the object named "TG" and `id` without its first two characters. The first argument register is never read.
void* fn_7100e161c0(UnkNoArg, const base::global::CStrId& id);
extern UnkProperty g_unk_71727c0920;
extern UnkProperty g_unk_71727c0948;
extern UnkProperty g_unk_71727c0998;
extern UnkTUHeader g_unk_71727c0a38 __attribute__((visibility("hidden")));
extern base::global::CStrId g_unk_71727c0918;
extern UnkTunable g_tunable_arena_manager;
extern base::global::CRntString g_unk_71727c0a58 __attribute__((visibility("hidden")));
void fn_7100e14fc8(UnkArenaEntry_ovb0108* entry, UnkGameManagerSub_0x608* owner, CBlackboard* blackboard);
void fn_7100e15cec(UnkArenaEntry_ovb0108* entry, UnkGameManagerSub_0x608* owner, CBlackboard* blackboard, UnkArenaItemDef_ovb0108* item);
