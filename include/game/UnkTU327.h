#pragma once

// UnkTU327: functions and globals of this translation unit that other files use (tools/tu_map.py unit 327,
// 0x7100222970-0x710022323c). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "UnkLeftoverReg.h"
#include "types.h"

// The first parameter of the movie worker's event handlers: an empty object (passed in x0 with nothing set),
// which they do not read.
struct UnkMovieEmpty_b50 : UnkLeftoverReg {};
struct UnkMovieEventOwner_b50;
s32 fn_7100222f14(UnkMovieEmpty_b50 tag, UnkMovieEventOwner_b50* owner);
extern void* g_unk_7101a20570[];  // The ring's vtable.
