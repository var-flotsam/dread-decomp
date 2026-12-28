#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkCircle2D.h"
#include "types.h"

struct UnkNavCellList_l27b144;
struct UnkNavMesh_l27b144;

struct UnkNavCircleQuery_l27b144 {
    UnkCircle2D circle;
    bool flag;
    u32 flags;
    UnkNavMesh_l27b144* mesh;
    UnkNavCellList_l27b144* found;
};
