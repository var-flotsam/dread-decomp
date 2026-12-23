// UnkTU365 (navmesh::CNavMeshGenerator): sorts the end points of a polygon's edges and records
// every pair of them that the pair test accepts. Names and layouts are placeholders.
#include "types.h"
#include "base/global/CRntVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkTilePoint.h"

// A polygon: its points, and whether its last point joins its first.
struct UnkPolygon_l2a3088 {
    UnkTilePoint* points;  // 0x0
    u32 count;             // 0x8
    u8 pad_0xc[0x20];
    u8 closed;  // 0x2c

    // An open polygon has one edge fewer than it has points.
    u32 EdgeCount() const { return count - (closed == 0 && count != 0); }
};

// An edge end point in the sorted list.
struct UnkEdgeNode_l2a3088 {
    base::math::CVector2D pos;     // 0x0
    UnkPolygon_l2a3088* polygon;   // 0x8
    u32 index;                     // 0x10
    u32 kind;                      // 0x14
    UnkEdgeNode_l2a3088* next;     // 0x18
    UnkEdgeNode_l2a3088* prev;     // 0x20
};

// A pair of edges the test accepted.
struct UnkEdgePair_l2a3088 {
    UnkPolygon_l2a3088* polygon_a;  // 0x0
    u32 index_a;                    // 0x8
    UnkPolygon_l2a3088* polygon_b;  // 0x10
    u32 index_b;                    // 0x18
    u32 field_0x1c;
    u32 field_0x20;
    u32 field_0x24;
    u32 field_0x28;
    UnkEdgePair_l2a3088* next;  // 0x30
};

struct UnkEdgePairList_l2a3088 {
    u8 pad_0x0[8];
    u32 count;                     // 0x8
    UnkEdgePair_l2a3088* head;     // 0x10
    UnkEdgePair_l2a3088* tail;     // 0x18
    base::IAllocator* allocator;   // 0x20
    u32 flags;                     // 0x28

    void Add(UnkPolygon_l2a3088* polygon_a, u32 index_a, UnkPolygon_l2a3088* polygon_b, u32 index_b) {
        UnkEdgePair_l2a3088* pair =
            static_cast<UnkEdgePair_l2a3088*>(allocator->Allocate(sizeof(UnkEdgePair_l2a3088), 8, flags));
        if (!pair)
            return;
        pair->polygon_a = polygon_a;
        pair->index_a = index_a;
        pair->polygon_b = polygon_b;
        pair->index_b = index_b;
        pair->next = nullptr;
        pair->field_0x1c = 0;
        pair->field_0x20 = 0;
        pair->field_0x24 = 0;
        pair->field_0x28 = 0;
        if (count == 0) {
            head = pair;
            tail = pair;
            count = 1;
        } else {
            tail->next = pair;
            pair->next = nullptr;
            tail = pair;
            ++count;
        }
    }
};

struct UnkShape_l2a3088 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 vf_0x18();
};

struct UnkOwner_l2a3088 {
    u8 pad_0x0[0x158];
    UnkShape_l2a3088* field_0x158;
};

bool fn_71002a33e4(void* self, UnkEdgeNode_l2a3088* a, UnkEdgeNode_l2a3088* b, UnkShape_l2a3088* shape, bool flag,
                   UnkEdgePairList_l2a3088* out);

namespace {

// The sorted end points, a doubly linked list that owns its nodes.
struct UnkEdgeNodeList_l2a3088 {
    UnkEdgeNode_l2a3088* tail;
    UnkEdgeNode_l2a3088* head;
    u32 count;
    base::IAllocator* allocator;

    UnkEdgeNodeList_l2a3088() : tail(nullptr), head(nullptr), count(0), allocator(GetDefaultAllocator()) {}

    ~UnkEdgeNodeList_l2a3088() {
        for (UnkEdgeNode_l2a3088* node = head; node;) {
            UnkEdgeNode_l2a3088* next = node->next;
            allocator->Free(node);
            node = next;
        }
    }

    UnkEdgeNode_l2a3088* NewNode(const base::math::CVector2D& pos, UnkPolygon_l2a3088* polygon, u32 index) {
        UnkEdgeNode_l2a3088* node =
            static_cast<UnkEdgeNode_l2a3088*>(allocator->Allocate(sizeof(UnkEdgeNode_l2a3088), 8, 0x10));
        if (node) {
            node->pos = pos;
            node->polygon = polygon;
            node->index = index;
            node->kind = 4;
            node->next = nullptr;
            node->prev = nullptr;
        }
        return node;
    }

    void PushBack(const base::math::CVector2D& pos, UnkPolygon_l2a3088* polygon, u32 index) {
        UnkEdgeNode_l2a3088* node = NewNode(pos, polygon, index);
        if (!node)
            return;
        if (count == 0) {
            head = node;
            tail = node;
            count = 1;
        } else {
            tail->next = node;
            node->prev = tail;
            tail = node;
            ++count;
        }
    }

    void InsertBefore(UnkEdgeNode_l2a3088* at, const base::math::CVector2D& pos, UnkPolygon_l2a3088* polygon,
                      u32 index) {
        UnkEdgeNode_l2a3088* node = NewNode(pos, polygon, index);
        if (!node)
            return;
        UnkEdgeNode_l2a3088* prev = at->prev;
        at->prev = node;
        node->next = at;
        node->prev = prev;
        if (prev)
            prev->next = node;
        else
            head = node;
        ++count;
    }

    // Higher points first; points within 0.1 of a node's height go by x.
    static bool GoesBefore(const base::math::CVector2D& pos, const UnkEdgeNode_l2a3088* node) {
        if (node->pos.y + 0.1f >= pos.y && node->pos.y - 0.1f <= pos.y)
            return node->pos.x > pos.x;
        return node->pos.y < pos.y;
    }

    void Insert(const base::math::CVector2D& pos, UnkPolygon_l2a3088* polygon, u32 index) {
        if (count == 0) {
            PushBack(pos, polygon, index);
            return;
        }
        for (UnkEdgeNode_l2a3088* at = head; at; at = at->next) {
            if (GoesBefore(pos, at)) {
                InsertBefore(at, pos, polygon, index);
                return;
            }
        }
        PushBack(pos, polygon, index);
    }
};

}  // namespace

void fn_71002a3088(void* self, UnkPolygon_l2a3088* polygon, UnkOwner_l2a3088* owner, UnkEdgePairList_l2a3088* out) {
    UnkShape_l2a3088* shape = owner->field_0x158;
    if (!shape || shape->vf_0x18() != 0x10)
        return;

    UnkEdgeNodeList_l2a3088 list;
    for (u64 i = 0; i < polygon->EdgeCount(); ++i) {
        const UnkTilePoint& from = polygon->points[i];
        const UnkTilePoint& to = i == polygon->count - 1 ? polygon->points[0] : (&from)[1];
        UnkSegment2D edge(reinterpret_cast<const base::math::CVector2D&>(from),
                          reinterpret_cast<const base::math::CVector2D&>(to));
        list.Insert(edge.end, polygon, i);
    }

    for (UnkEdgeNode_l2a3088* a = list.head; a; a = a->next) {
        for (UnkEdgeNode_l2a3088* b = a->prev; b; b = b->prev) {
            if (fn_71002a33e4(self, a, b, shape, true, out))
                out->Add(a->polygon, a->index, b->polygon, b->index);
        }
    }
}
