// UnkTU811 (CEmmyAIComponent's unit): starts a path search. Empties the lists of nodes, copies the request,
// makes the nodes of its two ends, pushes the first one on the open heap and stores the direction and distance
// between the ends.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>
#include <cfloat>
#include <math.h>
#include <new>

#include "base/UnkCountedArray.h"
#include "game/UnkTU811.h"
#include "types.h"

struct UnkPathPos_l560600 {
    f32 x;
    f32 y;
    UnkPathPos_l560600(f32 x, f32 y) : x(x), y(y) {}
    UnkPathPos_l560600(const UnkPathPos_l560600& other) : x(other.x), y(other.y) {}
    f32 Length() const { return sqrtf(x * x + y * y); }
};

static inline UnkPathPos_l560600 operator-(const UnkPathPos_l560600& a, const UnkPathPos_l560600& b) {
    return UnkPathPos_l560600(a.x - b.x, a.y - b.y);
}

struct UnkPathItem_l560600 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual UnkPathPos_l560600 GetPos() const;
    u8 pad_0x8[8];
    void* owner;  // 0x10
};

struct UnkPathNode_l560600;

struct UnkPathNodeVtbl_l560600 {
    void (*Destroy)(UnkPathNode_l560600* self);
    void (*Delete)(UnkPathNode_l560600* self);
    UnkPathPos_l560600 (*GetPos)(const UnkPathNode_l560600* self);
};

struct UnkPathNode_l560600 {
    const UnkPathNodeVtbl_l560600* vtable;
    UnkPathItem_l560600* item;    // 0x8
    UnkPathNode_l560600* parent;  // 0x10
    f32 cost;                     // 0x18
    f32 estimate;                 // 0x1c

    UnkPathNode_l560600()
        : vtable(reinterpret_cast<const UnkPathNodeVtbl_l560600*>(g_unk_7101a48c20 + 2)),
          item(nullptr),
          parent(nullptr),
          cost(FLT_MAX),
          estimate(FLT_MAX) {}
    void Destroy() { vtable->Destroy(this); }
    UnkPathPos_l560600 GetPos() const { return vtable->GetPos(this); }
};
static_assert(sizeof(UnkPathNode_l560600) == 0x20, "UnkPathNode_l560600 layout");

struct UnkHigherTotal_l560600 {
    bool operator()(const UnkPathNode_l560600* a, const UnkPathNode_l560600* b) const {
        return a->cost + a->estimate > b->cost + b->estimate;
    }
};

typedef base::UnkCountedArray<UnkPathNode_l560600*, 100> UnkPathNodeRefs_l560600;
typedef base::UnkCountedArray<UnkPathNode_l560600, 100> UnkPathNodes_l560600;
typedef base::UnkCountedArray<void*, 100> UnkPathOwners_l560600;

struct UnkPathRequest_l560600 {
    u64 field_0x0;
    bool flag;                       // 0x8
    u32 mode;                        // 0xc
    UnkPathItem_l560600* target;     // 0x10
    UnkPathItem_l560600* origin;     // 0x18
    UnkPathOwners_l560600* blocked;  // 0x20, the owners a path may not end at
};

struct UnkPathSearch_l560600 {
    UnkPathNodeRefs_l560600 open;    // 0x0, a heap
    UnkPathNodeRefs_l560600 closed;  // 0x324
    UnkPathNodes_l560600 nodes;      // 0x648
    UnkPathNodeRefs_l560600 path;    // 0x12cc
    s32 state;                       // 0x15f0
    u8 pad_0x15f4[0x1600 - 0x15f4];
    UnkPathNode_l560600* current;    // 0x1600
    UnkPathNode_l560600* start;      // 0x1608
    f32 distance;                    // 0x1610
    f32 dirX;                        // 0x1614
    f32 dirY;                        // 0x1618
    u8 pad_0x161c[4];
    UnkPathRequest_l560600 request;  // 0x1620
};
static_assert(__builtin_offsetof(UnkPathSearch_l560600, request) == 0x1620, "UnkPathSearch_l560600 layout");

// Appends an empty node and returns it.
static inline UnkPathNode_l560600* AddNode(UnkPathNodes_l560600& nodes) {
    UnkPathNode_l560600* node = new (nodes.end()) UnkPathNode_l560600();
    ++nodes.count;
    return node;
}

void fn_7100560600(UnkPathSearch_l560600* self, const UnkPathRequest_l560600* request) {
    self->open.count = 0;
    self->closed.count = 0;
    for (u32 i = 0; i < self->nodes.count; ++i)
        self->nodes.begin()[i].Destroy();
    self->nodes.count = 0;
    self->path.count = 0;
    self->current = nullptr;
    self->start = nullptr;
    self->distance = 0.0f;
    self->dirX = 0.0f;
    self->dirY = 0.0f;
    self->state = 2;
    self->request = *request;

    UnkPathNode_l560600* start = AddNode(self->nodes);
    start->item = self->request.origin;
    self->start = start;

    UnkPathNode_l560600* goal = AddNode(self->nodes);
    goal->item = self->request.target;
    goal->cost = 0.0f;
    goal->estimate = (self->start->item->GetPos() - goal->GetPos()).Length();
    self->current = goal;

    *self->open.end() = goal;
    ++self->open.count;
    std::push_heap(self->open.begin(), self->open.end(), UnkHigherTotal_l560600());

    if (request->blocked && request->blocked->count != 0) {
        UnkPathOwners_l560600& blocked = *self->request.blocked;
        if (std::find(blocked.begin(), blocked.end(), self->start->item->owner) != blocked.end())
            self->state = 4;
    }

    UnkPathPos_l560600 dir = self->request.target->GetPos() - self->request.origin->GetPos();
    self->dirX = dir.x;
    self->dirY = dir.y;
    self->distance = dir.Length();
    self->dirX /= self->distance;
    self->dirY /= self->distance;
}
