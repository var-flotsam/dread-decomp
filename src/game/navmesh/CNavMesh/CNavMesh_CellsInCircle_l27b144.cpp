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
#include "game/UnkNavVertex_l27b144.h"
#include "game/UnkTU107.h"
#include "game/navmesh/UnkNavCellSlot_l27b144.h"
#include "game/navmesh/UnkNavCircleQuery_l27b144.h"
#include "game/navmesh/UnkNavMesh_l27b144.h"
#include "game/navmesh/UnkNavTreeNode_l27b144.h"
#include "types.h"

struct UnkNavCellList_l27b144;  // The cells found so far, as the leaf test names the array.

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
