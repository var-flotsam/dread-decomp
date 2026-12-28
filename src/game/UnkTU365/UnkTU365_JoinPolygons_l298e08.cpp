// Unit 365 (navmesh::CNavMeshGenerator): joins neighbouring polygons of a region across their shared edges, the
// longest edge first, while the joined polygon stays convex; a shared edge that a portal of the scratch list runs
// along is kept. The three functions share a file because the first keeps its list's fields in registers across the
// calls: the original's compiler saw that the other two only read the list.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkNoArg.h"
#include "base/UnkVtableList.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/UnkPolygonEdges.h"
#include "game/UnkTU108.h"
#include "game/UnkTU365.h"
#include "game/UnkTU365_Lists.h"
#include "game/UnkTileOutline.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;

struct UnkCachedSegment2D;
struct UnkPolygonNode_l297cd8;
struct UnkUnit108List_A1_b73;
struct UnkUnit108Point_A1_b73;
struct UnkVec3_71003e6530;

bool fn_71002a25f0(UnkNoArg, const UnkTileOutline* a, u32 edge_a, const UnkTileOutline* b, u32 edge_b);
extern char g_unk_7101a210d8[];

struct UnkNavPolygon_l298e08;

// An edge of a polygon.
struct UnkEdgeRef_l298e08 {
    UnkNavPolygon_l298e08* polygon;
    u32 edge;
};

// The edge on the other side of each edge of a polygon.
struct UnkEdgeLinkNode_l298e08 {
    UnkEdgeRef_l298e08 value;
    UnkEdgeLinkNode_l298e08* next;  // 0x10
};

struct UnkEdgeLinks_l298e08 : base::UnkVtableList<UnkEdgeLinkNode_l298e08> {
    UnkEdgeLinks_l298e08() {
        vtable = g_unk_7101a20f00 + 0x10;
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
    ~UnkEdgeLinks_l298e08() {
        vtable = g_unk_7101a20f00 + 0x10;
        Clear();
    }

    // The link of an edge, or null past the end of the list.
    UnkEdgeRef_l298e08* Find(u32 index) const {
        u32 i = 0;
        for (UnkEdgeLinkNode_l298e08* node = head; node; node = node->next, ++i)
            if (i == index)
                return &node->value;
        return nullptr;
    }
    UnkEdgeRef_l298e08& At(u32 index) const {
        UnkEdgeLinkNode_l298e08* node = head;
        for (u32 i = 0; i < index; ++i)
            node = node->next;
        return node->value;
    }
    void Set(u32 index, const UnkEdgeRef_l298e08& link) {
        if (index < count)
            At(index) = link;
    }
    void Add(const UnkEdgeRef_l298e08& link) {
        void* memory = allocator->Allocate(sizeof(UnkEdgeLinkNode_l298e08), 8, flags);
        if (memory)
            PushBack(new (memory) UnkEdgeLinkNode_l298e08{link, nullptr});
    }
};

struct UnkNavPolygon_l298e08 {
    UnkTileOutline outline;
    UnkEdgeLinks_l298e08 links;  // 0x48
    s32 field_0x78;

    UnkNavPolygon_l298e08() : field_0x78(-1) {}

    const CVector2D& Point(u32 i) const { return reinterpret_cast<const CVector2D&>(outline.points.data[i]); }
    UnkSegment2D Edge(u32 i) const {
        return UnkSegment2D(Point(i), outline.points.count - 1 == i ? Point(0) : Point(i + 1));
    }
};
static_assert(sizeof(UnkNavPolygon_l298e08) == 0x80, "layout");

// A list whose nodes can be taken out.
template <class Node>
struct UnkErasableList_l298e08 : base::UnkVtableList<Node> {
    using base::UnkVtableList<Node>::allocator;
    using base::UnkVtableList<Node>::count;
    using base::UnkVtableList<Node>::head;
    using base::UnkVtableList<Node>::tail;

    // Unlinks a node and frees it; returns the node after it, or null when it is not in the list.
    Node* Erase(Node* target) {
        Node* node = head;
        Node* prev = nullptr;
        while (node) {
            Node* next = node->next;
            if (node == target) {
                if (prev) {
                    prev->next = next;
                    if (tail == target)
                        tail = prev;
                } else {
                    head = next;
                }
                if (--count == 0) {
                    head = nullptr;
                    tail = nullptr;
                }
                allocator->Free(target);
                return next;
            }
            prev = node;
            node = next;
        }
        return nullptr;
    }
};

struct UnkPolygonNode_l298e08 {
    UnkNavPolygon_l298e08* value;
    UnkPolygonNode_l298e08* next;
};

struct UnkPolygonList_l298e08 : UnkErasableList_l298e08<UnkPolygonNode_l298e08> {
    void Add(UnkNavPolygon_l298e08* polygon) {
        void* memory = allocator->Allocate(sizeof(UnkPolygonNode_l298e08), 8, flags);
        if (memory)
            PushBack(new (memory) UnkPolygonNode_l298e08{polygon, nullptr});
    }
};

// A portal between two outlines: on each side the outline, its edge and the point.
struct UnkPortalSide_l298e08 {
    void* outline;
    u32 edge;
    CVector2D point;  // 0xc
};
struct UnkPortalNode_l298e08 {
    UnkPortalSide_l298e08 a;
    UnkPortalSide_l298e08 b;           // 0x18
    UnkPortalNode_l298e08* next;  // 0x30
};
static_assert(__builtin_offsetof(UnkPortalNode_l298e08, next) == 0x30, "layout");

// Two polygons and the edge each shares with the other.
struct UnkSharedEdge_l298e08 {
    UnkNavPolygon_l298e08* a;
    u32 edge_a;
    UnkNavPolygon_l298e08* b;
    u32 edge_b;
    f32 length_sq;

    // Whether this is the shared edge, seen from either side.
    bool Joins(const UnkNavPolygon_l298e08* polygon, u32 edge, const UnkNavPolygon_l298e08* other,
               u32 other_edge) const {
        return (a == polygon && edge_a == edge && b == other && edge_b == other_edge) ||
               (a == other && edge_a == other_edge && b == polygon && edge_b == edge);
    }
};

struct UnkSharedEdgeNode_l298e08 {
    UnkSharedEdge_l298e08 value;
    UnkSharedEdgeNode_l298e08* next;  // 0x20
};

struct UnkSharedEdges_l298e08 : UnkErasableList_l298e08<UnkSharedEdgeNode_l298e08> {
    using Node = UnkSharedEdgeNode_l298e08;

    UnkSharedEdges_l298e08() {
        vtable = g_unk_7101a210d8 + 0x10;
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
    ~UnkSharedEdges_l298e08() {
        vtable = g_unk_7101a210d8 + 0x10;
        Clear();
    }

    Node* NewNode(const UnkSharedEdge_l298e08& value) {
        void* memory = allocator->Allocate(sizeof(Node), 8, flags);
        return memory ? new (memory) Node{value, nullptr} : nullptr;
    }
    void AddFront(const UnkSharedEdge_l298e08& value) {
        if (Node* node = NewNode(value))
            PushFront(node);
    }
    void AddBack(const UnkSharedEdge_l298e08& value) {
        if (Node* node = NewNode(value))
            PushBack(node);
    }
    void InsertAfter(Node* prev, const UnkSharedEdge_l298e08& value) {
        if (!prev) {
            AddFront(value);
            return;
        }
        if (count == 0) {
            AddBack(value);
            return;
        }
        Node* node = NewNode(value);
        if (!node)
            return;
        Node* next = prev->next;
        prev->next = node;
        node->next = next;
        if (!next)
            tail = node;
        ++count;
    }
    void InsertBefore(Node* pos, const UnkSharedEdge_l298e08& value) {
        Node* prev = nullptr;
        for (Node* node = head; node; prev = node, node = node->next)
            if (node == pos) {
                InsertAfter(prev, value);
                return;
            }
    }
    s32 IndexOf(const UnkNavPolygon_l298e08* polygon, u32 edge, const UnkNavPolygon_l298e08* other,
                u32 other_edge) const {
        u32 index = 0;
        for (Node* node = head; node; node = node->next, ++index)
            if (node->value.Joins(polygon, edge, other, other_edge))
                return index;
        return -1;
    }
    // The first shared edge shorter than the length.
    Node* FirstShorter(f32 length_sq) const {
        for (Node* node = head; node; node = node->next)
            if (node->value.length_sq < length_sq)
                return node;
        return nullptr;
    }
};

// Whether `a` lies within one unit of `b`.
static inline bool WithinOne_7100298e08(f32 a, f32 b) {
    return a - 1.0f <= b && a + 1.0f >= b;
}
inline bool IsNearPoint_7100298e08(const CVector2D& a, const CVector2D& b) {
    return WithinOne_7100298e08(a.x, b.x) && WithinOne_7100298e08(a.y, b.y);
}

// A segment's end point.
static inline CVector2D End_7100298e08(const UnkSegment2D& segment) {
    return segment.end;
}

static inline f32 EdgeLengthSq_7100298e08(const UnkNavPolygon_l298e08* polygon, u32 i) {
    UnkSegment2D segment = polygon->Edge(i);
    return fn_7100126238(reinterpret_cast<UnkCachedSegment2D*>(&segment));
}

// Whether a portal runs along the edge two polygons share, in either direction.
static inline bool HasPortal_7100298e08(const base::UnkVtableList<UnkPortalNode_l298e08>* portals,
                                        const UnkNavPolygon_l298e08* a, u32 edge_a, const UnkNavPolygon_l298e08* b,
                                        u32 edge_b) {
    bool found = false;
    for (UnkPortalNode_l298e08* portal = portals->head; portal; portal = portal->next) {
        CVector2D end_a = a->Edge(edge_a).end;
        CVector2D end_b = b->Edge(edge_b).end;
        if ((IsNearPoint_7100298e08(portal->a.point, end_a) && IsNearPoint_7100298e08(portal->b.point, end_b)) ||
            (IsNearPoint_7100298e08(portal->a.point, end_b) && IsNearPoint_7100298e08(portal->b.point, end_a)))
            found = true;
    }
    return found;
}

void fn_71002a28f4(UnkNavGenerator_ovb0229* self, UnkNavPolygon_l298e08* a, u32 edge_a, UnkNavPolygon_l298e08* b,
                   u32 edge_b, UnkPolygonList_l298e08* polygons, UnkSharedEdges_l298e08* shared);
void fn_71002a2dc8(UnkNavGenerator_ovb0229* self, const UnkEdgeRef_l298e08* joined, UnkNavPolygon_l298e08* polygon,
                   u32 edge, UnkSharedEdges_l298e08* shared, s32* last, UnkNavPolygon_l298e08* out);

void fn_7100298e08(UnkNavGenerator_ovb0229* self, base::UnkVtableList<UnkNode30_l291390>* scratch,
                   base::UnkVtableList<UnkPolygonNode_l297cd8>* polygons) {
    auto* portals = reinterpret_cast<base::UnkVtableList<UnkPortalNode_l298e08>*>(scratch);
    auto* list = reinterpret_cast<UnkPolygonList_l298e08*>(polygons);
    UnkSharedEdges_l298e08 shared;
    for (UnkPolygonNode_l298e08* it = list->head; it; it = it->next) {
        UnkNavPolygon_l298e08* polygon = it->value;
        for (u32 i = 0; i < polygon->links.count; ++i) {
            UnkEdgeRef_l298e08* link = polygon->links.Find(i);
            if (!link)
                continue;
            UnkNavPolygon_l298e08* other = link->polygon;
            if (!other)
                continue;
            u32 other_edge = link->edge;
            if (shared.IndexOf(polygon, i, other, other_edge) >= 0)
                continue;

            f32 length_sq = EdgeLengthSq_7100298e08(polygon, i);
            if (HasPortal_7100298e08(portals, polygon, i, other, other_edge))
                continue;

            UnkSharedEdge_l298e08 value = {polygon, i, other, other_edge, length_sq};
            if (UnkSharedEdgeNode_l298e08* pos = shared.FirstShorter(length_sq))
                shared.InsertBefore(pos, value);
            else
                shared.AddBack(value);
        }
    }

    UnkSharedEdgeNode_l298e08* node = shared.head;
    while (node) {
        while (node && !fn_71002a25f0(UnkNoArg(), &node->value.a->outline, node->value.edge_a,
                                      &node->value.b->outline, node->value.edge_b))
            node = node->next;
        if (!node)
            break;
        UnkSharedEdge_l298e08& value = node->value;
        fn_71002a28f4(self, value.a, value.edge_a, value.b, value.edge_b, list, &shared);
        shared.Erase(node);
        node = shared.head;
    }
}

// Joins two polygons across the edge they share into a new one of the list, which loses the two.
void fn_71002a28f4(UnkNavGenerator_ovb0229* self, UnkNavPolygon_l298e08* a, u32 edge_a, UnkNavPolygon_l298e08* b,
                   u32 edge_b, UnkPolygonList_l298e08* polygons, UnkSharedEdges_l298e08* shared) {
    UnkEdgeRef_l298e08 joined_a = {a, edge_a};
    UnkEdgeRef_l298e08 joined_b = {b, edge_b};
    UnkNavPolygon_l298e08* out = new (AllocateObject(sizeof(UnkNavPolygon_l298e08), 4)) UnkNavPolygon_l298e08();
    fn_7100119f98(&out->outline, true);
    polygons->Add(out);

    s32 last = -1;
    for (u32 i = 0; i < edge_a; ++i)
        fn_71002a2dc8(self, &joined_a, a, i, shared, &last, out);
    for (u32 i = edge_b + (last >= 0 ? 1 : 0); i < b->outline.points.count; ++i)
        fn_71002a2dc8(self, &joined_b, b, i, shared, &last, out);
    for (u32 i = 0; i < edge_b; ++i)
        fn_71002a2dc8(self, &joined_b, b, i, shared, &last, out);
    for (u32 i = edge_a + 1; i < a->outline.points.count - 1; ++i)
        fn_71002a2dc8(self, &joined_a, a, i, shared, &last, out);
    fn_71002a2dc8(self, &joined_a, a, a->outline.points.count - 1, shared, &last, out);
    fn_71002a2dc8(self, &joined_a, a, 0, shared, &last, out);

    UnkPolygonNode_l298e08* node = polygons->head;
    while (node) {
        UnkPolygonNode_l298e08* next;
        if (a == node->value) {
            delete a;
            next = polygons->Erase(node);
            a = nullptr;
        } else if (b == node->value) {
            delete b;
            next = polygons->Erase(node);
            b = nullptr;
        } else {
            next = node->next;
        }
        node = next;
    }
}

// Adds the end of an edge to the joined polygon, unless a point is already there, and moves the edge's link and its
// shared edges over to the new edge.
void fn_71002a2dc8(UnkNavGenerator_ovb0229* self, const UnkEdgeRef_l298e08* joined, UnkNavPolygon_l298e08* polygon,
                   u32 edge, UnkSharedEdges_l298e08* shared, s32* last, UnkNavPolygon_l298e08* out) {
    bool added = false;
    CVector2D corner = End_7100298e08(joined->polygon->Edge(edge));
    if (!fn_7100118b1c(reinterpret_cast<const UnkUnit108List_A1_b73*>(out),
                       reinterpret_cast<const UnkUnit108Point_A1_b73*>(&corner), 1.0f)) {
        UnkTilePoint point = {corner.x, corner.y, 0.0f};
        fn_7100118b94(out, reinterpret_cast<UnkVec3_71003e6530*>(&point));
        if (polygon_edges::EdgeCount(reinterpret_cast<const UnkPolygon2D*>(out)) != 0)
            out->links.Add(UnkEdgeRef_l298e08{nullptr, 0});
        added = true;
    }
    if (*last >= 0 && joined->edge != edge) {
        UnkEdgeRef_l298e08* link = joined->polygon->links.Find(edge);
        if (link->polygon) {
            out->links.Set(*last, UnkEdgeRef_l298e08{link->polygon, link->edge});
            link->polygon->links.Set(link->edge, UnkEdgeRef_l298e08{out, static_cast<u32>(*last)});
            for (UnkSharedEdgeNode_l298e08* node = shared->head; node; node = node->next) {
                UnkSharedEdge_l298e08& value = node->value;
                if (value.a == polygon && value.edge_a == edge) {
                    value.a = out;
                    value.edge_a = *last;
                }
                if (value.b == polygon && value.edge_b == edge) {
                    value.b = out;
                    value.edge_b = *last;
                }
            }
        }
    }
    if (added)
        ++*last;
}
