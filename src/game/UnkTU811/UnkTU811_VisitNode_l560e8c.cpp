// UnkTU811 (CEmmyAIComponent's unit): offers a neighbour to the path search. A closed one is skipped; an open one
// takes the new cost when it is lower; any other is copied into the pool and pushed on the open heap, unless a
// list is full (state 4) or its owner is blocked. Returns whether the open heap changed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>
#include <math.h>
#include <new>

#include "base/UnkCountedArray.h"
#include "game/UnkTU811.h"
#include "types.h"

struct UnkPathPos_l560e8c {
    f32 x;
    f32 y;
    UnkPathPos_l560e8c(f32 x, f32 y) : x(x), y(y) {}
    UnkPathPos_l560e8c(const UnkPathPos_l560e8c& other) : x(other.x), y(other.y) {}
    f32 Length() const { return sqrtf(x * x + y * y); }
};

static inline UnkPathPos_l560e8c operator-(const UnkPathPos_l560e8c& a, const UnkPathPos_l560e8c& b) {
    return UnkPathPos_l560e8c(a.x - b.x, a.y - b.y);
}

struct UnkPathSettings_l560e8c {
    u8 pad_0x0[0xc4];
    f32 estimate_scale;  // 0xc4
};

struct UnkPathItem_l560e8c {
    u8 pad_0x0[0x10];
    void* owner;  // 0x10
    u8 pad_0x18[0x68 - 0x18];
    UnkPathSettings_l560e8c* settings;  // 0x68
};

struct UnkPathNode_l560e8c;

struct UnkPathNodeVtbl_l560e8c {
    void (*Destroy)(UnkPathNode_l560e8c* self);
    void (*Delete)(UnkPathNode_l560e8c* self);
    UnkPathPos_l560e8c (*GetPos)(const UnkPathNode_l560e8c* self);
};

struct UnkPathNode_l560e8c {
    const UnkPathNodeVtbl_l560e8c* vtable;
    UnkPathItem_l560e8c* item;    // 0x8
    UnkPathNode_l560e8c* parent;  // 0x10
    f32 cost;                     // 0x18
    f32 estimate;                 // 0x1c

    UnkPathNode_l560e8c(const UnkPathNode_l560e8c& other)
        : vtable(reinterpret_cast<const UnkPathNodeVtbl_l560e8c*>(g_unk_7101a48c20 + 2)),
          item(other.item),
          parent(other.parent),
          cost(other.cost),
          estimate(other.estimate) {}
    UnkPathPos_l560e8c GetPos() const { return vtable->GetPos(this); }
};
static_assert(sizeof(UnkPathNode_l560e8c) == 0x20, "UnkPathNode_l560e8c layout");

struct UnkHigherTotal_l560e8c {
    bool operator()(const UnkPathNode_l560e8c* a, const UnkPathNode_l560e8c* b) const {
        return a->cost + a->estimate > b->cost + b->estimate;
    }
};

namespace {
// The order of the open heap: the lowest total comes first.
struct OpenOrder : UnkHigherTotal_l560e8c {};
}  // namespace

typedef base::UnkCountedArray<UnkPathNode_l560e8c*, 100> UnkPathNodeRefs_l560e8c;
typedef base::UnkCountedArray<UnkPathNode_l560e8c, 100> UnkPathNodes_l560e8c;
typedef base::UnkCountedArray<void*, 100> UnkPathOwners_l560e8c;

struct UnkPathSearch_l560e8c {
    UnkPathNodeRefs_l560e8c open;    // 0x0, a heap
    UnkPathNodeRefs_l560e8c closed;  // 0x324
    UnkPathNodes_l560e8c nodes;      // 0x648
    UnkPathNodeRefs_l560e8c path;    // 0x12cc
    s32 state;                       // 0x15f0
    u8 pad_0x15f4[0x1608 - 0x15f4];
    UnkPathNode_l560e8c* start;  // 0x1608
    u8 pad_0x1610[0x1640 - 0x1610];
    UnkPathOwners_l560e8c* blocked;  // 0x1640
};
static_assert(__builtin_offsetof(UnkPathSearch_l560e8c, start) == 0x1608, "UnkPathSearch_l560e8c layout");
static_assert(__builtin_offsetof(UnkPathSearch_l560e8c, blocked) == 0x1640, "UnkPathSearch_l560e8c layout");

// Appends a copy of `node` and returns it.
static inline UnkPathNode_l560e8c* PushNode(UnkPathNodes_l560e8c& nodes, const UnkPathNode_l560e8c& node) {
    new (nodes.end()) UnkPathNode_l560e8c(node);
    ++nodes.count;
    return nodes.end() - 1;
}

bool fn_7100560e8c(UnkPathSearch_l560e8c* self, UnkPathNode_l560e8c* node) {
    if (!node)
        return false;
    for (UnkPathNode_l560e8c* closed : self->closed) {
        if (node->item == closed->item)
            return false;
    }

    const f32 cost = node->cost + 1.0f;
    const f32 estimate = (self->start->GetPos() - node->GetPos()).Length() * node->item->settings->estimate_scale;

    UnkPathNode_l560e8c** found = std::find(self->open.begin(), self->open.end(), node);
    if (found != self->open.end()) {
        UnkPathNode_l560e8c* open = *found;
        if (!(open->cost + open->estimate > cost + estimate))
            return false;
        open->parent = node;
        open->cost = cost;
        open->estimate = estimate;
        std::make_heap(self->open.begin(), self->open.end(), OpenOrder());
        return true;
    }

    const u32 open_count = self->open.count;
    const u32 node_count = self->nodes.count;
    if (open_count == 100 || node_count == 100) {
        self->state = 4;
        return false;
    }
    if (UnkPathOwners_l560e8c* blocked = self->blocked) {
        if (std::find(blocked->begin(), blocked->end(), node->item->owner) != blocked->end())
            return false;
    }

    UnkPathNode_l560e8c* added = PushNode(self->nodes, *node);
    added->cost = cost;
    added->estimate = estimate;
    *self->open.end() = added;
    ++self->open.count;
    std::push_heap(self->open.begin(), self->open.end(), OpenOrder());
    return true;
}
