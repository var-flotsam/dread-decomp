// navmesh::CNavMesh: whether a 2D point lies inside the polygon of one of the mesh's cells (even-odd
// crossing test over the cell's sides).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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

// The number of sides of a cell: the header's byte is the low byte of a word.
inline u8 SideCount(const UnkNavMeshCell* cell) {
    return (u8)*reinterpret_cast<const u32*>(&cell->field_0x10);
}

// The side index the lookup reads.
inline u8* SideKey(u8&& side) {
    return &side;
}

inline const CVector2D& VertexAt(const UnkMesh_l27a5f0* mesh, u16 index) {
    return mesh->vertices[index];
}

}  // namespace

bool fn_710027a5f0(UnkOwner_710027a41c* self, const CVector2D* point, u16 index) {
    const UnkMesh_l27a5f0* mesh = reinterpret_cast<const UnkMesh_l27a5f0*>(self);
    if (mesh->cell_count <= index)
        return false;
    UnkNavMeshCell* cell = reinterpret_cast<UnkNavMeshCell*>(&mesh->cells[index]);
    if (SideCount(cell) < 3)
        return false;
    // The low bit is set after an odd number of crossings: the point is inside.
    u32 inside = 0;
    for (u32 i = 0; i < SideCount(cell); ++i) {
        UnkNavMeshSidePair ids = fn_71002afe60(cell, SideKey(u8(i)));
        const CVector2D& a = VertexAt(mesh, ids.a);
        const CVector2D& b = VertexAt(mesh, ids.b);
        const f32 from = b.y;
        const f32 y = point->y;
        const f32 to = a.y;
        if ((from <= y && y < to) || (y < from && to <= y)) {
            if (point->x - b.x < (a.x - b.x) * (y - from) / (to - from))
                inside = ~inside & 1;
        }
    }
    return inside & 1;
}
