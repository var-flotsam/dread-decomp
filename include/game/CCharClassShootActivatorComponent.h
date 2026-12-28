#pragma once

// CCharClassShootActivatorComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1346,
// 0x710088d2c4-0x71008969f0). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkSteamJetPart_b49;
struct UnkSteamJetParts_b49;
struct UnkTunable;
struct UnkProperty;
struct UnkEntry;
struct UnkEntryVector;
UnkEntry* fn_7100892528(void* self, u32 key);  // Finds or adds the entry for a key (one copy per map type).
void fn_710089566c(UnkEntryVector* v, const UnkEntry* value);
extern UnkProperty g_unk_717272c420;
void fn_7100895498(UnkEntryVector* v, u32 n);
extern UnkTunable g_tunable_shoot_activator_component;
extern char g_unk_717272c9c0[];  // two listener sets
void fn_7100893a1c(char* self);
extern void* g_unk_7101a7c540[];
UnkSteamJetPart_b49** fn_71008921a0(UnkSteamJetParts_b49* self, u32 index);
