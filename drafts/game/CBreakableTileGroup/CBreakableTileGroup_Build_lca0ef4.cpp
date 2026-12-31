// CBreakableTileGroup's unit: snaps the group's bounds to the 100-unit grid, sets its box and edges, and
// files every tile in the cell table.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/global/CRntVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/CBreakableTileGroup.h"
#include "game/UnkPathBox.h"
#include "game/UnkQueryObj.h"
#include "types.h"

struct UnkTileGroup;

struct UnkTilePoint {
    f32 x;
    f32 y;
};

using base::math::CVector3D;

// One side of the group's rectangle, with its length cached on first use (-1 until then).
struct UnkTileEdge {
    UnkTilePoint from;
    UnkTilePoint to;
    f32 length;

    void Set(const UnkTilePoint& a, const UnkTilePoint& b) {
        to.x = b.x;
        to.y = b.y;
        from.x = a.x;
        from.y = a.y;
    }
};

// The group as this function sees it (UnkTileGroup with the bounds filled in).
struct UnkTileGroupBounds {
    u8 pad_0x0[0x18];
    f32 originX;
    f32 originY;
    f32 originZ;
    u32 cellsX;
    u32 cellsY;
    UnkVec2Result min;  // 0x2c
    UnkVec2Result max;  // 0x34
    u8 pad_0x3c[0x4];
    u32 tileCount;  // 0x40
    u8 pad_0x44[0x4];
    UnkQueryObj* tiles;
    UnkTilePoint* tilePositions;
    u32* cells;
    UnkPathBox box;
    UnkTileEdge edges[4];
};
static_assert(__builtin_offsetof(UnkTileGroupBounds, box) == 0x60, "box");
static_assert(__builtin_offsetof(UnkTileGroupBounds, edges) == 0x78, "edges");

void fn_7100c9e968(UnkQueryObj* tile);

static inline f32 SnapToCell(f32 v) {
    return (f32)(s32)(v / 100.0f + 0.5f) * 100.0f;
}

void fn_7100ca0ef4(UnkTileGroupBounds* group) {
    const f32 maxX = SnapToCell(group->max.x);
    const f32 maxY = SnapToCell(group->max.y);
    group->max.x = maxX;
    group->max.y = maxY;
    const f32 minX = SnapToCell(group->min.x);
    const f32 minY = SnapToCell(group->min.y);
    group->min.x = minX;
    group->min.y = minY;
    group->originX = minX;
    group->originY = minY;
    const UnkVec2Result lower = group->min;
    const u32 cellsX = (u32)((maxX - minX) / 100.0f) + 1;
    const u32 cellsY = (u32)((maxY - minY) / 100.0f) + 1;
    const UnkVec2Result upper(lower.x + (f32)cellsX * 100.0f, lower.y + (f32)cellsY * 100.0f);
    const CVector3D low = {lower.x, lower.y, group->originZ - 50.0f};
    UnkPathBox box;
    box.Reset();
    const CVector3D high = {upper.x, upper.y, group->originZ - 50.0f + 50.0f};
    box.Add(low, low);
    box.Add(high, high);
    group->box = box;
    group->cellsX = cellsX;
    group->cellsY = cellsY;
    const UnkTilePoint ll = {lower.x, lower.y};
    const UnkTilePoint uu = {upper.x, upper.y};
    const UnkTilePoint ul = {upper.x, lower.y};
    const UnkTilePoint lu = {lower.x, upper.y};
    group->edges[2].Set(ul, ll);
    group->edges[1].Set(uu, ul);
    group->edges[3].Set(ll, lu);
    group->edges[0].Set(lu, uu);
    group->edges[2].length = -1.0f;
    group->edges[1].length = -1.0f;
    group->edges[0].length = -1.0f;
    group->edges[3].length = -1.0f;

    const u32 cellCount = cellsX * cellsY;
    if (cellCount != 0) {
        delete[] group->cells;
        group->cells = (u32*)AllocateArray((u64)cellCount * sizeof(u32), 5);
        memset(group->cells, 0xff, (u64)cellCount * sizeof(u32));

        for (u32 i = 0; i < group->tileCount; i++) {
            UnkQueryObj* tile = &group->tiles[i];
            const UnkTilePoint& pos = group->tilePositions[i];
            const u32 cx = (u32)((pos.x - group->originX) / 100.0f + 0.5f);
            const u32 cy = (u32)((pos.y - group->originY) / 100.0f + 0.5f);
            tile->field_0x8 = cx;
            tile->field_0xc = cy;
            const f32 x = group->originX + (f32)cx * 100.0f;
            const f32 y = group->originY + (f32)cy * 100.0f;
            tile->field_0x28 = x;
            tile->field_0x2c = y;
            fn_7100c9e968(tile);
            group->cells[group->cellsX * cy + cx] = i;
        }

        delete[] group->tilePositions;
        group->tilePositions = nullptr;
    }
    fn_7100ca1180((UnkTileGroup*)group);
}
