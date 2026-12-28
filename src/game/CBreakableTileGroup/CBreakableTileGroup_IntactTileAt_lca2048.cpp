// CBreakableTileGroup's unit: the tile at a point, unless it is in state 2. A point on a cell boundary also looks in the cell
// before it along that axis, then in the cell before it along both.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/CBreakableTileGroup.h"
#include "game/UnkTileCells.h"
#include "types.h"

using base::math::CVector2D;

extern "C" f32 fmodf(f32, f32);

// Whether a value is zero, to within a thousandth.
static inline bool IsNearZero(f32 v) {
    return v - 0.001f <= 0.0f && v + 0.001f >= 0.0f;
}

static inline bool IsWhole(f32 v) {
    return IsNearZero(v - floorf(v + 0.5f));
}

// The tile in the cell before a point, along the axes asked for; the cell is clamped to the grid.
static inline UnkQueryObj* TileBefore(UnkTileGroup* group, const CVector2D* point, bool along_x, bool along_y) {
    CVector2D cell{CellAlong(point->x, group->field_0x18), CellAlong(point->y, group->field_0x1c)};
    if (along_x && IsWhole(point->x))
        cell.x -= 1.0f;
    if (along_y && IsWhole(point->y))
        cell.y -= 1.0f;
    cell.x = ClampCell(cell.x, group->field_0x24);
    cell.y = ClampCell(cell.y, group->field_0x28);
    return TileInCell(group, (s32)cell.x, (s32)cell.y);
}

UnkQueryObj* fn_7100ca2048(void* observer, void* query, u32 flags) {
    UnkTileGroup* group = static_cast<UnkTileGroup*>(observer);
    const CVector2D* point = static_cast<const CVector2D*>(query);

    CVector2D cell{CellAlong(point->x, group->field_0x18), CellAlong(point->y, group->field_0x1c)};
    if (flags & 1) {
        cell.x = ClampCell(cell.x, group->field_0x24);
        cell.y = ClampCell(cell.y, group->field_0x28);
    }
    UnkQueryObj* tile = TileInCell(group, (s32)cell.x, (s32)cell.y);
    if (!tile || tile->state == 2) {
        const bool on_x = IsNearZero(fmodf(point->x, 100.0f));
        if (on_x)
            tile = TileBefore(group, point, true, false);
        if (!tile || tile->state == 2) {
            const bool on_y = IsNearZero(fmodf(point->y, 100.0f));
            if (on_y)
                tile = TileBefore(group, point, false, true);
            if ((!tile || tile->state == 2) && on_x && on_y)
                tile = TileBefore(group, point, true, true);
        }
    }
    return tile && tile->state != 2 ? tile : nullptr;
}
