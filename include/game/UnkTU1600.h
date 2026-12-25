#pragma once

// UnkTU1600: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1600,
// 0x7100a8d6d0-0x7100a8fbd8). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTeleporterFxEntry_b0233.h"
#include "types.h"

struct UnkIdPair_7100a8e07c;
struct UnkIdPair_b49;
void fn_7100a8e07c(UnkIdPair_7100a8e07c* self);
void fn_7100a8f34c(void* object, bool, UnkIdPair_b49* out);
extern void* g_unk_7101a92b00[];
extern UnkTeleporterFxEntry_b0233 g_unk_7172751a60[8] __attribute__((visibility("hidden")));
