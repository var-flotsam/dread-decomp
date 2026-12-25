#pragma once

// UnkTU356: functions of this translation unit that other files call (tools/tu_map.py unit 356,
// 0x71002810b0-0x710028659c). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/math/CVector.h"
#include "types.h"

struct UnkNavNodeHead;
struct UnkNavSearchState;
struct UnkTU356Node;
struct UnkTU356Search;
struct UnkNavMeshQueryState;
struct UnkObject_0x100;
struct UnkNavSearch;
struct UnkNavStep;
struct UnkNavMeshState_0x5ddf0;
void fn_71002810b0(UnkNavMeshState_0x5ddf0* self);

// What the search functions of the unit read of its query state (0x5ddf0 bytes) and of a search node.

// A side of a mesh cell.
struct UnkNavGoalSide {
    u16 cell;
    u8 side;
};

// A goal on a side: the side and the point on it.
struct UnkNavGoalEntry {
    UnkNavGoalSide side;
    f32 x;
    f32 y;
};
static_assert(sizeof(UnkNavGoalEntry) == 0xc, "UnkNavGoalEntry layout");

// The link a node was reached by (0x100 bytes) and the node itself.
struct UnkNavStep {
    u8 field_0x0;
    u8 from_side;
    s16 from_cell;  // 0x2
    u8 pad_0x4[0x18];
    u8 to_side;  // 0x1c
    u8 pad_0x1d;
    s16 to_cell;  // 0x1e
    f32 x;        // 0x20
    f32 y;        // 0x24
    u8 pad_0x28[0x19];
    bool field_0x41;
    u8 pad_0x42[0xa];
    bool field_0x4c;
    u8 pad_0x4d[0x33];
    UnkNavGoalSide* sides;  // 0x80, the sides the link touches
    u32 side_count;         // 0x88
    u8 pad_0x8c[0x74];
    UnkNavGoalSide position;  // 0x100, the node's own cell and side
    u32 kind;                 // 0x104, 1 inside the cell, 2 on the side
    u32 field_0x108;

    // The cell the link leads to; 0xffff when there is none.
    u16 ToCell() const { return static_cast<u16>(to_cell); }
};
static_assert(__builtin_offsetof(UnkNavStep, sides) == 0x80, "UnkNavStep layout");
static_assert(__builtin_offsetof(UnkNavStep, kind) == 0x104, "UnkNavStep layout");

// Vertex ids of the mesh.
struct UnkNavVertexList {
    u16* data;
    u32 count;
};

// A fixed-capacity array with byte storage right after its count.
template <class T, u32 N>
struct UnkNavFixedArray {
    u32 count;
    u8 storage[N * sizeof(T)];

    T* begin() { return reinterpret_cast<T*>(storage); }
    T* end() { return begin() + count; }
    bool IsFull() const { return count == N; }
    void PushBack(const T& value) {
        new (begin() + count) T(value);
        ++count;
    }
    T& Back() { return *(end() - 1); }
};

// The last test of a step: a function and the context it is called with.
struct UnkNavStepTest {
    typedef bool (*Fn)(void* context, u16 cell, u8 side, const UnkNavStep* parent, const UnkNavStep* link,
                       void* barred, u32 side_flags, u32 side_mode);
    void* context;
    Fn fn;

    bool operator()(u16 cell, u8 side, const UnkNavStep* parent, const UnkNavStep* link, void* barred,
                    u32 side_flags, u32 side_mode) const {
        return fn(context, cell, side, parent, link, barred, side_flags, side_mode);
    }
};

// The cost callback: a function and the context it is called with.
struct UnkNavPathNode;
struct UnkNavPathPoint;
struct UnkNavPathCostFn {
    typedef f32 (*Fn)(f32 distance, void* context, UnkNavPathNode* parent, u16 cell, u8 side,
                      const UnkNavPathPoint* pos, void* unused, void* state);
    void* context;
    Fn fn;

    f32 operator()(f32 distance, void* state, UnkNavPathNode* parent, u16 cell, u8 side, const UnkNavPathPoint* pos,
                   void* unused) const {
        return fn(distance, context, parent, cell, side, pos, unused, state);
    }
};

struct UnkNavMesh;
struct UnkNavSearch {
    UnkNavMesh* mesh;
    UnkNavFixedArray<UnkNavPathNode*, 1200> open;  // 0x8, a binary heap on the estimated total cost
    UnkNavFixedArray<UnkNavStep*, 1200> closed;    // 0x258c
    u8 pad_0x4b10[0x7094 - 0x4b10];
    u32 node_count;                   // 0x7094, the nodes (src/game/navmesh/UnkNavMeshQueryState.cpp)
    u8 node_storage[1200 * 0x128];    // 0x7098
    u32 status;                       // 0x5dc18
    u8 pad_0x5dc1c[0x4];
    u8 field_0x5dc20[0x10];
    UnkNavStepTest step_test;  // 0x5dc30
    UnkNavPathCostFn cost_fn;  // 0x5dc40
    void* link_context;                                                     // 0x5dc50
    bool (*link_test)(void* context, const UnkNavStep* link, u16 cell);     // 0x5dc58
    u8 pad_0x5dc60[0x20];
    u32 cell_flags;  // 0x5dc80
    u8 pad_0x5dc84[0x4];
    u32 side_mode;   // 0x5dc88
    u32 side_flags;  // 0x5dc8c
    u8 pad_0x5dc90[0x10];

    // The goal: a point in a cell, and points on sides that will do as well.
    bool has_goal;              // 0x5dca0
    f32 goal_x;                 // 0x5dca4
    f32 goal_y;                 // 0x5dca8
    u16 goal_cell;              // 0x5dcac
    u32 goal_count;             // 0x5dcb0
    UnkNavGoalEntry goals[16];  // 0x5dcb4
    u32 region_flags;           // 0x5dd74
    u8 pad_0x5dd78[0x8];
    u8 avoided_segment[0x30];    // 0x5dd80
    void* blocked_sides;         // 0x5ddb0
    UnkNavVertexList* vertices;  // 0x5ddb8
    u8 pad_0x5ddc0[0x10];
    bool goal_by_link;  // 0x5ddd0
    u8 pad_0x5ddd1[0x7];

    // The goal the search reached.
    f32 found_x;     // 0x5ddd8
    f32 found_y;     // 0x5dddc
    u16 found_cell;  // 0x5dde0
    u8 found_side;   // 0x5dde2
};
static_assert(__builtin_offsetof(UnkNavSearch, status) == 0x5dc18, "UnkNavSearch layout");
static_assert(__builtin_offsetof(UnkNavSearch, step_test) == 0x5dc30, "UnkNavSearch layout");
static_assert(__builtin_offsetof(UnkNavSearch, cost_fn) == 0x5dc40, "UnkNavSearch layout");
static_assert(__builtin_offsetof(UnkNavSearch, side_mode) == 0x5dc88, "UnkNavSearch layout");
static_assert(__builtin_offsetof(UnkNavSearch, has_goal) == 0x5dca0, "UnkNavSearch layout");
static_assert(__builtin_offsetof(UnkNavSearch, region_flags) == 0x5dd74, "UnkNavSearch layout");
static_assert(__builtin_offsetof(UnkNavSearch, blocked_sides) == 0x5ddb0, "UnkNavSearch layout");
static_assert(__builtin_offsetof(UnkNavSearch, goal_by_link) == 0x5ddd0, "UnkNavSearch layout");
static_assert(__builtin_offsetof(UnkNavSearch, found_x) == 0x5ddd8, "UnkNavSearch layout");

// The query state itself (0x5ddf0 bytes): the search is its base.
struct UnkNavMeshQueryState : UnkNavSearch {};

// The same query state as the reset, the search driver and the path builder of the unit read it.
struct UnkNavPathNode_b0202 {
    u8 data[0x128];
};

struct UnkNavHit_b0202 {
    u16 cell;
    u8 side;
    f32 x;
    f32 y;
};

// The third list and the node array's count after it.
struct UnkNavListNodes_b0202 {
    u32 count;
    u8 storage[0x2580];
    u32 node_count;  // 0x2584
    UnkNavPathNode_b0202 nodes[1200];
};

// The query the state searches for (0x1b8 bytes, built by fn_710028659c).
struct UnkNavQueryPart_b0202 {
    u8 pad_0x0[0x50];
    void* field_0x50;
    u8 pad_0x58[0x18];
    base::math::CVector2D start;  // 0x70
    s16 start_cell;               // 0x78
    u8 start_side;                // 0x7a
    u8 pad_0x7b[0x5];
    bool to_goal;  // 0x80
    u8 pad_0x81[0x3];
    base::math::CVector2D goal;  // 0x84
    u8 pad_0x8c[0xfc];
    void* field_0x188;
    void* field_0x190;
    void* field_0x198;
    u8 pad_0x1a0[0x18];
};
static_assert(__builtin_offsetof(UnkNavQueryPart_b0202, field_0x188) == 0x188, "UnkNavQueryPart_b0202 layout");
static_assert(sizeof(UnkNavQueryPart_b0202) == 0x1b8, "UnkNavQueryPart_b0202 layout");

struct UnkNavQueryState_b0202 {
    UnkNavMesh* mesh;  // 0x0
    u32 open_count;    // 0x8
    u8 open_storage[0x2580];
    u32 second_count;  // 0x258c
    u8 second_storage[0x2580];
    UnkNavListNodes_b0202 third;  // 0x4b10
    u32 status;                   // 0x5dc18
    u8 pad_0x5dc1c[4];
    UnkNavQueryPart_b0202 query;  // 0x5dc20
    base::math::CVector2D found;  // 0x5ddd8, the goal the search reached
    UnkNavHit_b0202 hit;          // 0x5dde0
    u32 field_0x5ddec;
};
static_assert(__builtin_offsetof(UnkNavQueryState_b0202, third) == 0x4b10, "state");
static_assert(__builtin_offsetof(UnkNavQueryState_b0202, status) == 0x5dc18, "state");
static_assert(__builtin_offsetof(UnkNavQueryState_b0202, found) == 0x5ddd8, "state");
static_assert(__builtin_offsetof(UnkNavQueryState_b0202, field_0x5ddec) == 0x5ddec, "state");
static_assert(sizeof(UnkNavQueryState_b0202) == 0x5ddf0, "state");

// A 2D point, copied component by component.
struct UnkPoint_l284cac {
    f32 x, y;

    UnkPoint_l284cac(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkPoint_l284cac(const UnkPoint_l284cac& other) : x(other.x), y(other.y) {}
    UnkPoint_l284cac& operator=(const UnkPoint_l284cac& other) {
        x = other.x;
        y = other.y;
        return *this;
    }
};

// The point of a cell side a node on it stands at.
UnkPoint_l284cac fn_71002860bc(UnkNavMeshQueryState* self, u16 cell, u8 side);
u32 fn_710028340c(UnkNavMeshQueryState* self, u16 cell, u8 side, UnkNavPathNode* parent, const UnkObject_0x100* data);
bool fn_7100283064(UnkNavSearch* self, const UnkNavStep* node);
u32 fn_7100283204(UnkNavSearchState* self, UnkNavNodeHead* node);
u32 fn_71002842e4(UnkTU356Search* self, UnkTU356Node* node);
bool fn_71002847a4(UnkNavMeshQueryState* self, u16 cell, u8 side, UnkNavPathNode* parent, const UnkObject_0x100* data, u32* result);
