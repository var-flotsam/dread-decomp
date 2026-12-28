// Unit 2567 (the minimap's meshes): the outline of a polygon as a strip of quads `width` wide on the inner
// side of its edges, joined where the offset edges meet.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include <math.h>
#include "base/math/UnkSegment2D.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/UnkContact2D.h"
#include "game/UnkDashMesh.h"
#include "game/UnkPolygonEdges.h"
#include "game/UnkSweep2D.h"
#include "game/UnkTU110.h"
#include "game/UnkTU2563.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;

namespace {

// A 2D vector as the original's: copied component by component.
struct UnkVec2_lebcd70 : CVector2D {
    UnkVec2_lebcd70(f32 x_, f32 y_) {
        x = x_;
        y = y_;
    }
    UnkVec2_lebcd70(const UnkVec2_lebcd70& o) {
        x = o.x;
        y = o.y;
    }
    UnkVec2_lebcd70& operator=(const UnkVec2_lebcd70& o) {
        x = o.x;
        y = o.y;
        return *this;
    }
};

// The vector at length one; a zero vector stays as it is.
inline UnkVec2_lebcd70 UnitVector(f32 x, f32 y) {
    UnkVec2_lebcd70 v(x, y);
    f32 length = sqrtf(v.x * v.x + v.y * v.y);
    if (length != 0.0f) {
        f32 inverse = 1.0f / length;
        v.x *= inverse;
        v.y *= inverse;
    }
    return v;
}

inline UnkVec2_lebcd70 Direction(const UnkSegment2D& s) {
    return UnitVector(s.end.x - s.start.x, s.end.y - s.start.y);
}

// `base` moved by `distance` along `v`.
inline UnkVec2_lebcd70 MoveAlong(const UnkVec2_lebcd70& v, f32 distance, const CVector2D& base) {
    return UnkVec2_lebcd70(v.x * distance + base.x, v.y * distance + base.y);
}

inline f32 Cross(const UnkVec2_lebcd70& a, const UnkVec2_lebcd70& b) {
    return -a.y * b.x + a.x * b.y;
}

inline bool IsNearZero(f32 v, f32 margin) {
    return v - margin <= 0.0f && v + margin >= 0.0f;
}

inline void SetSweep(UnkSweep2D* sweep, const CVector2D& start, const CVector2D& end) {
    sweep->start.x = start.x;
    sweep->start.y = start.y;
    sweep->end.x = end.x;
    sweep->end.y = end.y;
    sweep->delta.x = end.x - start.x;
    sweep->delta.y = end.y - start.y;
}

inline void Push(UnkDashMesh* mesh, const UnkMeshVertex& v) {
    fn_7100149810(&mesh->vertices, &v);
}

}  // namespace

void fn_7100ebcd70(const UnkPolygon2D* polygon, UnkDashMesh* mesh, f32 width, f32 z) {
    UnkSegment2D edge = polygon_edges::EdgeAt(polygon, 0);
    UnkVec2Result normal = fn_7100125e78(&edge);
    UnkVec2_lebcd70 dir = Direction(edge);
    UnkVec2_lebcd70 corner = MoveAlong(UnkVec2_lebcd70(dir.x - normal.x, dir.y - normal.y), width, edge.start);
    Push(mesh, UnkMeshVertex(edge.start.x, edge.start.y, z));
    Push(mesh, UnkMeshVertex(corner.x, corner.y, z));

    u32 count = polygon_edges::EdgeCount(polygon);
    for (u32 i = 1; i < count; ++i) {
        UnkSegment2D next = polygon_edges::EdgeAt(polygon, i);
        UnkVec2Result next_normal = fn_7100125e78(&next);
        UnkVec2_lebcd70 next_dir = Direction(next);

        // The line on which the two offset edges meet.
        UnkVec2_lebcd70 joint(0.0f, 0.0f);
        f32 cross = Cross(dir, next_dir);
        if (IsNearZero(cross, 0.1f)) {
            joint = UnkVec2_lebcd70(-next_normal.x, -next_normal.y);
        } else {
            joint = UnitVector(next_dir.x - dir.x, next_dir.y - dir.y);
            if (cross > 0.0f)
                joint = UnkVec2_lebcd70(-joint.x, -joint.y);
        }

        f32 reach = fn_7100125fbc(&edge) * 2.0f;
        UnkVec2_lebcd70 target = MoveAlong(joint, reach, next.start);
        UnkSweep2D sweep;
        SetSweep(&sweep, next.start, target);
        UnkSegment2D side(corner, MoveAlong(dir, reach, corner));
        UnkContact2D contact = {};
        fn_710012bcd0(&sweep, &side, &contact);
        CVector2D inner;
        fn_710007b430(&inner, &contact.point);
        Push(mesh, UnkMeshVertex(next.start.x, next.start.y, z));
        Push(mesh, UnkMeshVertex(inner.x, inner.y, z));
        // Two triangles over the last four vertices.
        u16 end = (u16)mesh->vertices.count;
        mesh->indices.PushBackCopy(end - 4);
        mesh->indices.PushBackCopy(end - 3);
        mesh->indices.PushBackCopy(end - 1);
        mesh->indices.PushBackCopy(end - 4);
        mesh->indices.PushBackCopy(end - 1);
        mesh->indices.PushBackCopy(end - 2);

        fn_7100125b44(&edge, &next);
        normal.x = next_normal.x;
        normal.y = next_normal.y;
        corner.x = inner.x;
        corner.y = inner.y;
        dir = next_dir;
    }

    Push(mesh, UnkMeshVertex(edge.end.x, edge.end.y, z));
    UnkVec2_lebcd70 last = MoveAlong(UnkVec2_lebcd70(-dir.x - normal.x, -dir.y - normal.y), width, edge.end);
    Push(mesh, UnkMeshVertex(last.x, last.y, z));
    // Two triangles over the last four vertices.
    u16 end = (u16)mesh->vertices.count;
    mesh->indices.PushBackCopy(end - 4);
    mesh->indices.PushBackCopy(end - 3);
    mesh->indices.PushBackCopy(end - 1);
    mesh->indices.PushBackCopy(end - 4);
    mesh->indices.PushBackCopy(end - 1);
    mesh->indices.PushBackCopy(end - 2);
    fn_7100e3e1c0(mesh);
}
