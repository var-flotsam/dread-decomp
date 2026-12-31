// Unit 372 (no reliable name): turns a set of navmesh cells into a triangle list (each cell a fan
// from its first vertex) and its 2D bounds; false when the vertex limit is reached.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::CRntVector;
using base::math::CVector2D;
using base::math::Vector3;

struct UnkNavCellSet_l2b3ccc {
    u8 pad_0x0[0xc8];
    u16* cells;      // 0xc8
    u32 cell_count;  // 0xd0
};

// A 2D point with a copy constructor of its own, so it is returned in memory.
struct UnkNavPoint_l2b3ccc {
    f32 x;
    f32 y;

    explicit UnkNavPoint_l2b3ccc(const CVector2D& v) : x(v.x), y(v.y) {}
    UnkNavPoint_l2b3ccc(const UnkNavPoint_l2b3ccc& other) : x(other.x), y(other.y) {}
};

// The segment before a side is read into it: zero, with -1 in its last word.
inline UnkNavMeshSideSegment NoSide_l2b3ccc() {
    UnkNavMeshSideSegment segment;
    segment.start = {0.0f, 0.0f};
    segment.end = {0.0f, 0.0f};
    segment.field_0x10 = -1.0f;
    return segment;
}

// Reads side `side` of the cell (`segment` keeps what it holds when there is none).
inline void ReadSide_l2b3ccc(const UnkNavMeshCell* cell, const u8& side, UnkNavMeshSideSegment& segment) {
    fn_71002afea8(cell, &side, &segment);
}

// The corner a side starts at.
inline UnkNavPoint_l2b3ccc StartOf_l2b3ccc(const UnkNavMeshSideSegment& side) {
    return UnkNavPoint_l2b3ccc(side.start);
}

// Grows the bounds to take in `p` (either 2D point type).
template <class Point>
inline void Expand_l2b3ccc(CVector2D* min, CVector2D* max, const Point& p) {
    if (p.x < min->x)
        min->x = p.x;
    if (p.y < min->y)
        min->y = p.y;
    if (p.x > max->x)
        max->x = p.x;
    if (p.y > max->y)
        max->y = p.y;
}

// Appends a vertex: CRntVector::PushBackCopy, as a helper of the unit's own.
inline void AddVertex_l2b3ccc(CRntVector<Vector3>* vertices, const Vector3& vertex) {
    u32 n = vertices->count;
    u32 capacity = vertices->capacity;
    if (capacity <= n && vertices->step != 0)
        capacity = vertices->GrownCapacity(n);
    if ((s32)n >= (s32)capacity)
        for (;;) {
        }
    vertices->Reserve(capacity);
    new (&vertices->data[vertices->count]) Vector3(vertex);
    ++vertices->count;
}

bool fn_71002b3ccc(UnkNavCellSet_l2b3ccc* self, UnkNavMesh* mesh, u32 max_vertices, CVector2D* min,
                   CVector2D* max, CRntVector<Vector3>* vertices, CRntVector<u16>* indices) {
    *min = CVector2D{3.4028235e38f, 3.4028235e38f};
    *max = CVector2D{-3.4028235e38f, -3.4028235e38f};
    for (u16 c = 0; c < self->cell_count; ++c) {
        UnkNavMeshCell* cell = &fn_710027a328(mesh, self->cells[c]);
        if (cell->field_0x10 < 3)
            continue;

        UnkNavMeshSideSegment first_side = NoSide_l2b3ccc();
        ReadSide_l2b3ccc(cell, 0, first_side);
        UnkNavPoint_l2b3ccc corner = StartOf_l2b3ccc(first_side);
        Expand_l2b3ccc(min, max, corner);
        AddVertex_l2b3ccc(vertices, Vector3(corner.x, corner.y, 0.0f));
        if (vertices->count >= max_vertices)
            return false;
        u16 first = vertices->count - 1;

        for (u8 i = 1; i < cell->field_0x10 - 1; ++i) {
            // Read and not used in the original.
            UnkNavMeshSideSegment prev = NoSide_l2b3ccc();
            ReadSide_l2b3ccc(cell, i - 1, prev);
            UnkNavMeshSideSegment side = NoSide_l2b3ccc();
            ReadSide_l2b3ccc(cell, i, side);
            Expand_l2b3ccc(min, max, side.start);
            AddVertex_l2b3ccc(vertices, Vector3(side.start.x, side.start.y, 0.0f));
            if (vertices->count >= max_vertices)
                return false;
            Expand_l2b3ccc(min, max, side.end);
            AddVertex_l2b3ccc(vertices, Vector3(side.end.x, side.end.y, 0.0f));
            if (vertices->count >= max_vertices)
                return false;
            indices->PushBackCopy(first);
            indices->PushBackCopy(vertices->count - 2);
            indices->PushBackCopy(vertices->count - 1);
        }
    }
    return true;
}
