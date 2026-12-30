#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// Another view of SLogicPathNode (reflected/SLogicPathNode.h): what fn_7101059318 and fn_710106146c are given.
// UnkPathPointEntry (game/UnkPathPointEntry.h), UnkPathPointE (game/UnkPathPointVec.h), UnkLogicPathNode_7101059344
// (game/UnkPathPoints.h) and UnkPathPoint_7100658310 (game/UnkRedenkiPath_ovb0084.h) are other views.
struct UnkPathPointInit {
    void** vtable;
    u32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;
    u32 field_0x14;
    f32 field_0x18;
};
static_assert(sizeof(UnkPathPointInit) == 0x20, "UnkPathPointInit layout");
