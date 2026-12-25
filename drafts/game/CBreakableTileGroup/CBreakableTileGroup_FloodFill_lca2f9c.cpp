// CBreakableTileGroup's unit: flood-fills the region of cells around (x, y) that are all tiles or
// all empty, marking them in `region` and `visited`; says whether the region gets an outline (a
// tile region always does, an empty one only when it does not touch the grid's border).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTileCells.h"
#include "types.h"

// Whether the cell holds a tile that is not broken.
static inline bool HoldsTile(UnkTileGroup* group, s32 x, s32 y) {
    UnkQueryObj* tile = TileInCell(group, x, y);
    return tile && tile->state != 2;
}

// The same for a cell that may lie past the grid's right or top edge.
static inline bool HoldsTileInside(UnkTileGroup* group, u32 x, u32 y) {
    if (x >= (u32)group->field_0x24 || y >= (u32)group->field_0x28)
        return false;
    return HoldsTile(group, x, y);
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
        solid || (x != 0 && y != 0 && x != (u32)self->field_0x24 - 1 && y != (u32)self->field_0x28 - 1);

    // Spreads to a neighbouring cell not seen yet that is of the same kind.
    auto spread = [&](u32 nx, u32 ny) {
        const u32 i = nx + ny * self->field_0x24;
        if (in_region[i] || seen[i])
            return;
        if (!IsOtherKind(HoldsTileInside(self, nx, ny), !solid, solid))
            outlined &= fn_7100ca2f9c(self, region, visited, nx, ny, solid);
    };
    if (x != 0)
        spread(x - 1, y);
    if (x < (u32)self->field_0x24 - 1)
        spread(x + 1, y);
    if (y != 0)
        spread(x, y - 1);
    if (y < (u32)self->field_0x28 - 1)
        spread(x, y + 1);
    return outlined;
}
