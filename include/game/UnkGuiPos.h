#pragma once

// Names, layouts and comments in this file: (checked #1412)

#include "game/UnkGuiFrames.h"
#include "types.h"

// A point of a display object's anchor state (at +0x78, or derived at +0x38) by the two anchors,
// as fn_71011f6240 and fn_71011f6344 (src/game/UnkGuiAnchor.cpp) return it in memory. It is the 2D
// value of the GUI's frame helpers (game/UnkGuiFrames.h): GUI::CScene3D's fn_7100b73624 hands
// fn_71011f6344's result straight to the frame scaling fn_71011b80b8.
using UnkGuiPos = UnkLabelVec2;
