// Unit 356 (tools/tu_map.py; the navigation-mesh query state, src/game/navmesh/UnkNavMeshQueryState.cpp): starts
// a search: closes the node it starts from and opens the ones next to it, along the side it starts on, or through
// every side of the cell when it starts inside one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>
#include <new>

#include "base/math/CVector.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkNavPathPoint.h"
#include "game/UnkObject_0x100.h"
#include "game/UnkTU356.h"
#include "game/UnkTU358.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

using base::math::CVector2D;

struct UnkNavNodeHead;
struct UnkNavSearchState;
struct UnkSize2f;
struct UnkTU356Node;
struct UnkTU356Search;
struct UnkUnit357Object;

// The search node's functions (its constructor; the cell, side, kind and position; the costs of a step).
void fn_71002871cc(UnkNavPathNode* self);
void fn_7100287298(UnkNavPathNode* self, UnkNavMesh* mesh, u16 cell, u8 side, u32 kind, const UnkNavPathPoint* pos);
void fn_7100286298(UnkNavMeshQueryState* self, UnkNavPathNode* node, const CVector2D* from, const CVector2D* to);

bool fn_71002847a4(UnkNavMeshQueryState* self, u16 cell, u8 side, UnkNavPathNode* parent,
                   const UnkObject_0x100* data, u32* result);
u32 fn_7100283204(UnkNavSearchState* self, UnkNavNodeHead* node);
u32 fn_71002842e4(UnkTU356Search* self, UnkTU356Node* node);
// The point a path crosses a cell side at.
UnkPoint_l284cac fn_71002860bc(UnkNavMeshQueryState* self, u16 cell, u8 side);

struct UnkSize2f {
    f32 x, y;
    UnkSize2f(f32 x, f32 y) : x(x), y(y) {}
    UnkSize2f(const UnkSize2f& o) : x(o.x), y(o.y) {}
};
UnkSize2f fn_7100286a0c(UnkUnit357Object* self, u32 arg);

// A node's payload: copied with fn_71002b58c0, destroyed by the node's destructor.
struct UnkNavNodeData_l283970 {
    alignas(8) u8 data[0x100];

    UnkNavNodeData_l283970() {}
    UnkNavNodeData_l283970(const UnkNavNodeData_l283970& other) {
        fn_71002b58c0(reinterpret_cast<UnkObject_0x100*>(this), reinterpret_cast<const UnkObject_0x100*>(&other));
    }
};

// A search node (UnkNavPathNode), as the pool copies it.
struct UnkNavNode_l283970 {
    UnkNavNodeData_l283970 data;
    u16 cell;
    u8 side;
    u32 kind;
    u32 field_0x108;
    UnkNavPathPoint pos;  // 0x10c
    f32 cost;      // the cost so far
    f32 estimate;  // the estimate to the goal
    f32 field_0x11c;
    UnkNavNode_l283970* parent;  // 0x120

    UnkNavNode_l283970() { fn_71002871cc(Node()); }
    ~UnkNavNode_l283970() { fn_71002872f4(Node()); }

    void Init(UnkNavMesh* mesh, u16 cell, u8 side, u32 kind, const UnkNavPathPoint& pos) {
        fn_7100287298(Node(), mesh, cell, side, kind, &pos);
    }
    f32 Total() const { return cost + estimate; }
    UnkNavPathNode* Node() { return reinterpret_cast<UnkNavPathNode*>(this); }
};
static_assert(sizeof(UnkNavNode_l283970) == 0x128, "layout");

// Where the search starts: a point, the cell it is in and the side it is on (0xff inside the cell).
struct UnkNavStart_l283970 {
    CVector2D point;
    u16 cell;
    u8 side;
};

static inline const UnkNavStart_l283970& StartOf_l283970(const UnkNavMeshQueryState* self) {
    return *reinterpret_cast<const UnkNavStart_l283970*>(self->pad_0x5dc90);
}

static inline CVector2D CopyOf_l283970(const CVector2D& point) {
    return CVector2D{point.x, point.y};
}

static inline UnkNavFixedArray<UnkNavNode_l283970*, 1200>& Open_l283970(UnkNavMeshQueryState* self) {
    return reinterpret_cast<UnkNavFixedArray<UnkNavNode_l283970*, 1200>&>(self->open);
}

static inline UnkNavFixedArray<UnkNavNode_l283970*, 1200>& Closed_l283970(UnkNavMeshQueryState* self) {
    return reinterpret_cast<UnkNavFixedArray<UnkNavNode_l283970*, 1200>&>(self->closed);
}

// The open list's order: a min-heap on the total, ties going to the larger cost so far.
static inline bool IsCostlier_l283970(const UnkNavNode_l283970* a, const UnkNavNode_l283970* b) {
    f32 total_a = a->Total();
    f32 total_b = b->Total();
    return total_a > total_b || (total_a == total_b && a->cost < b->cost);
}

// A side's segment before it is read.
static inline UnkNavMeshSideSegment NoSide_l283970() {
    UnkNavMeshSideSegment segment;
    segment.start.x = 0.0f;
    segment.start.y = 0.0f;
    segment.end.x = 0.0f;
    segment.end.y = 0.0f;
    segment.field_0x10 = -1.0f;
    return segment;
}

// The search's pool of nodes, seen as an array of them.
struct UnkNavNodePool_l283970 {
    u8 pad_0x0[0x7094];
    u32 count;                         // 0x7094
    UnkNavNode_l283970 nodes[1200];  // 0x7098
};
static_assert(__builtin_offsetof(UnkNavNodePool_l283970, nodes) == 0x7098, "layout");

static inline UnkNavNode_l283970* NewNode_l283970(UnkNavMeshQueryState* self) {
    UnkNavNodePool_l283970& pool = reinterpret_cast<UnkNavNodePool_l283970&>(*self);
    {
        const UnkNavNode_l283970 node;
        new (pool.nodes + pool.count) UnkNavNode_l283970(node);
        ++pool.count;
    }
    return pool.nodes + pool.count - 1;
}

// Opens a node reached from the start.
static inline void OpenNext_l283970(UnkNavMeshQueryState* self, UnkNavNode_l283970* node, UnkNavNode_l283970* parent) {
    node->parent = parent;
    UnkNavPathPoint from(reinterpret_cast<const UnkNavPathPoint&>(StartOf_l283970(self).point));
    fn_7100286298(self, node->Node(), reinterpret_cast<const CVector2D*>(&from),
                  reinterpret_cast<const CVector2D*>(&node->pos));
    Open_l283970(self).PushBack(node);
    std::push_heap(Open_l283970(self).begin(), Open_l283970(self).end(), IsCostlier_l283970);
}

void fn_7100283970(UnkNavMeshQueryState* self) {
    UnkNavMesh* mesh = self->mesh;
    if (!mesh)
        return;
    const UnkNavStart_l283970& start = StartOf_l283970(self);
    UnkUnit357Object* sizer = reinterpret_cast<UnkUnit357Object*>(self->field_0x5dc20);
    if (start.side != 0xff) {
        UnkNavNode_l283970* node = NewNode_l283970(self);
        node->Init(self->mesh, start.cell, start.side, 2, UnkNavPathPoint(reinterpret_cast<const UnkNavPathPoint&>(start.point)));
        {
            CVector2D from = CopyOf_l283970(start.point);
            CVector2D to = CopyOf_l283970(start.point);
            fn_7100286298(self, node->Node(), &from, &to);
        }
        Closed_l283970(self).PushBack(node);

        UnkSize2f size = fn_7100286a0c(sizer, node->field_0x108);
        UnkNavMeshCell* cell = fn_710027a328(mesh, start.cell);
        UnkNavMeshSideSegment segment = NoSide_l283970();
        {
            u8 side = start.side;
            fn_71002afea8(cell, &side, &segment);
        }

        // The next side each way round.
        u16 next_cell = 0xffff;
        u8 next_side = 0xff;
        fn_710027c460(mesh, start.cell, start.side, true, reinterpret_cast<const CVector2D*>(&size), self->cell_flags,
                      &next_cell, &next_side);
        if (u32 result = 0; fn_71002847a4(self, next_cell, next_side, node->Node(), nullptr, &result)) {
            UnkNavNode_l283970* next = NewNode_l283970(self);
            next->Init(self->mesh, next_cell, next_side, 2, reinterpret_cast<const UnkNavPathPoint&>(segment.end));
            OpenNext_l283970(self, next, node);
        }
        u16 previous_cell = 0xffff;
        u8 previous_side = 0xff;
        fn_710027c460(mesh, start.cell, start.side, false, reinterpret_cast<const CVector2D*>(&size), self->cell_flags,
                      &previous_cell, &previous_side);
        if (u32 result = 0; fn_71002847a4(self, previous_cell, previous_side, node->Node(), nullptr, &result)) {
            UnkNavNode_l283970* next = NewNode_l283970(self);
            next->Init(self->mesh, previous_cell, previous_side, 2, reinterpret_cast<const UnkNavPathPoint&>(segment.start));
            OpenNext_l283970(self, next, node);
        }
        fn_7100283204(reinterpret_cast<UnkNavSearchState*>(self), reinterpret_cast<UnkNavNodeHead*>(node));
        fn_71002842e4(reinterpret_cast<UnkTU356Search*>(self), reinterpret_cast<UnkTU356Node*>(node));
    } else {
        UnkNavNode_l283970* node = NewNode_l283970(self);
        node->Init(self->mesh, start.cell, 0xff, 1, UnkNavPathPoint(reinterpret_cast<const UnkNavPathPoint&>(start.point)));
        {
            CVector2D from = CopyOf_l283970(start.point);
            CVector2D to = CopyOf_l283970(start.point);
            fn_7100286298(self, node->Node(), &from, &to);
        }
        Closed_l283970(self).PushBack(node);

        UnkNavMeshCell* cell = fn_710027a328(mesh, start.cell);
        for (u8 side = 0; side < cell->field_0x10; ++side) {
            UnkNavMeshEdge* edge = fn_71002afbe4(cell, &side);
            if (!fn_71002afcd8(cell, edge, self->cell_flags))
                continue;
            if (u32 result = 0; fn_71002847a4(self, edge->field_0x2, edge->pad_0x4[0], node->Node(), nullptr, &result)) {
                // The side's ends go unused.
                UnkNavMeshSidePair ends = fn_71002afe60(cell, &side);
                CNavMesh_GetVertex(mesh, ends.a);
                CNavMesh_GetVertex(mesh, ends.b);
                UnkNavNode_l283970* next = NewNode_l283970(self);
                next->Init(self->mesh, edge->field_0x2, edge->pad_0x4[0], 1,
                           reinterpret_cast<const UnkNavPathPoint&>(
                               static_cast<const UnkPoint_l284cac&>(
                                   fn_71002860bc(self, edge->field_0x2, edge->pad_0x4[0]))));
                OpenNext_l283970(self, next, node);
            }
        }
        fn_7100283204(reinterpret_cast<UnkNavSearchState*>(self), reinterpret_cast<UnkNavNodeHead*>(node));
    }
}
