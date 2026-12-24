#pragma once

// Unit 368's shared declarations. Inferred names, layouts and comments are unchecked unless marked.

#include "types.h"

struct UnkQueryObj;

// Whether the object's query kind is the first kind selected in `mask`.
bool fn_71002b1270(UnkQueryObj* obj, u32 mask);
