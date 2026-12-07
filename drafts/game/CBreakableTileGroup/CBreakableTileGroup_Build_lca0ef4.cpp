// CBreakableTileGroup's unit: snaps the group's bounds to the 100-unit grid, sets its box and edges, and
// files every tile in the cell table. Names and layouts are placeholders.
#include <string.h>

#include "base/global/CRntVector.h"
#include "game/CBreakableTileGroup.h"
#include "game/UnkQueryObj.h"
#include "types.h"

struct UnkTileGroup;

struct UnkTilePoint {
    f32 x;
    f32 y;
};

// One side of the group's rectangle.
struct UnkTileEdge {
    UnkTilePoint from;
    UnkTilePoint to;
    f32 field_0x10;
};

struct UnkTileBox {
    f32 minX, minY, minZ;
    f32 maxX, maxY, maxZ;

    static f32 Min(f32 a, f32 b) { return a < b ? a : b; }
    static f32 Max(f32 a, f32 b) { return a > b ? a : b; }

    void Reset() {
        minX = minY = minZ = 3.4028235e+38f;
        maxX = maxY = maxZ = -3.4028235e+38f;
    }
    void Add(f32 x, f32 y, f32 z) {
        minX = Min(minX, x);
        minY = Min(minY, y);
        minZ = Min(minZ, z);
        maxX = Max(maxX, x);
        maxY = Max(maxY, y);
        maxZ = Max(maxZ, z);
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
    f32 minX;
    f32 minY;
    f32 maxX;
    f32 maxY;
    u32 tileCount;
    u8 pad_0x44[0x4];
    UnkQueryObj* tiles;
    UnkTilePoint* tilePositions;
    u32* cells;
    UnkTileBox box;
    UnkTileEdge edges[4];
};
static_assert(__builtin_offsetof(UnkTileGroupBounds, box) == 0x60, "box");
static_assert(__builtin_offsetof(UnkTileGroupBounds, edges) == 0x78, "edges");

void fn_7100c9e968(UnkQueryObj* tile);

static inline f32 SnapToCell(f32 v) {
    return (f32)(s32)(v / 100.0f + 0.5f) * 100.0f;
}

void fn_7100ca0ef4(UnkTileGroupBounds* group) {
    const f32 snappedMaxX = SnapToCell(group->maxX);
    const f32 snappedMaxY = SnapToCell(group->maxY);
    const f32 minX = SnapToCell(group->minX);
    const f32 minY = SnapToCell(group->minY);
    const f32 lowZ = group->originZ - 50.0f;
    const f32 highZ = lowZ + 50.0f;

    group->edges[3].field_0x10 = -1.0f;
    group->edges[2].field_0x10 = -1.0f;
    group->edges[1].field_0x10 = -1.0f;
    group->edges[0].field_0x10 = -1.0f;
    group->maxX = snappedMaxX;
    group->maxY = snappedMaxY;

    const u32 cellsX = (u32)((snappedMaxX - minX) / 100.0f) + 1;
    const u32 cellsY = (u32)((snappedMaxY - minY) / 100.0f) + 1;
    const f32 maxX = (f32)cellsX * 100.0f + minX;
    const f32 maxY = (f32)cellsY * 100.0f + minY;

    group->minX = minX;
    group->minY = minY;
    group->originX = minX;
    group->originY = minY;
    group->cellsX = cellsX;
    group->cellsY = cellsY;

    group->box.Reset();
    group->box.Add(minX, minY, lowZ);
    group->box.Add(maxX, maxY, highZ);

    group->edges[0].from = {minX, maxY};
    group->edges[0].to = {maxX, maxY};
    group->edges[1].from = {maxX, maxY};
    group->edges[1].to = {maxX, minY};
    group->edges[2].from = {maxX, minY};
    group->edges[2].to = {minX, minY};
    group->edges[3].from = {minX, minY};
    group->edges[3].to = {minX, maxY};

    const u32 cellCount = cellsX * cellsY;
    if (cellCount != 0) {
        delete[] group->cells;
        group->cells = (u32*)AllocateArray((u64)cellCount * sizeof(u32), 5);
        memset(group->cells, 0xff, (u64)cellCount * sizeof(u32));

        for (u32 i = 0; i < group->tileCount; i++) {
            const UnkTilePoint& pos = group->tilePositions[i];
            UnkQueryObj* tile = &group->tiles[i];
            const u32 cx = (u32)((pos.x - group->originX) / 100.0f + 0.5f);
            const u32 cy = (u32)((pos.y - group->originY) / 100.0f + 0.5f);
            tile->field_0x8 = cx;
            tile->field_0xc = cy;
            tile->field_0x28 = group->originX + (f32)cx * 100.0f;
            tile->field_0x2c = group->originY + (f32)cy * 100.0f;
            fn_7100c9e968(tile);
            group->cells[group->cellsX * cy + cx] = i;
        }

        delete[] group->tilePositions;
        group->tilePositions = nullptr;
    }
    fn_7100ca1180((UnkTileGroup*)group);
}
