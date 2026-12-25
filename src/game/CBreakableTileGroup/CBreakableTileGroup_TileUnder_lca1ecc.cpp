// CBreakableTileGroup's unit: the tile under a point. Moving in a negative direction, a point on a whole
// coordinate counts as in the cell before; the cell may be clamped to the grid.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/CBreakableTileGroup.h"
#include "game/UnkTileCells.h"
#include "types.h"

using base::math::CVector2D;

// Whether a coordinate is a whole number, to within a thousandth.
static inline bool IsWhole(f32 v) {
    const f32 offset = v - floorf(v + 0.5f);
    return offset - 0.001f <= 0.0f && offset + 0.001f >= 0.0f;
}

UnkTileQuery_A3_b64* fn_7100ca1ecc(base::reflection::ReflectedObject* object, const void* at, void* arg, bool clamp) {
    UnkTileGroup* group = reinterpret_cast<UnkTileGroup*>(object);
    const CVector2D* point = static_cast<const CVector2D*>(at);
    const CVector2D* direction = static_cast<const CVector2D*>(arg);

    CVector2D cell{CellAlong(point->x, group->field_0x18), CellAlong(point->y, group->field_0x1c)};
    if (direction) {
        if (direction->x < 0.0f && IsWhole(point->x))
            cell.x -= 1.0f;
        if (direction->y < 0.0f && IsWhole(point->y))
            cell.y -= 1.0f;
    }
    if (clamp) {
        cell.x = ClampCell(cell.x, group->field_0x24);
        cell.y = ClampCell(cell.y, group->field_0x28);
    }
    return reinterpret_cast<UnkTileQuery_A3_b64*>(TileInCell(group, (s32)cell.x, (s32)cell.y));
}
