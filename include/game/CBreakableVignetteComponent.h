#pragma once

// CBreakableVignetteComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1168,
// 0x7100762388-0x7100763c78). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTUProperty.h"
#include "types.h"

struct UnkBreakableVignette_A5_b66;
void CBreakableVignetteComponent_DisableVignette(void* obj);
void fn_7100762f64(UnkBreakableVignette_A5_b66* self);
void fn_710076371c(void* list, const u64* value);
extern UnkPropertyEx<> g_unk_71727133c0;
char* fn_7100762b74();
