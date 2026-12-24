// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

// What spells CLineBombMovement's arm_radii and arm_hit: a line bomb's explosion runs to twelve points around it
// (their offsets from the bomb are the table at 0x710164b6f8), four to a step, and the movement keeps a radius and
// a flag for each.
#include <array>

#include "types.h"
