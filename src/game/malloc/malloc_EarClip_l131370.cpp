// Unit 110 (2D geometry): triangulates one polygon by cutting ears off it: writes its corners to a vertex
// array and three indices per triangle to an index array, turned the way `flag` asks.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "game/UnkTU83.h"
#include "types.h"

using base::global::CRntVector;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkPolygonShape;

struct UnkPolyline108_b67a1 {
    CVector3D* points;
    u32 count;  // 0x8
    u8 pad_0xc[0x20];
    bool closed;  // 0x2c
};

bool IsPolylineClockwiseXY(const UnkPolyline108_b67a1* self);

// A polygon vertex: a flag word, the angle at the vertex and the position (the shared zero vector
// until set). The angle is copied bitwise.
struct UnkPolygonVertex {
    u16 field_0x0;
    f32 angle;
    const CVector3D* pos;

    UnkPolygonVertex() : field_0x0(0), angle(0.0f) {
        const CVector3D* zero = &g_unk_710164779c;
        pos = zero;
    }
    UnkPolygonVertex(const UnkPolygonVertex& o) : field_0x0(o.field_0x0) {
        angle = o.angle;
        pos = o.pos;
    }
};

struct UnkPolygon {
    base::global::CRntVector<UnkPolygonVertex> vertices;
};

UnkPolygonVertex* fn_7100130ab0(UnkPolygon* self, u32 index);
// The index of the next ear of what is left of the polygon.
u16 fn_7100130c80(UnkPolygon* self);

// How many edges the polyline has: the one back to the first point only when it is closed.
static inline u32 EdgeCount_l131370(const UnkPolyline108_b67a1* line) {
    u32 edges = line->count;
    if (!line->closed && edges != 0)
        --edges;
    return edges;
}

// Appends a corner to the output vertices (flat, z = 0) and to the polygon the ears are cut from.
static inline void AddCorner_l131370(UnkPolygon* polygon, CRntVector<Vector3>* vertices, const CVector3D& point,
                                     s16 index) {
    vertices->PushBackCopy(Vector3(point.x, point.y, 0.0f));
    UnkPolygonVertex corner;
    corner.field_0x0 = index;
    corner.pos = reinterpret_cast<const CVector3D*>(fn_71000cc374(vertices, index));
    polygon->vertices.PushBackCopy(corner);
}

// The corner before `index`, and the one after it, of a polygon of `count` corners.
static inline u16 PrevCorner_l131370(u16 index, u16 count) {
    return index == 0 ? count - 1 : index - 1;
}
static inline u16 NextCorner_l131370(u16 index, u16 count) {
    return index == count - 1 ? 0 : index + 1;
}

void fn_7100131370(const UnkPolygonShape* shape, CRntVector<Vector3>* vertices, CRntVector<u16>* indices,
                   bool flag) {
    const UnkPolyline108_b67a1* line = reinterpret_cast<const UnkPolyline108_b67a1*>(shape);
    if (EdgeCount_l131370(line) < 3)
        return;

    bool clockwise = IsPolylineClockwiseXY(line);
    u32 count = line->count;
    UnkPolygon polygon{CRntVector<UnkPolygonVertex>(0xf)};
    polygon.vertices.Reserve(count);
    u32 triangles = count - 2;
    vertices->Clear();
    vertices->Reserve(count);
    indices->Clear();
    indices->Reserve(triangles * 3);

    if (clockwise) {
        for (s16 i = 0; i < (s16)count; ++i) {
            u32 mirrored = count - 1 - i;
            AddCorner_l131370(&polygon, vertices, line->points[mirrored], i);
        }
    } else {
        for (s16 i = 0; i < (s16)count; ++i)
            AddCorner_l131370(&polygon, vertices, line->points[(u32)i], i);
    }

    for (u32 t = 0; t < triangles; ++t) {
        u32 ear = fn_7100130c80(&polygon);
        u16 prev = PrevCorner_l131370(ear, polygon.vertices.count);
        u16 next = NextCorner_l131370(ear, polygon.vertices.count);
        u16 ear_index = fn_7100130ab0(&polygon, ear)->field_0x0;
        u16 prev_index = fn_7100130ab0(&polygon, prev)->field_0x0;
        u16 next_index = fn_7100130ab0(&polygon, next)->field_0x0;
        polygon.vertices.EraseAt(ear);
        indices->PushBackCopy(next_index);
        if (flag) {
            indices->PushBackCopy(prev_index);
            indices->PushBackCopy(ear_index);
        } else {
            indices->PushBackCopy(ear_index);
            indices->PushBackCopy(prev_index);
        }
    }
    polygon.vertices.Free();
}
