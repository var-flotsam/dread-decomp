// Unit 442 (0x710035debc-0x710035fa0c, no class hint): the path an AI component follows
// (UnkAIPathFollower): a 2D polygon, open or closed, with the vertex
// layout of src/base/spatial/UnkPolygon2D.cpp, and each edge's length at +0x48. Holds the side
// search fn_710035e8d8: the points of the path nearest to two points, the distance between them
// along the path and the direction to go.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <float.h>
#include <math.h>

#include <functional>
#include <new>

#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/GetPathSegmentEntryOrFallback.h"
#include "game/UnkPolygonEdgeQuery.h"
#include "game/malloc.h"
#include "types.h"
#include "game/UnkAIPath.h"

using base::math::CVector2D;

struct UnkAIPathVertex {
    CVector2D pos;
    f32 field_0x8;
};

inline u32 UnkAIPath::EdgeCount() const { return count - (!closed && count != 0); }
inline u32 UnkAIPath::NextEdge(u32 i) const { return i == EdgeCount() - 1 ? 0 : i + 1; }
inline u32 UnkAIPath::PrevEdge(u32 i) const { return (i == 0 ? EdgeCount() : i) - 1; }
inline f32 UnkAIPath::EdgeLength(u32 i) const { return i < EdgeCount() ? lengths[i] : -1.0f; }
inline void UnkAIPath::Edge(UnkSegment2D* seg, u32 i) const { new (seg) UnkSegment2D(vertices[i].pos, (count - 1 == i ? vertices : &vertices[i + 1])->pos); }

struct UnkPolygon2D;

static inline bool IsNear(f32 a, f32 b) {
    return a - 0.001f <= b && a + 0.001f >= b;
}

// The point as the callees take it, copied word by word.
struct UnkPathPoint_l35e8d8 : CVector2D {
    UnkPathPoint_l35e8d8(const CVector2D& p) : CVector2D{p.x, p.y} {}
    UnkPathPoint_l35e8d8(const UnkPathPoint_l35e8d8& p) : CVector2D{p.x, p.y} {}
    void CopyTo(CVector2D* out) const {
        out->x = x;
        out->y = y;
    }
};

// The distance between two points.
inline f32 Distance_710035e8d8(const CVector2D& a, const CVector2D& b) {
    const f32 dx = a.x - b.x;
    const f32 dy = a.y - b.y;
    return sqrtf(dx * dx + dy * dy);
}
// The same, with the points the other way round.
static inline f32 DistanceTo(CVector2D from, CVector2D to) {
    return Distance_710035e8d8(to, from);
}

// Whether going `forward` along the segment goes against `dir`.
static inline bool RunsAgainst(bool forward, f32 dot) {
    return (forward && dot < 0.0f) || (dot > 0.0f && !forward);
}
inline f32 Along_710035e8d8(const UnkSegment2D& seg, const CVector2D& dir) {
    return (seg.end.x - seg.start.x) * dir.x + (seg.end.y - seg.start.y) * dir.y;
}
static inline bool IsZero(const UnkPathPoint_l35e8d8& v) { return IsNear(v.x, 0.0f) && IsNear(v.y, 0.0f); }

// The types src/game/CAIComponent.cpp declares this function with (its parameters are used as
// UnkAIPath, bool*, u32*, u32*, f32*, UnkSegment2D* and a std::function<bool(const CVector2D&)>).
struct UnkAIPathFollower;
struct UnkAIPathSearchOut;

// Finds the path's points nearest to `to` (through `filter`; no such point fails when there is a
// filter) and to `from`, their edges (`out_b`, `out_a`) and the distance between them along the path
// (`out_c`). On an open path the direction is toward the larger edge (or along `t` on one edge); on a
// closed one it is the shorter way round, the way against `flag` costing `limit` more. `out_0x7` gets
// whether the way is forward and `blocked` whether `dir_a` points against it; `point` gets the point
// nearest to `to` and `out` the edge of `from`.
bool fn_710035e8d8(UnkAIPathFollower* self, const CVector2D* from, const CVector2D* to, const CVector2D* dir_a,
                   const CVector2D* dir_b, bool flag, CVector2D* point, u32* out_0x7, f32 limit, bool* blocked,
                   f32* out_a, f32* out_b, u32* out_c, UnkAIPathSearchOut* out, std::function<void()> filter) {
    const UnkAIPath* path = reinterpret_cast<const UnkAIPath*>(self);
    const UnkPolygon2D* polygon = reinterpret_cast<const UnkPolygon2D*>(self);
    bool* forward = reinterpret_cast<bool*>(out_0x7);
    if (path->EdgeCount() == 0)
        return false;
    *blocked = false;
    *forward = true;
    s32 edge_to = -1;
    f32 t_to = -1.0f;
    UnkPathPoint_l35e8d8 closest_to(*to);
    fn_7100117f98(polygon, to, &edge_to, &t_to, &closest_to, nullptr, false,
                  reinterpret_cast<const UnkPointFilter&>(filter), UnkEdgeVisitor());
    if (edge_to < 0 && filter)
        return false;
    *reinterpret_cast<s32*>(out_b) = edge_to;
    s32 edge_from = -1;
    f32 t_from = -1.0f;
    UnkPathPoint_l35e8d8 closest_from(*from);
    fn_7100117f98(polygon, from, &edge_from, &t_from, &closest_from, nullptr, false, UnkPointFilter(),
                  UnkEdgeVisitor());
    if (edge_from < 0) {
        *reinterpret_cast<u32*>(out_a) = 0;
        return false;
    }
    *reinterpret_cast<s32*>(out_a) = edge_from;
    f32* distance = reinterpret_cast<f32*>(out_c);
    if (!path->closed) {
        UnkSegment2D seg;
        path->Edge(&seg, edge_from);
        f32 d;
        if (edge_to == edge_from) {
            const UnkPathPoint_l35e8d8 start(closest_from);
            f32 len = fn_7100125fbc(&seg);
            f32 r = len > FLT_EPSILON ? Distance_710035e8d8(start, seg.start) / len : 0.0f;
            if (!IsNear(t_to, r)) {
                flag = true;
                if (t_to < r)
                    flag = false;
            }
            d = len * (t_to - t_from);
        } else {
            flag = edge_to > edge_from;
            d = fn_710035e5f8(path, edge_from, edge_to, t_from, t_to);
        }
        *distance = fabsf(d);
        *blocked = false;
        if (!IsZero(*dir_a) && RunsAgainst(flag, Along_710035e8d8(seg, *dir_a)))
            *blocked = true;
        closest_to.CopyTo(point);
        *forward = flag;
        fn_7100125b44(reinterpret_cast<UnkSegment2D*>(out), &seg);
        return true;
    }

    UnkSegment2D seg;
    // The distances forward and back: on one edge the direct one (if not zero), the other way round
    // otherwise.
    const s32 first = edge_from;
    f32 back = 0.0f;
    f32 fwd = 0.0f;
    const UnkPathPoint_l35e8d8 start(closest_from);
    if (first == edge_to) {
        path->Edge(&seg, first);
        f32 len = path->EdgeLength(first);
        f32 r = len > FLT_EPSILON ? Distance_710035e8d8(start, seg.start) / len : 0.0f;
        if (t_to > r) {
            fwd = len * (t_to - r);
            back = FLT_MAX;
        } else {
            back = len * (r - t_to);
            fwd = FLT_MAX;
        }
    }
    if (fwd == 0.0f) {
        // From the end of the edge of `from` to the start of the edge of `to`.
        u32 i = path->NextEdge(first);
        path->Edge(&seg, i);
        fwd += Distance_710035e8d8(seg.start, start);
        while (i != (u32)edge_to) {
            fwd += path->EdgeLength(i);
            i = path->NextEdge(i);
        }
        path->Edge(&seg, edge_to);
        fwd += DistanceTo(seg.start, closest_to);
        if (!flag)
            fwd += limit;
    }
    if (back == 0.0f) {
        // From the start of the edge of `from` back to the end of the edge of `to`.
        u32 i = path->PrevEdge(first);
        path->Edge(&seg, i);
        back += Distance_710035e8d8(seg.end, start);
        while (i != (u32)edge_to) {
            back += path->EdgeLength(i);
            i = path->PrevEdge(i);
        }
        path->Edge(&seg, edge_to);
        back += DistanceTo(seg.end, closest_to);
        if (flag)
            back += limit;
    }
    // The shorter way; ties go back.
    const bool shorter = !(back <= fwd);
    *distance = shorter ? fwd : back;
    path->Edge(&seg, edge_from);
    if (!IsZero(*dir_a) && RunsAgainst(shorter, Along_710035e8d8(seg, *dir_a)))
        *blocked = true;
    closest_to.CopyTo(point);
    if (shorter)
        *forward = true;
    else
        *forward = false;
    fn_7100125b44(reinterpret_cast<UnkSegment2D*>(out), &seg);
    return true;
}
