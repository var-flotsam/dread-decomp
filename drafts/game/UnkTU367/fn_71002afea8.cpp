// A navigation-mesh cell (include/game/UnkNavMeshCell.h), translation unit 367 of
// data/tu_map.csv: a side's segment (fn_71002afea8), out of src/game/UnkNavMeshCell.cpp since its verdict
// under rules 13 (the R2-21 bound) is no longer `behaves`.
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "game/navmesh/CNavMesh.h"

struct UnkNavMesh;
using Mesh = UnkNavMesh;

// The cell as the side lookup reads it: the vertex ids, their count and the mesh.
struct UnkNavMeshCellSides {
    u8 pad_0x0[0x8];
    u16* vertices;
    u32 count;
    u8 pad_0x14[0x44];
    Mesh* mesh;  // 0x58
};

// NON_MATCHING(functional): Operations differ from the original (the original keeps the result in a register from the start and orders the first point's copies and the -1 store differently); behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
bool fn_71002afea8(const UnkNavMeshCell* cell, const u8* side, UnkNavMeshSideSegment* out) {
    const UnkNavMeshCellSides* c = reinterpret_cast<const UnkNavMeshCellSides*>(cell);
    bool ok = false;
    if (c->mesh) {
        u8 i = *side;
        if (i != 0xff) {
            u32 count = c->count;
            if (i < count) {
                u32 n = i + 1;
                const base::math::CVector2D* a =
                    reinterpret_cast<const base::math::CVector2D*>(CNavMesh_GetVertex(c->mesh, c->vertices[i]));
                out->start.x = a->x;
                out->field_0x10 = -1.0f;
                out->start.y = a->y;
                u64 next = n < count ? (u64)i + 1 : 0;
                const base::math::CVector2D* b =
                    reinterpret_cast<const base::math::CVector2D*>(CNavMesh_GetVertex(c->mesh, c->vertices[next]));
                out->end.x = b->x;
                out->end.y = b->y;
                out->field_0x10 = -1.0f;
                ok = true;
            }
        }
    }
    return ok;
}
