#pragma once

// SFallBackPath, the reflected value type of CAIComponent's tFallbackPaths: a link to the actor that holds a path, and
// the path's type. It has no virtual table; its two members, their names and types are those its reflection registers
// (fn_71010f68bc in src/reflection/registration_02.cpp), its size its descriptor's
// (src/reflection/class_descriptors_00.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cstddef>

#include "base/global/CRntVector.h"
#include "game/CGameLink.h"
#include "reflected/IPath.h"
#include "types.h"

class CActor;

struct SFallBackPath {
    CGameLink<CActor> wpPath;  // 0x0
    IPath::EType ePathType;    // 0x40
};
static_assert(sizeof(SFallBackPath) == 0x48, "SFallBackPath size");
