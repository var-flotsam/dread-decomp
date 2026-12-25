#pragma once

// CAccessPointComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1581,
// 0x7100a6b5b4-0x7100a75ee0). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTUProperty.h"
#include "types.h"

struct UnkNamedIds;

extern UnkTunable g_tunable_access_point_component;
void fn_7100a72af4(UnkNamedIds* self);
void fn_7100a73ec8(UnkNamedIds* self);
extern void* g_unk_7101a8fe10[];
extern void* g_unk_7101a90320[];
extern const u64 g_unk_710164b548;  // A read-only id the access point hands its user's target and its link.
extern UnkProperty g_unk_717274ec10;
