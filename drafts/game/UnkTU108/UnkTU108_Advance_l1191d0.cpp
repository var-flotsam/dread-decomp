// Unit 108: walks a given distance along a 2D polyline from a point on one of its edges, forward or
// backward, edge by edge, and reports where it stops. Names and layouts are placeholders.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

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
    u32 EdgeCount() const { return count - ((count != 0) & !closed); }
};
static_assert(__builtin_offsetof(UnkPolyline108, z) == 0x28, "UnkPolyline108 layout");

inline bool Near(f32 a, f32 b) {
    const f32 eps = 0.001f;
    return a >= b - eps && a <= b + eps;
}

void fn_71001191d0(const UnkPolyline108* path, u32 index, const CVector2D* from, bool forward, f32 distance,
                   f32 minNormalY, CVector3D* outPos, u32* outIndex, f32* outT, bool* outReached, f32* outRemaining,
                   const CVector2D* wantedNormal) {
    if (!(distance < 0.0f || distance > 0.0f))
        return;
    f32 t = forward ? 1.0f : 0.0f;
    f32 px = from->x;
    f32 py = from->y;
    f32 remaining = distance;
    do {
        UnkSegment2D seg = path->Edge(index);
        u32 next = index + 1;
        if (wantedNormal != nullptr) {
            UnkVec2Result n = fn_7100125e78(&seg);
            if (!Near(n.x, wantedNormal->x) || !Near(n.y, wantedNormal->y))
                return;
        } else {
            UnkVec2Result n = fn_7100125e78(&seg);
            if (n.y < minNormalY)
                return;
        }

        const CVector2D* corner;
        bool canContinue;
        u8 closed = path->closed;
        if (forward) {
            corner = &seg.end;
            canContinue = closed || path->EdgeCount() - 1 > index;
        } else {
            corner = &seg.start;
            canContinue = closed || index != 0;
        }

        f32 dist = 0.0f;
        if (distance >= 0.0f) {
            f32 dx = px - corner->x;
            f32 dy = py - corner->y;
            dist = sqrtf(dx * dx + dy * dy);
            if (dist >= remaining) {
                f32 ex, ey;
                if (forward) {
                    ex = seg.end.x - seg.start.x;
                    ey = seg.end.y - seg.start.y;
                } else {
                    ex = seg.start.x - seg.end.x;
                    ey = seg.start.y - seg.end.y;
                }
                f32 len = sqrtf(ex * ex + ey * ey);
                if (outPos != nullptr)
                    *outPos = CVector3D{px + remaining * (ex / len), py + remaining * (ey / len), path->z};
                if (outIndex != nullptr)
                    *outIndex = index;
                if (outT != nullptr) {
                    *outT = remaining / len;
                    if (forward)
                        *outT = 1.0f - remaining / len;
                }
                if (outReached != nullptr)
                    *outReached = true;
                if (outRemaining != nullptr)
                    *outRemaining = 0.0f;
                return;
            }
        }
        if (!canContinue)
            return;
        remaining = distance >= 0.0f ? remaining - dist : remaining;

        if (outPos != nullptr)
            *outPos = CVector3D{corner->x, corner->y, path->z};
        if (outIndex != nullptr)
            *outIndex = index;
        if (outT != nullptr)
            *outT = t;
        if (outReached != nullptr)
            *outReached = false;
        if (outRemaining != nullptr)
            *outRemaining = remaining;

        if (forward)
            index = path->EdgeCount() - 1 == index ? 0 : next;
        else
            index = index == 0 ? path->EdgeCount() - 1 : index - 1;
        px = corner->x;
        py = corner->y;
    } while (distance < 0.0f || remaining > 0.0f);
}
