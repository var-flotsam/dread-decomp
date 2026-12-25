#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGuiFrames.h"
#include "types.h"

// A point of a display object's anchor state (the block at +0x78) by horizontal and vertical anchor,
// as fn_71011f6240 and fn_71011f6344 (src/game/UnkGuiAnchor.cpp) return it in memory. It is the 2D
// value of the GUI's frame helpers (game/UnkGuiFrames.h): GUI::CScene3D's fn_7100b73624 hands
// fn_71011f6344's result straight to the frame scaling fn_71011b80b8.
using UnkGuiPos = UnkLabelVec2;
