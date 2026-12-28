// CWorldGraph's unit (tools/tu_map.py unit 1627): links the graph's nodes: each node whose neighbour ids do
// not number its neighbour pointers gets a pointer to every node it names that it lacks.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s7/UnkIter.h"
#include "base/global/CRntVector.h"
#include "types.h"

using base::global::CRntVector;

struct UnkWorldGraphNode_laccac8 {
    u64 field_0x0;
    u64 id;  // 0x8
    u8 pad_0x10[0x10];
    CRntVector<UnkWorldGraphNode_laccac8*> neighbours;  // 0x20
    CRntVector<u64> neighbour_ids;                      // 0x48
    u8 pad_0x70[0x10];
};
static_assert(sizeof(UnkWorldGraphNode_laccac8) == 0x80, "layout");

struct UnkWorldGraph_laccac8 {
    using Iter = UnkIter<UnkWorldGraphNode_laccac8>;

    u8 pad_0x0[0x30];
    CRntVector<UnkWorldGraphNode_laccac8> nodes;  // 0x30

    Iter begin() { return {nodes.begin()}; }
    Iter end() { return {nodes.end()}; }

    // The node with the id, or end().
    Iter Find(u64 id) {
        for (Iter it = begin(), last = end(); it != last; ++it) {
            if ((*it).id == id)
                return it;
        }
        return end();
    }
};

static inline bool Contains(const CRntVector<UnkWorldGraphNode_laccac8*>& list,
                            const UnkWorldGraphNode_laccac8* node) {
    if (u64 n = list.count) {
        for (UnkWorldGraphNode_laccac8* const* p = list.data; n; --n, ++p) {
            if (*p == node)
                return true;
        }
    }
    return false;
}

void fn_7100accac8(UnkWorldGraph_laccac8* self) {
    for (UnkWorldGraphNode_laccac8& node : self->nodes) {
        if (node.neighbour_ids.count == node.neighbours.count)
            continue;
        for (const u64& id : node.neighbour_ids) {
            UnkWorldGraph_laccac8::Iter found = self->Find(id);
            if (found != self->end() && !Contains(node.neighbours, found.p))
                node.neighbours.PushBack(found.p);
        }
    }
}
