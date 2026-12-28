#pragma once

// CEmmySearchingAction: functions and globals of this translation unit that other files use (tools/tu_map.py unit 805,
// 0x7100516bac-0x710051d848). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTUProperty.h"
#include "types.h"

struct UnkEmmySearch_l51a00c;
struct UnkEmmySearchingAction_b63a3;
struct UnkEmmySearchingAction_b0068;

extern void* g_unk_7101a47f88[];
extern void* g_unk_7101a47f48[];
extern void* g_unk_7101a47e90[];
extern void* g_unk_7101a47fa8[];
extern UnkPropertyName g_unk_71726df1a8;

void fn_710051d568();  // The search animation's listener callback.
extern char g_unk_71726df1a0[];
void fn_710051d694(UnkEmmySearchingAction_b0068* self);
void fn_710051d698(UnkEmmySearchingAction_b0068* self);
void fn_7100519b48(UnkEmmySearchingAction_b63a3* self);
bool fn_710051a00c(UnkEmmySearch_l51a00c* self);
extern UnkPropertyName g_unk_71726df1b8;
