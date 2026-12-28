#pragma once

// UnkTU2737: functions of this translation unit that other files call (tools/tu_map.py unit 2737,
// 0x71011a50cc-0x71011a5efc). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkScheduler_b0253;
struct UnkTimed_b0253;
struct UnkObj_71011a50cc;
// Ticks the scheduler's objects by `dt` (only the flagged ones, when `only_flagged`).
void fn_71011a5798(UnkObj_71011a50cc* self, bool only_flagged, f32 dt);
void fn_71011a50cc(UnkObj_71011a50cc* self);
void fn_71011a5958(UnkScheduler_b0253* self, UnkTimed_b0253* object);
