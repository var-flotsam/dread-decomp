// A navigation-mesh cell (include/game/UnkNavMeshCell.h), unit 367 of tools/tu_map.py: a side's segment, from its
// vertex to the next one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

using base::math::CVector2D;

// The cell as the side lookup reads it: the vertex ids, their count and the mesh.
struct UnkNavMeshCellSides {
    u8 pad_0x0[0x8];
    u16* vertices;
    u32 count;
    u8 pad_0x14[0x44];
    UnkNavMesh* mesh;  // 0x58

    bool HasSide(const u8& side) const { return mesh && side != 0xff; }
    const CVector2D& Vertex(u64 i) const {
        return *reinterpret_cast<const CVector2D*>(CNavMesh_GetVertex(mesh, vertices[i]));
    }
};

// Moving an end of the segment forgets its cached length (+0x10).
inline void SetStart(UnkNavMeshSideSegment* segment, const CVector2D& point) {
    segment->start.x = point.x;
    segment->start.y = point.y;
    segment->field_0x10 = -1.0f;
}

inline void SetEnd(UnkNavMeshSideSegment* segment, const CVector2D& point) {
    segment->end.x = point.x;
    segment->end.y = point.y;
    segment->field_0x10 = -1.0f;
}

bool fn_71002afea8(const UnkNavMeshCell* cell, const u8* side, UnkNavMeshSideSegment* out) {
    const UnkNavMeshCellSides* self = reinterpret_cast<const UnkNavMeshCellSides*>(cell);
    bool valid = false;
    if (self->HasSide(*side)) {
        u32 count = self->count;
        u8 i = *side;
        if (count > i) {
            u64 n = (u64)i + 1;
            SetStart(out, self->Vertex(i));
            SetEnd(out, self->Vertex((u32)n < count ? n : 0));
            valid = true;
        } else {
            valid = false;
        }
    }
    return valid;
}
