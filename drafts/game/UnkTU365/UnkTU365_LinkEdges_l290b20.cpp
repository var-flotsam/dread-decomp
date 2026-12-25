// navmesh::CNavMeshGenerator's unit (tools/tu_map.py unit 365): for each link of a list, finds the outline
// edges that end at its two points and files the pair in one of two lists, by whether the outline runs on in
// line with the link at both ends.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkNoArg.h"
#include "base/UnkVtableList.h"
#include "base/math/CVectorOps.h"
#include "base/math/IsNear.h"
#include "base/math/UnkSegment2D.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/UnkPolygonEdges.h"
#include "game/UnkTU365_Lists.h"
#include "types.h"

using base::math::CVector2D;

struct UnkEdgeCursor_b0228;
// The original's unit defines it, so the compiler knows it doesn't keep `self`; noescape says so here.
UnkSegment2D fn_7100289128(UnkEdgeCursor_b0228* __attribute__((noescape)) self);

// A point copied component by component.
struct UnkPoint_l290b20 {
    f32 x, y;

    UnkPoint_l290b20() : x(0.0f), y(0.0f) {}
    UnkPoint_l290b20(const UnkPoint_l290b20& other) : x(other.x), y(other.y) {}
    UnkPoint_l290b20& operator=(const CVector2D& v) {
        x = v.x;
        y = v.y;
        return *this;
    }
};

// The two outline edges a link joins, each a polygon and the index of its edge, and the points to use where
// no edge was found (UnkEdgeCursor_b0228).
struct UnkJoin_l290b20 {
    const UnkPolygon2D* first = nullptr;
    u32 first_index = 0;
    const UnkPolygon2D* second = nullptr;  // 0x10
    u32 second_index = 0;                  // 0x18
    UnkPoint_l290b20 first_point;          // 0x1c
    UnkPoint_l290b20 second_point;         // 0x24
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
    // Adds a join with both edges found, which needs no points.
    inline void AddEdges(const UnkJoin_l290b20& join) {
        void* memory = allocator->Allocate(sizeof(UnkJoinNode_l290b20), 8, flags);
        if (memory) {
            auto* node = new (memory) UnkJoinNode_l290b20(join);
            node->value.first_point = CVector2D{0.0f, 0.0f};
            node->value.second_point = CVector2D{0.0f, 0.0f};
            PushBack(node);
        }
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
static inline UnkSegment2D NextEdge_l290b20(const UnkPolygon2D* p, u32 i) {
    if (p->closed || i < polygon_edges::EdgeCount(p) - 1)
        return polygon_edges::EdgeAt(p, i == polygon_edges::EdgeCount(p) - 1 ? 0 : i + 1);
    UnkSegment2D last = polygon_edges::EdgeAt(p, i);
    return UnkSegment2D(last.end, last.end);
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

// The unit direction from one point to another; zero when they are the same.
static inline CVector2D Direction_l290b20(const CVector2D& from, const CVector2D& to) {
    CVector2D direction = to - from;
    f32 length = Length(direction);
    if (length != 0.0f)
        direction = direction * (1.0f / length);
    return direction;
}

void fn_7100290b20(UnkNoArg, UnkPart_l291390* part, base::UnkVtableList<UnkNode30_l291390>* a,
                   base::UnkVtableList<UnkNode30_l291390>* b, base::UnkVtableList<UnkNode30_l291390>* c,
                   bool flag) {
    auto* outline = reinterpret_cast<UnkPolygonCollection2D*>(part);
    auto* turning = reinterpret_cast<UnkJoinList_l290b20*>(b);
    auto* straight = reinterpret_cast<UnkJoinList_l290b20*>(c);
    for (auto* link = reinterpret_cast<UnkLinkNode_l290b20*>(a->head); link; link = link->next) {
        UnkJoin_l290b20 join;
        const UnkPolygon2D* end = outline->polygons + outline->count;
        for (const UnkPolygon2D* polygon = outline->polygons; polygon != end; ++polygon) {
            GetDefaultAllocator();
            for (u32 i = 0; i < polygon_edges::EdgeCount(polygon); ++i) {
                UnkSegment2D edge = polygon_edges::EdgeAt(polygon, i);
                if (IsClose_l290b20(edge.end, link->a)) {
                    join.first = polygon;
                    join.first_index = i;
                } else if (IsClose_l290b20(edge.end, link->b)) {
                    join.second = polygon;
                    join.second_index = i;
                }
            }
        }

        if (join.first && join.second) {
            UnkSegment2D first_edge = polygon_edges::EdgeAt(join.first, join.first_index);
            UnkSegment2D second_edge = polygon_edges::EdgeAt(join.second, join.second_index);
            UnkSegment2D after_first = NextEdge_l290b20(join.first, join.first_index);
            UnkSegment2D after_second = NextEdge_l290b20(join.second, join.second_index);

            CVector2D across = Direction_l290b20(first_edge.end, second_edge.end);
            CVector2D first_back = Direction_l290b20(first_edge.end, first_edge.start);
            CVector2D second_back = Direction_l290b20(second_edge.end, second_edge.start);
            CVector2D first_on = Direction_l290b20(after_first.start, after_first.end);
            CVector2D second_on = Direction_l290b20(after_second.start, after_second.end);
            // Neither of these is used.
            UnkSegment2D link_edge(link->a, link->b);
            UnkSegment2D join_edge = fn_7100289128(reinterpret_cast<UnkEdgeCursor_b0228*>(&join));

            if ((IsNear(Dot(across, first_back), 1.0f) || IsNear(Dot(across, first_on), 1.0f)) &&
                (IsNear(Dot(CVector2D{-across.x, -across.y}, second_back), 1.0f) ||
                 IsNear(Dot(CVector2D{-across.x, -across.y}, second_on), 1.0f)))
                straight->AddEdges(join);
            else
                turning->AddEdges(join);
        } else if (flag) {
            if (!join.first)
                join.first_point = link->a;
            if (!join.second)
                join.second_point = link->b;
            turning->Add(join);
        }
    }
}
