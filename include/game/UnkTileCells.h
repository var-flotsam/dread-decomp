#pragma once

// The cells of a breakable tile group's grid (CBreakableTileGroup's unit, 2213 of tools/tu_map.py): 100 units
// a side, counted from the group's origin.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "game/UnkQueryObj.h"
#include "game/UnkTileGroup.h"
#include "types.h"

static_assert(sizeof(UnkQueryObj) == 0xa8, "UnkQueryObj placeholder layout");

// The cell a coordinate lies in along one axis; it may be off the grid.
static inline f32 CellAlong(f32 v, f32 origin) {
    return floorf((v - origin + 0.001f) / 100.0f);
}

// A cell along one axis, clamped to the grid.
static inline f32 ClampCell(f32 cell, u32 cells) {
    const f32 last = cells - 1;
    const bool inside = !(cell <= 0.0f);
    const f32 clamped = cell >= last ? last : cell;
    return inside ? clamped : 0.0f;
}

// The tile in a cell, or null off the grid and for an empty cell.
static inline UnkQueryObj* TileInCell(UnkTileGroup* group, s32 x, s32 y) {
    if (x < 0)
        return nullptr;
    const s32 width = group->field_0x24;
    if (y < 0 || x >= width || y >= group->field_0x28)
        return nullptr;
    const u32 index = group->field_0x58[(u32)(width * y + x)];
    if (index >= group->field_0x40)
        return nullptr;
    return &group->field_0x48[index];
}
