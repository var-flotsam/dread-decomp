// behaviortree::CEmmySearchingAction's unit: opens a neighbour of the search's current node, or lowers
// the costs of the open node it already is; false when it is skipped. Names and layouts are placeholders.
#include <algorithm>
#include <math.h>
#include <new>

#include "game/behaviortree/CEmmySearchingAction.h"
#include "types.h"

struct UnkSearch_b0068;
struct UnkSearchNode_b0068;

f32 fn_7100ad0374(char* p0);

struct UnkSearchItem_l51cf50 {
    u8 pad_0x0[8];
    u64 id;  // 0x8
};

// A node's position on the map (returned in memory: its copy constructor is user-provided).
struct UnkSearchPos_l51cf50 {
    f32 x;
    f32 y;
    UnkSearchPos_l51cf50(const UnkSearchPos_l51cf50& other) : x(other.x), y(other.y) {}
};

struct UnkSearchNode_l51cf50 {
    void** vtable;
    UnkSearchItem_l51cf50* item;     // 0x8
    UnkSearchNode_l51cf50* parent;  // 0x10
    f32 cost;                        // 0x18
    f32 estimate;                    // 0x1c

    // A copy is a node of the pool's own class.
    UnkSearchNode_l51cf50(const UnkSearchNode_l51cf50& other)
        : vtable(g_unk_7101a47fa8 + 2), item(other.item), parent(other.parent), cost(other.cost),
          estimate(other.estimate) {}

    f32 Total() const { return cost + estimate; }
    UnkSearchPos_l51cf50 Position() {
        return reinterpret_cast<UnkSearchPos_l51cf50 (*)(UnkSearchNode_l51cf50*)>(vtable[2])(this);
    }
};

// The neighbour nodes fn_710051cdd8 collects, linked through next.
struct UnkSearchListNode_l51cf50 : UnkSearchNode_l51cf50 {
    UnkSearchListNode_l51cf50* next;  // 0x20
};

template <typename T, u32 N>
struct UnkSearchArray_l51cf50 {
    u32 count;
    u8 storage[N * sizeof(T)];

    T* begin() { return reinterpret_cast<T*>(storage); }
    T* end() { return begin() + count; }
    T& Back() { return *(end() - 1); }
    bool IsFull() const { return count == N; }
    void PushBack(const T& value) {
        new (end()) T(value);
        ++count;
    }
};

struct UnkSearchIdList_l51cf50 {
    u32 count;
    u8 storage[8];

    const u64* begin() const { return reinterpret_cast<const u64*>(storage); }
    const u64* end() const { return begin() + count; }
};

struct UnkSearch_l51cf50 {
    UnkSearchArray_l51cf50<UnkSearchNode_l51cf50*, 100> open;     // 0x0, a min-heap on the total
    UnkSearchArray_l51cf50<UnkSearchNode_l51cf50*, 100> visited;  // 0x324
    UnkSearchArray_l51cf50<UnkSearchNode_l51cf50, 100> pool;      // 0x648
    UnkSearchArray_l51cf50<UnkSearchNode_l51cf50*, 100> path;     // 0x12cc
    s32 state;                                                    // 0x15f0
    u8 pad_0x15f4[0xc];
    UnkSearchNode_l51cf50* start;  // 0x1600
    UnkSearchNode_l51cf50* goal;   // 0x1608
    u8 pad_0x1610[0x30];
    const UnkSearchIdList_l51cf50* blocked;  // 0x1640
};
static_assert(__builtin_offsetof(UnkSearch_l51cf50, state) == 0x15f0, "layout");
static_assert(__builtin_offsetof(UnkSearch_l51cf50, blocked) == 0x1640, "layout");

static inline f32 Distance2D(const UnkSearchPos_l51cf50& a, const UnkSearchPos_l51cf50& b) {
    f32 dx = a.x - b.x;
    f32 dy = a.y - b.y;
    return sqrtf(dx * dx + dy * dy);
}

bool fn_710051cf50(UnkSearch_b0068* search, UnkSearchNode_b0068* candidate) {
    if (!candidate)
        return false;
    UnkSearch_l51cf50* self = reinterpret_cast<UnkSearch_l51cf50*>(search);
    UnkSearchListNode_l51cf50* node = reinterpret_cast<UnkSearchListNode_l51cf50*>(candidate);

    for (UnkSearchNode_l51cf50* visited : self->visited) {
        if (node->item == visited->item)
            return false;
    }

    f32 cost = node->cost + 1.0f;
    UnkSearchPos_l51cf50 goalPos = self->goal->Position();
    UnkSearchPos_l51cf50 pos = node->Position();
    f32 estimate = Distance2D(goalPos, pos) * fn_7100ad0374(reinterpret_cast<char*>(node->item));

    auto greater = [](UnkSearchNode_l51cf50* a, UnkSearchNode_l51cf50* b) { return a->Total() > b->Total(); };
    UnkSearchNode_l51cf50** openBegin = self->open.begin();
    u32 openCount = self->open.count;
    UnkSearchNode_l51cf50** openEnd = openBegin + openCount;
    UnkSearchNode_l51cf50** found = std::find(openBegin, openEnd, node);
    if (found != openEnd) {
        UnkSearchNode_l51cf50* open = *found;
        if (!(open->Total() > cost + estimate))
            return false;
        open->parent = node;
        open->cost = cost;
        open->estimate = estimate;
        std::make_heap(self->open.begin(), self->open.end(), greater);
        return true;
    }

    if (openCount == 100 || self->pool.IsFull()) {
        self->state = 4;
        return false;
    }
    if (const UnkSearchIdList_l51cf50* blocked = self->blocked) {
        if (std::find(blocked->begin(), blocked->end(), node->item->id) != blocked->end())
            return false;
    }

    self->pool.PushBack(*node);
    UnkSearchNode_l51cf50* added = &self->pool.Back();
    added->cost = cost;
    added->estimate = estimate;
    *openEnd = added;
    self->open.count = openCount + 1;
    std::push_heap(openBegin, openEnd + 1, greater);
    return true;
}
