// Unit 108: from the edge of a 2D polygon nearest to a point, walks the edges along a direction while they turn
// less than a given amount, and returns the corner it stops at, mapped back through the polygon's matrix.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/UnkMat4f.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkPolygonEdgeQuery.h"
#include "game/UnkPolygonEdges.h"
#include "game/UnkTU108.h"
#include "game/UnkTU54.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;

// The x and y of a point.
struct UnkPlanePoint_l1182bc : CVector2D {
    explicit UnkPlanePoint_l1182bc(const Vector3& v) {
        fn_710007b430(this, reinterpret_cast<const CVector3D*>(&v));
    }
};

// An empty callback in std::function's layout. The query is in this unit, so the original knows that it leaves
// its empty callbacks empty and destroys none after the call.
struct alignas(16) UnkNoCallback_l1182bc {
    u8 storage[0x20];
    void* callable;
    UnkNoCallback_l1182bc() : callable(nullptr) {}
    UnkNoCallback_l1182bc(const UnkNoCallback_l1182bc& o) : callable(o.callable) {}
};
using UnkEdgeQuery_l1182bc = void (*)(const UnkPolygon2D* polygon, const CVector2D* point, s32* edge, f32* t,
                                      CVector2D* closest, f32* distance, bool flag, UnkNoCallback_l1182bc filter,
                                      UnkNoCallback_l1182bc visit);

// A point of the plane with a zero depth.
struct UnkFlatPoint_l1182bc : Vector3 {
    explicit UnkFlatPoint_l1182bc(const CVector2D& p) {
        x = p.x;
        y = p.y;
        z = 0.0f;
    }
};

// The address of a temporary, for the callees that take their vector by pointer.
template <class T>
static inline const T* AddressOf(const T& value) {
    return &value;
}

// A segment of two zero points whose length is not known yet.
static inline void Clear(UnkSegment2D* segment) {
    segment->start.x = 0.0f;
    segment->start.y = 0.0f;
    segment->end.x = 0.0f;
    segment->end.y = 0.0f;
    segment->field_0x10 = -1.0f;
}

// How far the edge from vertex i goes along the direction.
static inline f32 Along(const UnkPolygon2D* polygon, u32 i, const CVector2D& dir) {
    UnkSegment2D edge = polygon_edges::EdgeAt(polygon, i);
    return Dot(edge.end - edge.start, dir);
}

// Whether an open polygon goes on past edge i in the direction.
static inline bool GoesOn(const UnkPolygon2D* polygon, u32 i, const CVector2D& dir) {
    f32 along = Along(polygon, i, dir);
    u8 closed = polygon->closed;
    if (along > 0.0f)
        return closed || polygon_edges::EdgeCount(polygon) - 1 > i;
    return i != 0 || closed;
}

// The edge after edge i in the direction.
static inline u32 NextAlong(const UnkPolygon2D* polygon, u32 i, const CVector2D& dir) {
    if (Along(polygon, i, dir) > 0.0f)
        return polygon_edges::EdgeCount(polygon) - 1 == i ? 0 : i + 1;
    return i == 0 ? polygon_edges::EdgeCount(polygon) - 1 : i - 1;
}

static inline bool IsNear(f32 wanted, f32 value) {
    return wanted - 1e-5f <= value && wanted + 1e-5f >= value;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
UnkProbePoint_l9e6684 fn_71001182bc(UnkStruct_0x48* object, f32 step, const CVector2D& origin, const CVector2D& dir,
                                    const UnkMatrix44_7100078c9c& xf) {
    const UnkPolygon2D* polygon = reinterpret_cast<const UnkPolygon2D*>(object);
    Matrix44 inverse = fn_7100078314(reinterpret_cast<const Matrix44*>(&xf));
    Vector3 local = TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&inverse),
                                                                AddressOf(UnkFlatPoint_l1182bc(origin)));
    s32 nearest = -1;
    f32 t = -1.0f;
    CVector2D closest = {0.0f, 0.0f};
    reinterpret_cast<UnkEdgeQuery_l1182bc>(&fn_7100117ba0)(polygon, AddressOf(UnkPlanePoint_l1182bc(local)), &nearest,
                                                           &t, &closest, nullptr, false, UnkNoCallback_l1182bc(),
                                                           UnkNoCallback_l1182bc());

    u32 vertex = nearest;
    f32 along = Along(polygon, vertex, dir);
    bool backward = !IsNear(along, 0.0f) && !(along > 0.0f);
    UnkSegment2D first = polygon_edges::EdgeAt(polygon, vertex);
    UnkVec2Result first_normal = fn_7100125e78(&first);
    UnkSegment2D stop;
    Clear(&stop);
    for (u32 i = 0; i < polygon_edges::EdgeCount(polygon); ++i) {
        if (!GoesOn(polygon, vertex, dir)) {
            UnkSegment2D last = polygon_edges::EdgeAt(polygon, vertex);
            const CVector2D& end_point = backward ? last.start : last.end;
            f32 x = end_point.x;
            f32 y = end_point.y;
            CVector2D corner = {x, y};
            UnkSegment2D end(corner, corner);
            fn_7100125b44(&stop, &end);
            break;
        }
        vertex = NextAlong(polygon, vertex, dir);
        UnkSegment2D edge = polygon_edges::EdgeAt(polygon, vertex);
        UnkVec2Result normal = fn_7100125e78(&edge);
        if (normal.x * first_normal.x + normal.y * first_normal.y < 1.0f - step) {
            fn_7100125b44(&stop, &edge);
            break;
        }
    }
    const CVector2D& stop_point = backward ? stop.end : stop.start;
    UnkProbePoint_l9e6684 result;
    fn_710007b430(reinterpret_cast<CVector2D*>(&result),
                  reinterpret_cast<const CVector3D*>(AddressOf(TransformPointByMatrixWithPerspectiveDivide(
                      reinterpret_cast<const UnkMat4f*>(&xf), AddressOf(Vector3(stop_point.x, stop_point.y, 0.0f))))));
    return result;
}
