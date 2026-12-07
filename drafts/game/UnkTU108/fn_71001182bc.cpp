// Unit 108: takes a point and a direction in a matrix's space, finds the nearest edge of a 2D polygon, then
// walks the edges while they turn less than a threshold and returns one end of the edge it stops on, mapped
// back through the matrix. Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkMat4f.h"
#include "game/UnkPolygonEdgeQuery.h"
#include "game/UnkTU54.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkPolygonVertex_l1182bc {
    CVector2D pos;
    f32 field_0x8;
};

struct UnkPolygon2D_l1182bc {
    UnkPolygonVertex_l1182bc* vertices;
    u32 count;
    u8 unk_0xc[0x20];
    u8 closed;
};

// The result is returned through x8: its copy constructor is not trivial.
struct UnkPoint2D_l1182bc {
    f32 x;
    f32 y;
    UnkPoint2D_l1182bc() {}
    UnkPoint2D_l1182bc(const UnkPoint2D_l1182bc& o) : x(o.x), y(o.y) {}
};

// An empty std::function's layout, passed in memory.
struct alignas(16) UnkEmptyCallback {
    u8 storage[0x20];
    void* callable;
    u8 pad_0x28[8];
    UnkEmptyCallback() : callable(nullptr) {}
    UnkEmptyCallback(const UnkEmptyCallback&) {}
};

using UnkEmptyEdgeQuery = void (*)(const UnkPolygon2D* polygon, const CVector2D* point, s32* edge, f32* t,
                                   CVector2D* closest, f32* distance, bool flag, UnkEmptyCallback filter,
                                   UnkEmptyCallback visit);

static inline u32 EdgeCount(const UnkPolygon2D_l1182bc* p) {
    return p->count - (!p->closed & (p->count != 0));
}

static inline UnkSegment2D Edge(const UnkPolygon2D_l1182bc* p, u32 i) {
    const UnkPolygonVertex_l1182bc* v = p->vertices;
    return UnkSegment2D(v[i].pos, (p->count - 1 == i) ? v[0].pos : v[i + 1].pos);
}

static inline f32 AlongDir(const UnkSegment2D& s, const CVector2D* dir) {
    return (s.end.x - s.start.x) * dir->x + (s.end.y - s.start.y) * dir->y;
}

UnkPoint2D_l1182bc fn_71001182bc(const UnkPolygon2D_l1182bc* polygon, f32 threshold, const CVector2D* point,
                                 const CVector2D* dir, const UnkMat4f* matrix) {
    s32 edge = -1;
    f32 t = -1.0f;
    CVector2D closest = {};
    {
        base::math::Matrix44 inverse = fn_7100078314(reinterpret_cast<const base::math::Matrix44*>(matrix));
        base::math::CVector3D local(point->x, point->y, 0.0f);
        base::math::CVector3D mapped =
            TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&inverse), &local);
        CVector2D query;
        fn_710007b430(&query, reinterpret_cast<const CVector3D*>(&mapped));
        reinterpret_cast<UnkEmptyEdgeQuery>(&fn_7100117ba0)(reinterpret_cast<const UnkPolygon2D*>(polygon), &query,
                                                            &edge, &t, &closest, nullptr, false,
                                                            UnkEmptyCallback(), UnkEmptyCallback());
    }
    u32 cur = edge;

    f32 side;
    {
        UnkSegment2D first = Edge(polygon, cur);
        side = AlongDir(first, dir);
    }
    f32 lo = side - 1e-5f;
    f32 hi = side + 1e-5f;
    bool flipped = (side <= 0.0f) & (!(lo <= 0.0f) | (hi < 0.0f));
    UnkSegment2D startEdge = Edge(polygon, cur);
    UnkVec2Result startNormal = fn_7100125e78(&startEdge);

    UnkSegment2D best;
    best.start = {0.0f, 0.0f};
    best.end = {0.0f, 0.0f};
    best.field_0x10 = -1.0f;

    if (EdgeCount(polygon) != 0) {
        f32 limit = 1.0f - threshold;
        u32 steps = 0;
        UnkSegment2D seg;
        do {
            seg = Edge(polygon, cur);
            bool atEnd;
            if (AlongDir(seg, dir) > 0.0f)
                atEnd = !polygon->closed && cur >= EdgeCount(polygon) - 1;
            else
                atEnd = cur == 0 && !polygon->closed;
            if (atEnd) {
                seg = Edge(polygon, cur);
                CVector2D pick = flipped ? seg.start : seg.end;
                UnkSegment2D endPoint(pick, pick);
                fn_7100125b44(&best, &endPoint);
                break;
            }

            seg = Edge(polygon, cur);
            if (AlongDir(seg, dir) > 0.0f) {
                cur = (EdgeCount(polygon) - 1 == cur) ? 0 : cur + 1;
            } else {
                if (cur == 0)
                    cur = EdgeCount(polygon);
                cur = cur - 1;
            }
            seg = Edge(polygon, cur);
            UnkVec2Result nextNormal = fn_7100125e78(&seg);
            if (nextNormal.x * startNormal.x + nextNormal.y * startNormal.y < limit) {
                fn_7100125b44(&best, &seg);
                break;
            }
            steps++;
        } while (steps < EdgeCount(polygon));
    }

    CVector2D chosen = flipped ? best.end : best.start;
    base::math::CVector3D out3(chosen.x, chosen.y, 0.0f);
    base::math::CVector3D world = TransformPointByMatrixWithPerspectiveDivide(matrix, &out3);
    UnkPoint2D_l1182bc result;
    fn_710007b430(reinterpret_cast<CVector2D*>(&result), reinterpret_cast<const CVector3D*>(&world));
    return result;
}
