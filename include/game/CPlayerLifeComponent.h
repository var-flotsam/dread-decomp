#pragma once

// CPlayerLifeComponent: globals of this translation unit that other files use (tools/tu_map.py unit 2716,
// 0x7101161bb0-0x710116aa9c). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkPlayerLife_ovb0049;
struct UnkGrabLife_A2_b71;
struct UnkGrabRequest_A2_b71;
struct UnkPlayerLifeTunable;
extern UnkPlayerLifeTunable g_tunable_player_life_component;  // CTunablePlayerLifeComponent (game/UnkPlayerLifeTunable.h)
u32 fn_7101166c6c(UnkGrabLife_A2_b71* self, UnkGrabRequest_A2_b71* request);
void fn_7101164cc0(UnkPlayerLife_ovb0049* self);
void fn_710116a168(void* target, void* key);
void fn_710116a170(void* self, void* item);
// The low-life timeline ids the life and timing functions start and stop.
extern const u64 g_unk_710164d050;
extern const u64 g_unk_710164d058;
extern const u64 g_unk_710164d060;
