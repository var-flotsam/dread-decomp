#pragma once

// Unit 368's shared declarations.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "types.h"

struct UnkQueryObj;

// Whether the object's query kind is the first kind selected in `mask`.
bool fn_71002b1270(UnkQueryObj* obj, u32 mask);
