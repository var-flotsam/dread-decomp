#pragma once

// CMediaStream: functions and globals of this translation unit that other files use (tools/tu_map.py unit 319,
// 0x710021b500-0x710021bcd0). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkMovieStreamNx_ovb0003;
struct UnkMediaTrack330;
void CMediaStream_SetFlagBitNotifyOnChange(UnkMediaTrack330* track, u32, bool b);
void fn_710021b8a4(void* entry);
extern char g_unk_7101a20380[];
extern char g_unk_7101a203f8[];
void fn_710021b7c4(UnkMovieStreamNx_ovb0003* self);
