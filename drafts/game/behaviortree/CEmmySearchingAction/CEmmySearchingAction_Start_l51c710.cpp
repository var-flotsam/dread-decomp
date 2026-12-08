// behaviortree::CEmmySearchingAction's unit: starts a search between two points, resetting its lists
// and node pool, adding the goal and start nodes and pushing the start onto the open heap.
// Names and layouts are placeholders.
#include <algorithm>
#include <math.h>

#include "game/behaviortree/CEmmySearchingAction.h"
#include "types.h"

struct UnkSearchPoint_l51c710 {
    f32 x;
    f32 y;
    u64 id;
};

struct UnkSearchIdList_l51c710 {
    u32 count;
    u64 ids[1];
} __attribute__((packed, aligned(4)));

struct UnkSearchParams_l51c710 {
    u64 field_0x0;
    bool flag;
    u8 pad_0x9[3];
    u32 mode;
    const UnkSearchPoint_l51c710* start;  // 0x10
    const UnkSearchPoint_l51c710* goal;   // 0x18
    const UnkSearchIdList_l51c710* blocked;  // 0x20
};

struct UnkSearchNode_l51c710 {
    void** vtable;
    const UnkSearchPoint_l51c710* point;  // 0x8
    UnkSearchNode_l51c710* parent;        // 0x10
    f32 cost;                             // 0x18
    f32 estimate;                         // 0x1c

    f32 Total() const { return cost + estimate; }
    void Destroy() { reinterpret_cast<void (*)(UnkSearchNode_l51c710*)>(vtable[0])(this); }
};

struct UnkSearchNodeList_l51c710 {
    u32 count;
    UnkSearchNode_l51c710* nodes[100];
} __attribute__((packed, aligned(4)));

struct UnkSearchNodePool_l51c710 {
    u32 count;
    UnkSearchNode_l51c710 nodes[100];

    UnkSearchNode_l51c710* Add() {
        UnkSearchNode_l51c710* node = &nodes[count++];
        node->vtable = g_unk_7101a47fa8 + 2;
        node->point = nullptr;
        node->parent = nullptr;
        node->cost = 3.4028235e38f;
        node->estimate = 3.4028235e38f;
        return node;
    }
    void Clear() {
        for (u64 i = 0; i < count; ++i)
            nodes[i].Destroy();
        count = 0;
    }
} __attribute__((packed, aligned(4)));

struct UnkSearch_l51c710 {
    UnkSearchNodeList_l51c710 open;     // 0x0, a min-heap on the total
    UnkSearchNodeList_l51c710 visited;  // 0x324
    UnkSearchNodePool_l51c710 pool;     // 0x648
    UnkSearchNodeList_l51c710 path;     // 0x12cc
    s32 state;                          // 0x15f0
    u8 pad_0x15f4[0xc];
    UnkSearchNode_l51c710* start;  // 0x1600
    UnkSearchNode_l51c710* goal;   // 0x1608
    f32 length;                    // 0x1610
    f32 dirX;                      // 0x1614
    f32 dirY;                      // 0x1618
    u8 pad_0x161c[4];
    UnkSearchParams_l51c710 params;  // 0x1620
};
static_assert(__builtin_offsetof(UnkSearch_l51c710, params) == 0x1620, "layout");

static inline f32 Distance(const UnkSearchPoint_l51c710* a, const UnkSearchPoint_l51c710* b) {
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;
    return sqrtf(dx * dx + dy * dy);
}

void fn_710051c710(UnkSearch_l51c710* self, const UnkSearchParams_l51c710* params) {
    self->open.count = 0;
    self->visited.count = 0;
    self->pool.Clear();
    self->path.count = 0;
    self->start = nullptr;
    self->goal = nullptr;
    self->length = 0.0f;
    self->dirX = 0.0f;
    self->dirY = 0.0f;
    self->state = 2;
    self->params = *params;

    UnkSearchNode_l51c710* goal = self->pool.Add();
    goal->point = self->params.goal;
    goal->parent = nullptr;
    self->goal = goal;

    UnkSearchNode_l51c710* start = self->pool.Add();
    start->point = self->params.start;
    start->cost = 0.0f;
    start->estimate = Distance(goal->point, start->point);
    self->start = start;

    self->open.nodes[self->open.count++] = start;
    std::push_heap(&self->open.nodes[0], &self->open.nodes[self->open.count],
                   [](UnkSearchNode_l51c710* a, UnkSearchNode_l51c710* b) { return a->Total() > b->Total(); });

    if (params->blocked && params->blocked->count != 0) {
        const UnkSearchIdList_l51c710* blocked = self->params.blocked;
        const u64* end = &blocked->ids[blocked->count];
        if (std::find(&blocked->ids[0], end, self->goal->point->id) != end)
            self->state = 4;
    }

    self->dirX = self->params.start->x - self->params.goal->x;
    self->dirY = self->params.start->y - self->params.goal->y;
    f32 length = sqrtf(self->dirX * self->dirX + self->dirY * self->dirY);
    self->length = length;
    self->dirX /= length;
    self->dirY /= length;
}
