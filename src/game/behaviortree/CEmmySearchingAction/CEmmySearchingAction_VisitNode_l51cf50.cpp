// behaviortree::CEmmySearchingAction's unit: offers a neighbour to the path search. A closed one is skipped; an
// open one takes the new cost when it is lower; any other is copied into the pool and pushed on the open heap, unless a
// list is full (state 4) or its owner is blocked. Returns whether the open heap changed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>
#include <math.h>
#include <new>

#include "base/UnkCountedArray.h"
#include "game/behaviortree/CEmmySearchingAction.h"
#include "types.h"

struct UnkPathPos_l51cf50 {
    f32 x;
    f32 y;
    UnkPathPos_l51cf50(f32 x, f32 y) : x(x), y(y) {}
    UnkPathPos_l51cf50(const UnkPathPos_l51cf50& other) : x(other.x), y(other.y) {}
    f32 Length() const { return sqrtf(x * x + y * y); }
};

static inline UnkPathPos_l51cf50 operator-(const UnkPathPos_l51cf50& a, const UnkPathPos_l51cf50& b) {
    return UnkPathPos_l51cf50(a.x - b.x, a.y - b.y);
}

struct UnkPathItem_l51cf50 {
    UnkPathPos_l51cf50 pos;  // 0x0
    void* owner;             // 0x8
};

f32 fn_7100ad0374(char* p0);  // The item's estimate scale.

struct UnkPathNode_l51cf50;

struct UnkPathNodeVtbl_l51cf50 {
    void (*Destroy)(UnkPathNode_l51cf50* self);
    void (*Delete)(UnkPathNode_l51cf50* self);
    UnkPathPos_l51cf50 (*GetPos)(const UnkPathNode_l51cf50* self);
};

struct UnkPathNode_l51cf50 {
    const UnkPathNodeVtbl_l51cf50* vtable;
    UnkPathItem_l51cf50* item;    // 0x8
    UnkPathNode_l51cf50* parent;  // 0x10
    f32 cost;                     // 0x18
    f32 estimate;                 // 0x1c

    UnkPathNode_l51cf50(const UnkPathNode_l51cf50& other)
        : vtable(reinterpret_cast<const UnkPathNodeVtbl_l51cf50*>(&g_unk_7101a47fa8[2])),
          item(other.item),
          parent(other.parent),
          cost(other.cost),
          estimate(other.estimate) {}
    UnkPathPos_l51cf50 GetPos() const { return vtable->GetPos(this); }
};
static_assert(sizeof(UnkPathNode_l51cf50) == 0x20, "UnkPathNode_l51cf50 layout");

struct UnkHigherTotal_l51cf50 {
    bool operator()(const UnkPathNode_l51cf50* a, const UnkPathNode_l51cf50* b) const {
        return a->cost + a->estimate > b->cost + b->estimate;
    }
};

namespace {
// The order of the open heap: the lowest total comes first.
struct OpenOrder_l51cf50 : UnkHigherTotal_l51cf50 {};
}  // namespace

typedef base::UnkCountedArray<UnkPathNode_l51cf50*, 100> UnkPathNodeRefs_l51cf50;
typedef base::UnkCountedArray<UnkPathNode_l51cf50, 100> UnkPathNodes_l51cf50;
typedef base::UnkCountedArray<void*, 100> UnkPathOwners_l51cf50;

struct UnkPathSearch_l51cf50 {
    UnkPathNodeRefs_l51cf50 open;    // 0x0, a heap
    UnkPathNodeRefs_l51cf50 closed;  // 0x324
    UnkPathNodes_l51cf50 nodes;      // 0x648
    UnkPathNodeRefs_l51cf50 path;    // 0x12cc
    s32 state;                       // 0x15f0
    u8 pad_0x15f4[0x1608 - 0x15f4];
    UnkPathNode_l51cf50* start;  // 0x1608
    u8 pad_0x1610[0x1640 - 0x1610];
    UnkPathOwners_l51cf50* blocked;  // 0x1640
};
static_assert(__builtin_offsetof(UnkPathSearch_l51cf50, start) == 0x1608, "UnkPathSearch_l51cf50 layout");
static_assert(__builtin_offsetof(UnkPathSearch_l51cf50, blocked) == 0x1640, "UnkPathSearch_l51cf50 layout");

// Appends a copy of `node` and returns it.
static inline UnkPathNode_l51cf50* PushNode(UnkPathNodes_l51cf50& nodes, const UnkPathNode_l51cf50& node) {
    new (nodes.end()) UnkPathNode_l51cf50(node);
    ++nodes.count;
    return nodes.end() - 1;
}

bool fn_710051cf50(UnkPathSearch_l51cf50* self, UnkPathNode_l51cf50* node) {
    if (!node)
        return false;
    for (UnkPathNode_l51cf50* closed : self->closed) {
        if (node->item == closed->item)
            return false;
    }

    const f32 cost = node->cost + 1.0f;
    const f32 estimate = (self->start->GetPos() - node->GetPos()).Length() * fn_7100ad0374(reinterpret_cast<char*>(node->item));

    UnkPathNode_l51cf50** found = std::find(self->open.begin(), self->open.end(), node);
    if (found != self->open.end()) {
        UnkPathNode_l51cf50* open = *found;
        if (!(open->cost + open->estimate > cost + estimate))
            return false;
        open->parent = node;
        open->cost = cost;
        open->estimate = estimate;
        std::make_heap(self->open.begin(), self->open.end(), OpenOrder_l51cf50());
        return true;
    }

    const u32 open_count = self->open.count;
    const u32 node_count = self->nodes.count;
    if (open_count == 100 || node_count == 100) {
        self->state = 4;
        return false;
    }
    if (UnkPathOwners_l51cf50* blocked = self->blocked) {
        if (std::find(blocked->begin(), blocked->end(), node->item->owner) != blocked->end())
            return false;
    }

    UnkPathNode_l51cf50* added = PushNode(self->nodes, *node);
    added->cost = cost;
    added->estimate = estimate;
    *self->open.end() = added;
    ++self->open.count;
    std::push_heap(self->open.begin(), self->open.end(), OpenOrder_l51cf50());
    return true;
}
