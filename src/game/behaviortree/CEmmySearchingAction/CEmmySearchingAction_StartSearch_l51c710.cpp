// behaviortree::CEmmySearchingAction's unit: starts a path search. Empties the lists of nodes, copies the
// request, makes the nodes of its two ends, pushes the first one on the open heap and stores the direction and
// distance between the ends.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>
#include <cfloat>
#include <math.h>
#include <new>

#include "base/UnkCountedArray.h"
#include "game/behaviortree/CEmmySearchingAction.h"
#include "types.h"

struct UnkPathPos_l51c710 {
    f32 x;
    f32 y;
    UnkPathPos_l51c710(f32 x, f32 y) : x(x), y(y) {}
    UnkPathPos_l51c710(const UnkPathPos_l51c710& other) : x(other.x), y(other.y) {}
    f32 Length() const { return sqrtf(x * x + y * y); }
};

static inline UnkPathPos_l51c710 operator-(const UnkPathPos_l51c710& a, const UnkPathPos_l51c710& b) {
    return UnkPathPos_l51c710(a.x - b.x, a.y - b.y);
}

// What a path runs between: a position and who owns it.
struct UnkPathItem_l51c710 {
    UnkPathPos_l51c710 pos;  // 0x0
    void* owner;             // 0x8

    const UnkPathPos_l51c710& GetPos() const { return pos; }
};

struct UnkPathNode_l51c710;

struct UnkPathNodeVtbl_l51c710 {
    void (*Destroy)(UnkPathNode_l51c710* self);
};

struct UnkPathNode_l51c710 {
    const UnkPathNodeVtbl_l51c710* vtable;
    UnkPathItem_l51c710* item;    // 0x8
    UnkPathNode_l51c710* parent;  // 0x10
    f32 cost;                     // 0x18
    f32 estimate;                 // 0x1c

    UnkPathNode_l51c710()
        : vtable(reinterpret_cast<const UnkPathNodeVtbl_l51c710*>(&g_unk_7101a47fa8[2])),
          item(nullptr),
          parent(nullptr),
          cost(FLT_MAX),
          estimate(FLT_MAX) {}
    void Destroy() { vtable->Destroy(this); }
    const UnkPathPos_l51c710& GetPos() const { return item->pos; }
};
static_assert(sizeof(UnkPathNode_l51c710) == 0x20, "UnkPathNode_l51c710 layout");

struct UnkHigherTotal_l51c710 {
    bool operator()(const UnkPathNode_l51c710* a, const UnkPathNode_l51c710* b) const {
        return a->cost + a->estimate > b->cost + b->estimate;
    }
};

typedef base::UnkCountedArray<UnkPathNode_l51c710*, 100> UnkPathNodeRefs_l51c710;
typedef base::UnkCountedArray<UnkPathNode_l51c710, 100> UnkPathNodes_l51c710;
typedef base::UnkCountedArray<void*, 100> UnkPathOwners_l51c710;

struct UnkPathRequest_l51c710 {
    u64 field_0x0;
    bool flag;                       // 0x8
    u32 mode;                        // 0xc
    UnkPathItem_l51c710* target;     // 0x10
    UnkPathItem_l51c710* origin;     // 0x18
    UnkPathOwners_l51c710* blocked;  // 0x20, the owners a path may not end at
};

struct UnkPathSearch_l51c710 {
    UnkPathNodeRefs_l51c710 open;    // 0x0, a heap
    UnkPathNodeRefs_l51c710 closed;  // 0x324
    UnkPathNodes_l51c710 nodes;      // 0x648
    UnkPathNodeRefs_l51c710 path;    // 0x12cc
    s32 state;                       // 0x15f0
    u8 pad_0x15f4[0x1600 - 0x15f4];
    UnkPathNode_l51c710* current;    // 0x1600
    UnkPathNode_l51c710* start;      // 0x1608
    f32 distance;                    // 0x1610
    f32 dirX;                        // 0x1614
    f32 dirY;                        // 0x1618
    u8 pad_0x161c[4];
    UnkPathRequest_l51c710 request;  // 0x1620
};
static_assert(__builtin_offsetof(UnkPathSearch_l51c710, request) == 0x1620, "UnkPathSearch_l51c710 layout");

// Appends an empty node and returns it.
static inline UnkPathNode_l51c710* AddNode(UnkPathNodes_l51c710& nodes) {
    UnkPathNode_l51c710* node = new (nodes.end()) UnkPathNode_l51c710();
    ++nodes.count;
    return node;
}

void fn_710051c710(UnkPathSearch_l51c710* self, const UnkPathRequest_l51c710* request) {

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

    UnkPathNode_l51c710* start = AddNode(self->nodes);
    start->item = self->request.origin;
    self->start = start;

    UnkPathNode_l51c710* goal = AddNode(self->nodes);
    goal->item = self->request.target;
    goal->cost = 0.0f;
    goal->estimate = (self->start->item->GetPos() - goal->GetPos()).Length();
    self->current = goal;

    *self->open.end() = goal;
    ++self->open.count;
    std::push_heap(self->open.begin(), self->open.end(), UnkHigherTotal_l51c710());

    if (request->blocked && request->blocked->count != 0) {
        UnkPathOwners_l51c710& blocked = *self->request.blocked;
        if (std::find(blocked.begin(), blocked.end(), self->start->item->owner) != blocked.end())
            self->state = 4;
    }

    UnkPathPos_l51c710 dir = self->request.target->GetPos() - self->request.origin->GetPos();
    self->dirX = dir.x;
    self->dirY = dir.y;
    self->distance = dir.Length();
    self->dirX /= self->distance;
    self->dirY /= self->distance;
}
