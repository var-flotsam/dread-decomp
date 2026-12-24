#pragma once

// UnkTU330: functions of this translation unit that other files use (tools/tu_map.py unit 330). One declaration per
// function: include this instead of declaring one. Inferred names, layouts and comments are unchecked unless marked.
#include "types.h"

struct UnkMoviePlayer_l2250ac;
// Appends the movie's tracks to the player's track list. The caller passes the list too; it is not read.
void fn_71002250ac(UnkMoviePlayer_l2250ac* self, void* tracks);
