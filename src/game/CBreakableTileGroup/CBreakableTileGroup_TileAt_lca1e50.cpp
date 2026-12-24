// CBreakableTileGroup's unit: the tile at a cell of the group's grid, or null off the grid and for an
// empty cell. Inferred names, layouts and comments are unchecked unless marked.
#include "game/UnkTileCells.h"
#include "types.h"

struct UnkBTObserver_ovb0055;

UnkQueryObj* fn_7100ca1e50(UnkBTObserver_ovb0055* observer, u32 x, u32 y) {
    return TileInCell(reinterpret_cast<UnkTileGroup*>(observer), x, y);
}
