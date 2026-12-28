// navmesh::CNavMesh's unit: gathers the cells a circle touches (through the mesh's box tree when it has one,
// else every cell with all its corners inside), then hands them to fn_710027afe0, which keeps those reachable
// from the cell under the circle's centre.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkCountedArray.h"
#include "base/math/CVector.h"
#include "game/UnkCircle2D.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU107.h"
#include "types.h"

// A copy of a vertex (the mesh's vertices are copied field by field).
struct UnkNavVertex_l27b144 {
    f32 x;
    f32 y;

    UnkNavVertex_l27b144(const UnkNavVertex_l27b144& other) : x(other.x), y(other.y) {}
};

// A cell record of the mesh's array at +0x290 (0x70 bytes).
struct UnkNavCellSlot_l27b144 {
    UnkNavMeshCell cell;
    u8 pad_0x68[0x8];
};
static_assert(sizeof(UnkNavCellSlot_l27b144) == 0x70, "UnkNavCellSlot_l27b144 size");

// A node of the mesh's flattened box tree: a leaf (index < 0) or the index to skip to when the box misses.
struct UnkNavTreeNode_l27b144 {
    f32 min_x;
    f32 min_y;
    f32 max_x;
    f32 max_y;
    s32 index;
};

struct UnkNavMesh_l27b144 {
    u8 pad_0x0[0x290];
    UnkNavCellSlot_l27b144* cells;  // +0x290
    u32 cell_count;                 // +0x298
    u8 pad_0x29c[0x1c];
    UnkNavVertex_l27b144* vertices;  // +0x2b8
    u8 pad_0x2c0[0x140];
    UnkNavTreeNode_l27b144* nodes;  // +0x400
    u32 node_count;                 // +0x408
};
static_assert(__builtin_offsetof(UnkNavMesh_l27b144, node_count) == 0x408, "UnkNavMesh_l27b144 layout");

struct UnkNavCellList_l27b144;  // The cells found so far, as the leaf test names the array.

// What the tree walk hands each leaf it reaches.
struct UnkNavCircleQuery_l27b144 {
    UnkCircle2D circle;
    bool flag;  // every corner must be inside (else one is enough)
    u32 flags;
    UnkNavMesh_l27b144* mesh;
    UnkNavCellList_l27b144* found;
};

struct UnkNavBox_l27b144 {
    f32 min_x;
    f32 min_y;
    f32 max_x;
    f32 max_y;
};

bool fn_71002803a4(UnkNavCircleQuery_l27b144* query, const UnkNavTreeNode_l27b144* node);
using UnkCellIds_l27afe0 = base::UnkCountedArray<u16, 1>;
void fn_710027afe0(UnkNavMesh* navmesh, u16 cell_id, u32 flags, UnkCellIds_l27afe0* allowed,
                   UnkCellIds_l27afe0* visited);

static inline const UnkNavVertex_l27b144& VertexAt(const UnkNavMesh_l27b144* mesh, u16 id) {
    return mesh->vertices[id];
}

bool fn_710027b144(UnkNavMesh_l27b144* self, const UnkCircle2D* circle, u32 flags, bool flag, u32* out) {
    *out = 0;
    base::UnkCountedArray<u16, 1024> found;
    found.count = 0;
    u32 node_count = self->node_count;
    if (node_count == 0) {
        for (u16 index = 0; index < self->cell_count; ++index) {
            UnkNavMeshCell* cell = &self->cells[index].cell;
            bool inside = true;
            for (u8 side = 0; side < cell->field_0x10; ++side) {
                UnkNavMeshSidePair pair = fn_71002afe60(cell, &side);
                UnkNavVertex_l27b144 point = VertexAt(self, pair.a);
                bool corner_inside =
                    fn_710010f838(circle, reinterpret_cast<const UnkCapsule2D*>(&point), 0.001f);
                inside &= corner_inside;
                if (!corner_inside)
                    break;
            }
            if (inside) {
                new (found.end()) u16(index);
                ++found.count;
            }
        }
    } else {
        f32 r = circle->radius;
        f32 x = circle->x;
        f32 y = circle->y;
        UnkNavBox_l27b144 box = {x - r, y - r, x + r, y + r};
        UnkNavCircleQuery_l27b144 query = {
            {x, y, r}, flag, flags, self, reinterpret_cast<UnkNavCellList_l27b144*>(&found)};
        u32 i = 0;
        while (i < node_count) {
            const UnkNavTreeNode_l27b144& node = self->nodes[i];
            if (box.max_x >= node.min_x && box.min_x <= node.max_x && box.max_y >= node.min_y &&
                box.min_y <= node.max_y) {
                if (node.index < 0 && !fn_71002803a4(&query, &node))
                    break;
                ++i;
            } else {
                i = node.index >= 0 ? (u32)node.index : i + 1;
            }
        }
    }
    if (found.count != 0) {
        UnkNavMesh* navmesh = reinterpret_cast<UnkNavMesh*>(self);
        u16 cell = CNavMesh_FindCellIndexAtPoint(
            navmesh, reinterpret_cast<const base::math::CVector2D*>(circle), flags);
        fn_710027afe0(navmesh, cell, flags, reinterpret_cast<UnkCellIds_l27afe0*>(&found),
                      reinterpret_cast<UnkCellIds_l27afe0*>(out));
    }
    return *out != 0;
}
