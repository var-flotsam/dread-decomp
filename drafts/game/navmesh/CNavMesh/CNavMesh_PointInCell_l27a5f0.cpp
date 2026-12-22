// navmesh::CNavMesh: whether a 2D point lies inside the polygon of one of the mesh's cells (even-odd
// crossing test over the cell's sides). Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "game/UnkNavMeshCell.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

using base::math::CVector2D;

namespace {

struct UnkCellSlot_l27a5f0 {
    u8 data[0x70];
};

// The mesh as far as this function reads it.
struct UnkMesh_l27a5f0 {
    u8 pad_0x0[0x290];
    UnkCellSlot_l27a5f0* cells;  // +0x290
    u32 cell_count;              // +0x298
    u8 pad_0x29c[0x2b8 - 0x29c];
    CVector2D* vertices;  // +0x2b8
};

}  // namespace

inline bool UnkCrossesSide_l27a5f0(const CVector2D& point, const CVector2D& a, const CVector2D& b) {
    const f32 y = point.y;
    const f32 from = b.y;
    const f32 to = a.y;
    if ((from <= y && y < to) || (y < from && to <= y))
        return point.x - b.x < (y - from) * (a.x - b.x) / (to - from);
    return false;
}

inline UnkNavMeshSidePair UnkSide_l27a5f0(UnkNavMeshCell* cell, u8 side) {
    return fn_71002afe60(cell, &side);
}

inline bool UnkCellContains_l27a5f0(const UnkMesh_l27a5f0* mesh, UnkNavMeshCell* cell, const CVector2D& point) {
    bool inside = false;
    for (u32 i = 0; i < cell->field_0x10; ++i) {
        UnkNavMeshSidePair ids = UnkSide_l27a5f0(cell, i);
        if (UnkCrossesSide_l27a5f0(point, mesh->vertices[ids.a], mesh->vertices[ids.b]))
            inside = !inside;
    }
    return inside;
}

bool fn_710027a5f0(UnkOwner_710027a41c* self, const CVector2D* point, u16 index) {
    const UnkMesh_l27a5f0* mesh = reinterpret_cast<const UnkMesh_l27a5f0*>(self);
    if (mesh->cell_count <= index)
        return false;
    UnkNavMeshCell* cell = reinterpret_cast<UnkNavMeshCell*>(&mesh->cells[index]);
    if (cell->field_0x10 < 3)
        return false;
    return UnkCellContains_l27a5f0(mesh, cell, *point);
}
