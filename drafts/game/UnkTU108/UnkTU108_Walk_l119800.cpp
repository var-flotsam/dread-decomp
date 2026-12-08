// Unit 108: walks a distance along a 2D polyline from a point, forward or backward edge by edge,
// counting only from the edge that holds a given point; false if an edge's normal is not the wanted
// one. Names and layouts are placeholders.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkPolygon2D_71001196d8;

struct UnkPolyline108 {
    CVector3D* vertices;
    u32 count;
    u8 pad_0xc[0x1c];
    f32 z;
    u8 closed;  // nonzero: the last vertex joins the first

    UnkSegment2D Edge(u32 i) const {
        CVector3D* v = vertices;
        const CVector3D* cur = &v[i];
        const CVector3D* next = count - 1 == i ? v : &v[i + 1];
        return UnkSegment2D(*reinterpret_cast<const CVector2D*>(cur), *reinterpret_cast<const CVector2D*>(next));
    }
    // An open polyline has one edge fewer than vertices.
    u32 EdgeCount() const { return count - (!closed & (count != 0)); }
};
static_assert(__builtin_offsetof(UnkPolyline108, z) == 0x28, "UnkPolyline108 layout");

inline bool Near(f32 a, f32 b) {
    const f32 eps = 0.001f;
    return b - eps <= a && b + eps >= a;
}
bool fn_7100119800(UnkPolygon2D_71001196d8* polygon, u32 vertex, const CVector2D* point, bool flag, f32 tolerance, void* a,
                   void* b) {
    const UnkPolyline108* path = reinterpret_cast<const UnkPolyline108*>(polygon);
    const CVector2D* mark = static_cast<const CVector2D*>(a);
    const CVector2D* wantedNormal = static_cast<const CVector2D*>(b);
    u32 index = vertex;
    bool forward = flag;
    f32 distance = tolerance;

    if (distance > 0.0f) {
        f32 px = point->x;
        f32 py = point->y;
        bool counting = false;
        do {
            UnkSegment2D seg = path->Edge(index);
            u32 next = index + 1;
            if (wantedNormal != nullptr) {
                UnkVec2Result n = fn_7100125e78(&seg);
                if (!Near(n.x, wantedNormal->x) || !Near(n.y, wantedNormal->y))
                    return false;
            }

            u8 closed = path->closed;
            const CVector2D* corner = &seg.start;
            if (forward) {
                if (!closed && path->EdgeCount() - 1 <= index)
                    return true;
                index = path->EdgeCount() - 1 == index ? 0 : next;
                corner = &seg.end;
            } else {
                if (index == 0 && !closed)
                    return true;
                index = index == 0 ? path->EdgeCount() - 1 : index - 1;
            }

            if (counting || fn_7100125c64(&seg, mark, false, 0.1f)) {
                f32 dx = px - corner->x;
                f32 dy = py - corner->y;
                distance -= sqrtf(dx * dx + dy * dy);
                counting = true;
            } else {
                counting = false;
            }
            px = corner->x;
            py = corner->y;
        } while (distance > 0.0f);
    }
    return true;
}
