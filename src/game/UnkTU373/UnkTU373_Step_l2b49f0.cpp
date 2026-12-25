// Unit 373 (tools/tu_map.py): one step of the A* search over navigation cells that fn_71002b497c runs: opens the
// start cell, or closes the best open one and opens or updates its neighbours. Returns whether any cell is left
// to look at.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>
#include <cmath>

#include "base/UnkCountedArray.h"
#include "game/UnkTU372.h"
#include "game/UnkTU374.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

struct UnkReachCell_l2b49f0;

// A link to a neighbour cell; its keys are copied by fn_710027e258.
struct UnkReachLink_l2b49f0 {
    UnkReachCell_l2b49f0* cell;
    u8 keys[0x28];  // 0x8
    u32 field_0x30;
    u32 field_0x34;
    u32 field_0x38;

    UnkReachLink_l2b49f0(const UnkReachLink_l2b49f0& other) : cell(other.cell) {
        fn_710027e258(keys, other.keys);
        field_0x30 = other.field_0x30;
        field_0x34 = other.field_0x34;
        field_0x38 = other.field_0x38;
    }
    ~UnkReachLink_l2b49f0() { fn_71002b52a4(reinterpret_cast<UnkNavLoadLink*>(this)); }
};
static_assert(sizeof(UnkReachLink_l2b49f0) == 0x40, "UnkReachLink_l2b49f0 layout");

struct UnkReachCell_l2b49f0 {
    u8 pad_0x0[0xf0];
    UnkReachLink_l2b49f0* links;  // 0xf0
    u32 link_count;               // 0xf8
    u8 pad_0xfc[0x118 - 0xfc];
    f32 x;            // 0x118
    f32 y;            // 0x11c
    u32 field_0x120;  // flags that both ends of a link may have to share

    const UnkReachLink_l2b49f0* begin() const { return links; }
    const UnkReachLink_l2b49f0* end() const { return links + link_count; }

    f32 DistanceTo(const UnkReachCell_l2b49f0* other) const {
        const f32 dx = x - other->x;
        const f32 dy = y - other->y;
        return std::sqrt(dx * dx + dy * dy);
    }
};
static_assert(__builtin_offsetof(UnkReachCell_l2b49f0, x) == 0x118, "UnkReachCell_l2b49f0 layout");

// What a node is ordered by: the way walked to it and the estimated way left.
struct UnkReachScore_l2b49f0 {
    f32 cost;
    f32 estimate;

    f32 Total() const { return cost + estimate; }
};

static inline UnkReachScore_l2b49f0 MakeScore_71002b49f0(f32 cost, f32 estimate) {
    UnkReachScore_l2b49f0 score;
    score.cost = cost;
    score.estimate = estimate;
    return score;
}

struct UnkReachNode_l2b49f0 {
    UnkReachCell_l2b49f0* cell;
    UnkReachNode_l2b49f0* parent;  // 0x8
    UnkReachScore_l2b49f0 score;   // 0x10
};

// Whether `a` comes after `b`: it costs more in all or, on a tie, it is the one nearer the start.
static inline bool ComesAfter_l2b49f0(const UnkReachNode_l2b49f0* a, const UnkReachNode_l2b49f0* b) {
    const f32 total_a = a->score.Total();
    const f32 total_b = b->score.Total();
    return total_a > total_b || (total_a == total_b && a->score.cost < b->score.cost);
}

typedef base::UnkCountedArray<UnkReachNode_l2b49f0*, 512> UnkReachNodeRefs_l2b49f0;
typedef base::UnkCountedArray<UnkReachNode_l2b49f0, 512> UnkReachNodes_l2b49f0;

struct UnkReachSearch_l2b49f0 {
    void** vtable;
    UnkReachCell_l2b49f0* from;       // 0x8
    UnkReachCell_l2b49f0* to;         // 0x10
    u32 flags;                        // 0x18
    u32 shared;                       // 0x1c: the flags both ends of a link must agree on
    UnkReachNodeRefs_l2b49f0 open;    // 0x20, a heap
    UnkReachNodeRefs_l2b49f0 closed;  // 0x1024
    UnkReachNodes_l2b49f0 nodes;      // 0x2028

    // The estimated way from `cell` to the target (only its x counts, twice), or 0 without either.
    f32 Estimate(const UnkReachCell_l2b49f0* cell) const {
        if (!cell || !to)
            return 0.0f;
        const f32 dx = std::abs(cell->x - to->x);
        return std::sqrt(std::pow(dx, 2) + std::pow(dx, 2));
    }

    // Whether the search may enter the node's cell from its parent's.
    bool CanEnter(const UnkReachNode_l2b49f0* node) const {
        if (!node->cell || !(fn_71002b361c(reinterpret_cast<UnkNavCellData_a1644*>(node->cell), flags) & 1))
            return false;
        if (!node->parent || !node->parent->cell || !shared)
            return true;
        return !((node->parent->cell->field_0x120 ^ node->cell->field_0x120) & shared);
    }

    UnkReachNode_l2b49f0* AddNode(UnkReachCell_l2b49f0* cell, UnkReachNode_l2b49f0* parent) {
        UnkReachNode_l2b49f0* node = nodes.end();
        node->cell = cell;
        node->score = UnkReachScore_l2b49f0();
        ++nodes.count;
        node->parent = parent;
        return node;
    }
};
static_assert(__builtin_offsetof(UnkReachSearch_l2b49f0, closed) == 0x1024, "UnkReachSearch_l2b49f0 layout");
static_assert(__builtin_offsetof(UnkReachSearch_l2b49f0, nodes) == 0x2028, "UnkReachSearch_l2b49f0 layout");

// Adds a node to the open list, a heap.
static inline void PushOpen_71002b49f0(UnkReachNodeRefs_l2b49f0& open, UnkReachNode_l2b49f0* node) {
    *open.end() = node;
    ++open.count;
    std::push_heap(open.begin(), open.end(), ComesAfter_l2b49f0);
}

struct UnkSearchNode_l2b5004;
typedef base::UnkCountedArray<UnkSearchNode_l2b5004*, 100> UnkSearchOpenList_l2b5004;
void fn_71002b5004(UnkSearchOpenList_l2b5004* open);  // takes the best node off

struct UnkTextParser_b47;  // the search, as its caller in this unit names it
bool fn_71002b49f0(UnkTextParser_b47* parser) {
    UnkReachSearch_l2b49f0* self = reinterpret_cast<UnkReachSearch_l2b49f0*>(parser);
    if (!self->from || !self->to)
        return false;

    if (self->open.count != 0) {
        UnkReachNode_l2b49f0* best = *self->open.begin();
        if (best->cell == self->to)
            return false;
        fn_71002b5004(reinterpret_cast<UnkSearchOpenList_l2b5004*>(&self->open));
        *self->closed.end() = best;
        ++self->closed.count;
        if (best && best->cell) {
            for (const UnkReachLink_l2b49f0& link : *best->cell) {
                auto is_linked = [link](const UnkReachNode_l2b49f0* node) { return node->cell == link.cell; };
                if (std::find_if(self->closed.begin(), self->closed.end(), is_linked) == self->closed.end()) {
                    const f32 estimate = self->Estimate(link.cell);
                    const f32 cost = best->score.cost + best->cell->DistanceTo(link.cell);
                    UnkReachNode_l2b49f0** found = std::find_if(self->open.begin(), self->open.end(), is_linked);
                    if (found == self->open.end()) {
                        if (self->nodes.count >= 512)
                            return false;
                        UnkReachNode_l2b49f0* node = self->AddNode(link.cell, best);
                        if (self->CanEnter(node)) {
                            node->score = MakeScore_71002b49f0(cost, estimate);
                            PushOpen_71002b49f0(self->open, node);
                        }
                    } else {
                        UnkReachNode_l2b49f0* node = *found;
                        if (node->score.Total() > cost + estimate) {
                            node->parent = best;
                            node->score = MakeScore_71002b49f0(cost, estimate);
                        }
                    }
                }
            }
        }
    } else if (self->closed.count == 0) {
        if (self->nodes.count < 512) {
            UnkReachNode_l2b49f0* node = self->AddNode(self->from, nullptr);
            if (self->CanEnter(node)) {
                node->score = MakeScore_71002b49f0(0.0f, self->Estimate(node->cell));
                PushOpen_71002b49f0(self->open, node);
            }
        } else {
            return false;
        }
    }
    return self->open.count != 0;
}
