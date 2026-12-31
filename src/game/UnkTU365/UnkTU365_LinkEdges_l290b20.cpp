// navmesh::CNavMeshGenerator's unit (tools/tu_map.py unit 365): for each link of a list, finds the outline
// edges that end at its two points and files the pair in one of two lists, by whether the outline runs on in
// line with the link at both ends.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkNoArg.h"
#include "base/UnkPtrIter.h"
#include "base/UnkVtableList.h"
#include "base/math/CVectorOps.h"
#include "base/math/IsNear.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkPolygonArray_710028f12c.h"
#include "game/UnkTU365_Lists.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkPolygon_b0228 {
    CVector3D* points;  // 0x0
    u32 count;  // 0x8
};

struct UnkEdgeCursor_b0228 {
    UnkPolygon_b0228* first;  // 0x0
    u32 first_index;          // 0x8
    u8 pad_0xc[4];
    UnkPolygon_b0228* second;  // 0x10
    u32 second_index;          // 0x18
    CVector2D first_fallback;  // 0x1c
    CVector2D second_fallback;  // 0x24
};

// Two words copied one by one, as the original does.
struct UnkPoint2_b0228 {
    u32 x_bits, y_bits;
    UnkPoint2_b0228() = default;
    UnkPoint2_b0228(const CVector2D* v) {
        const u32* w = reinterpret_cast<const u32*>(v);
        x_bits = w[0];
        y_bits = w[1];
    }
    operator const CVector2D&() const { return *reinterpret_cast<const CVector2D*>(this); }
};

static inline void EdgeOf(UnkSegment2D* seg, UnkPolygon_b0228* poly, u32 index) {
    CVector3D* start = &poly->points[index];
    CVector3D* next = poly->count - 1 == index ? poly->points : &poly->points[index + 1];
    new (seg) UnkSegment2D(*reinterpret_cast<CVector2D*>(start), *reinterpret_cast<CVector2D*>(next));
}

UnkSegment2D fn_7100289128(UnkEdgeCursor_b0228* self) {
    UnkSegment2D seg;
    const CVector2D* src;
    if (self->first) {
        EdgeOf(&seg, self->first, self->first_index);
        src = &seg.end;
    } else {
        src = &self->first_fallback;
    }
    UnkPoint2_b0228 a(src);
    if (self->second) {
        EdgeOf(&seg, self->second, self->second_index);
        src = &seg.end;
    } else {
        src = &self->second_fallback;
    }
    UnkPoint2_b0228 b(src);
    return UnkSegment2D(a, b);
}

// A point copied component by component.
struct UnkPoint_l290b20 {
    f32 x, y;

    UnkPoint_l290b20() : x(0.0f), y(0.0f) {}
    UnkPoint_l290b20(const UnkPoint_l290b20& other) : x(other.x), y(other.y) {}
    UnkPoint_l290b20& operator=(CVector2D v) {
        x = v.x;
        y = v.y;
        return *this;
    }
};

// The two outline edges a link joins, each a polygon and the index of its edge, and the points to use where
// no edge was found (UnkEdgeCursor_b0228).
struct UnkJoin_l290b20 {
    const UnkPolygon_710028f12c* first = nullptr;
    u32 first_index = 0;
    const UnkPolygon_710028f12c* second = nullptr;  // 0x10
    u32 second_index = 0;                           // 0x18
    UnkPoint_l290b20 first_point;                   // 0x1c
    UnkPoint_l290b20 second_point;                  // 0x24
};
static_assert(sizeof(UnkJoin_l290b20) == 0x30, "layout");

struct UnkJoinNode_l290b20 {
    UnkJoin_l290b20 value;
    UnkJoinNode_l290b20* next;  // 0x30

    explicit UnkJoinNode_l290b20(const UnkJoin_l290b20& join) : value(join), next(nullptr) {}
};

struct UnkJoinList_l290b20 : base::UnkVtableList<UnkJoinNode_l290b20> {
    inline void Add(const UnkJoin_l290b20& join) {
        void* memory = allocator->Allocate(sizeof(UnkJoinNode_l290b20), 8, flags);
        if (memory)
            PushBack(new (memory) UnkJoinNode_l290b20(join));
    }
};

// A link between two points.
struct UnkLinkNode_l290b20 {
    u8 pad_0x0[0xc];
    CVector2D a;  // 0xc
    u8 pad_0x14[0x10];
    CVector2D b;  // 0x24
    u8 pad_0x2c[0x4];
    UnkLinkNode_l290b20* next;  // 0x30
};

// The edge after edge i; after the last edge of an open polygon, a zero-length one at its end.
inline UnkSegment2D NextEdge_l290b20(const UnkPolygon_710028f12c* p, u32 i) {
    if (p->closed || i < p->EdgeCount() - 1)
        return p->Edge(i == p->EdgeCount() - 1 ? 0 : i + 1);
    UnkSegment2D last = p->Edge(i);
    return UnkSegment2D(last.end, last.end);
}

inline base::UnkPtrIter<const UnkPolygon_710028f12c> Begin_l290b20(const UnkPolygonArray_710028f12c* polygons) {
    return {polygons->data};
}
inline base::UnkPtrIter<const UnkPolygon_710028f12c> End_l290b20(const UnkPolygonArray_710028f12c* polygons) {
    return {polygons->data + polygons->count};
}

// Whether `a` lies within 1 of `b`.
static inline bool IsClose_l290b20(f32 a, f32 b) {
    return a - 1.0f <= b && a + 1.0f >= b;
}

inline bool IsClose_l290b20(const CVector2D& a, const CVector2D& b) {
    if (!IsClose_l290b20(a.x, b.x))
        return false;
    return IsClose_l290b20(a.y, b.y);
}

static inline CVector2D Negate_l290b20(const CVector2D& v) { return CVector2D{-v.x, -v.y}; }

// The unit vector from `from` to `to` (zero when they are equal).
inline CVector2D Direction_l290b20(const CVector2D& from, const CVector2D& to) {
    CVector2D direction = to - from;
    f32 length = Length(direction);
    if (length != 0.0f)
        direction = direction * (1.0f / length);
    return direction;
}

// The same, returned from two places.
inline CVector2D Direction2_l290b20(const CVector2D& from, const CVector2D& to) {
    CVector2D direction = to - from;
    f32 length = Length(direction);
    if (length != 0.0f)
        return direction * (1.0f / length);
    return direction;
}

// CLEANUP(steering): inlining: second_on has its own copy of the direction helper, with one return, for the
// register order
void fn_7100290b20(UnkNoArg, UnkPart_l291390* part, base::UnkVtableList<UnkNode30_l291390>* a,
                   base::UnkVtableList<UnkNode30_l291390>* b, base::UnkVtableList<UnkNode30_l291390>* c,
                   bool flag) {
    auto* outline = reinterpret_cast<UnkPolygonArray_710028f12c*>(part);
    auto* turning = reinterpret_cast<UnkJoinList_l290b20*>(b);
    auto* straight = reinterpret_cast<UnkJoinList_l290b20*>(c);
    for (auto* link = reinterpret_cast<UnkLinkNode_l290b20*>(a->head); link; link = link->next) {
        UnkJoin_l290b20 join;
        for (auto it = Begin_l290b20(outline), last = End_l290b20(outline); it != last; ++it) {
            const UnkPolygon_710028f12c* polygon = &*it;
            GetDefaultAllocator();
            for (u32 i = 0; i < polygon->EdgeCount(); ++i) {
                UnkSegment2D edge = polygon->Edge(i);
                if (IsClose_l290b20(edge.end, link->a)) {
                    join.first = polygon;
                    join.first_index = i;
                } else if (IsClose_l290b20(edge.end, link->b)) {
                    join.second = polygon;
                    join.second_index = i;
                }
            }
        }

        bool no_first = !join.first;
        bool no_second = !join.second;
        if (!no_first && !no_second) {
            UnkSegment2D first_edge = join.first->Edge(join.first_index);
            UnkSegment2D second_edge = join.second->Edge(join.second_index);
            UnkSegment2D after_first = NextEdge_l290b20(join.first, join.first_index);
            UnkSegment2D after_second = NextEdge_l290b20(join.second, join.second_index);

            CVector2D across = Direction2_l290b20(first_edge.end, second_edge.end);
            CVector2D first_back = Direction2_l290b20(first_edge.end, first_edge.start);
            CVector2D second_back = Direction2_l290b20(second_edge.end, second_edge.start);
            CVector2D first_on = Direction2_l290b20(after_first.start, after_first.end);
            CVector2D second_on = Direction_l290b20(after_second.start, after_second.end);
            // The original builds these two and reads neither.
            UnkSegment2D link_edge(link->a, link->b);
            UnkSegment2D join_edge = fn_7100289128(reinterpret_cast<UnkEdgeCursor_b0228*>(&join));

            f32 along_first_back = Dot(across, first_back);
            f32 along_first_on = Dot(across, first_on);
            f32 along_second_back = Dot(Negate_l290b20(across), second_back);
            f32 along_second_on = Dot(Negate_l290b20(across), second_on);
            if ((IsNear(along_first_back, 1.0f) || IsNear(along_first_on, 1.0f)) &&
                (IsNear(along_second_back, 1.0f) || IsNear(along_second_on, 1.0f)))
                straight->Add(join);
            else
                turning->Add(join);
        } else if (flag) {
            if (no_first)
                join.first_point = link->a;
            if (no_second)
                join.second_point = link->b;
            turning->Add(join);
        }
    }
}
