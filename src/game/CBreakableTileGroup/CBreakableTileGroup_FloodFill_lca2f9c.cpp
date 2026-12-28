// CBreakableTileGroup's unit: flood-fills the region of cells around (x, y) that are all tiles or
// all empty, marking them in `region` and `visited`; says whether the region gets an outline (a
// tile region always does, an empty one only when it does not touch the grid's border).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTileCells.h"
#include "types.h"

// Whether the cell holds a tile that is not in state 2.
static inline bool HoldsTile(UnkTileGroup* group, s32 x, s32 y) {
    UnkQueryObj* tile = TileInCell(group, x, y);
    return tile && tile->state != 2;
}

// Whether a cell is not of the region's kind: a region is either solid or empty.
static inline bool IsOtherKind(bool tile, bool empty, bool solid) {
    return (empty | !tile) & (solid | tile);
}

bool fn_7100ca2f9c(UnkTileGroup* self, bool* region, bool* visited, u32 x, u32 y, bool solid) {
    // The marks are written as bytes (the grid's size is read again after each one).
    u8* in_region = reinterpret_cast<u8*>(region);
    u8* seen = reinterpret_cast<u8*>(visited);
    in_region[x + y * self->field_0x24] = true;
    if (!IsOtherKind(HoldsTile(self, x, y), !solid, solid))
        seen[x + y * self->field_0x24] = true;

    bool outlined =
        solid || (x != 0 && x != (u32)self->field_0x24 - 1 && y != 0 && y != (u32)self->field_0x28 - 1);

    // Goes on to a neighbouring cell when it is unmarked and of the same kind; returns `so_far` and its answer.
    auto spread = [&](s32 dx, s32 dy, bool so_far) -> bool {
        const u32 nx = x + dx;
        const u32 ny = y + dy;
        const u32 i = nx + ny * self->field_0x24;
        if (in_region[i] || seen[i])
            return so_far;
        const bool tile =
            nx < (u32)self->field_0x24 && ny < (u32)self->field_0x28 && HoldsTile(self, nx, ny);
        if (IsOtherKind(tile, !solid, solid))
            return so_far;
        return so_far & fn_7100ca2f9c(self, region, visited, nx, ny, solid);
    };
    if (x != 0)
        outlined = spread(-1, 0, outlined);
    if (x < (u32)self->field_0x24 - 1)
        outlined = spread(1, 0, outlined);
    if (y != 0)
        outlined = spread(0, -1, outlined);
    if (y < (u32)self->field_0x28 - 1)
        outlined = spread(0, 1, outlined);
    return outlined;
}
