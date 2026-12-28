#pragma once

// CCooldownXBossFireBallDef: functions and globals of this translation unit that other files use (tools/tu_map.py unit 744,
// 0x71004b5188-0x71004c1614). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTUProperty.h"
#include "types.h"

struct UnkEntry_71004cb554;
struct UnkPool_4cb554;

extern char g_unk_7101a3e2b0[];
extern UnkTunable g_tunable_char_class_cooldown_x_boss_wind_tunnel_attack;
extern char g_unk_7101a3e300[];
UnkEntry_71004cb554* fn_71004ba10c(UnkPool_4cb554* pool, u32 index, u32 flag);
