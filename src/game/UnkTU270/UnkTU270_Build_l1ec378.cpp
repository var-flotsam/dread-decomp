// Unit 270: rebuilds the pool's tree of boxes from a list of entries: one leaf node per entry's box, the tree
// built over them, then the tree's array shrunk to its size.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/UnkPoolBox.h"
#include "game/UnkTU270.h"
#include "game/UnkTU301.h"
#include "game/UnkTU302.h"
#include "game/UnkTU307.h"
#include "game/UnkTreeNode_ovb0254.h"
#include "types.h"

using UnkTree_l1ec378 = base::global::CRntVector<UnkTreeNode_ovb0254>;

struct UnkTreeNode_l1eaca8;
struct UnkViewBox_b0247;
struct UnkUnit301Value;
UnkUnit301Value* fn_7100212530(UnkUnit301Value* self, const UnkUnit301Value* other, u32 tag);
void fn_7100212a80(UnkTree_l1ec378* self, UnkTree_l1ec378* nodes, u32 first, u32 count, u32 arg, u32 depth);

// A pool entry: its box is at 0x98.
struct UnkTreeEntry_l1ec378 {
    u8 pad_0x0[0x98];
    UnkPoolBox box;  // 0x98
};

// Appends a node with an empty box and returns it.
inline UnkTreeNode_ovb0254& AddNode(UnkTree_l1ec378& nodes) {
    u32 n = nodes.count + 1;
    fn_71001ec680(&nodes, n);
    for (u32 i = nodes.count; i < n; ++i)
        fn_710021234c(reinterpret_cast<UnkViewBox_b0247*>(&nodes.data[i]));
    nodes.count = n;
    UnkTreeNode_ovb0254* end = &nodes.data[n];
    return n ? end[-1] : *end;
}

// Shrinks the array to its count.
inline void ShrinkToFit(UnkTree_l1ec378* self) {
    u32 n = self->count;
    if (n == self->capacity)
        return;
    UnkTreeNode_ovb0254* p = static_cast<UnkTreeNode_ovb0254*>(
        self->allocator->Allocate((u64)n * sizeof(UnkTreeNode_ovb0254), 8, self->flags));
    if (self->data) {
        UnkTreeNode_ovb0254* src = self->data;
        UnkTreeNode_ovb0254* dst = p;
        for (u32 i = 0; i < self->count; ++i, ++dst, ++src) {
            new (dst) UnkTreeNode_ovb0254(static_cast<UnkTreeNode_ovb0254&&>(*src));
            src->~UnkTreeNode_ovb0254();
        }
        self->allocator->Free(self->data);
    }
    self->data = p;
    self->capacity = self->count;
}

void fn_71001ec378(UnkTree_l1ec378* self, UnkTreeEntry_l1ec378** entries, u32 count, u64*, u32 arg) {
    fn_710021273c(reinterpret_cast<base::global::CRntVector<UnkTreeNode_l1eaca8>*>(self));
    if (count == 0)
        return;
    fn_71001ec680(self, count * 2);
    UnkTree_l1ec378 nodes(0xf);
    fn_71001ec680(&nodes, count);
    for (u32 i = 0; i < count; ++i) {
        UnkTreeNode_ovb0254& node = AddNode(nodes);
        fn_7100212530(reinterpret_cast<UnkUnit301Value*>(&node),
                      reinterpret_cast<const UnkUnit301Value*>(&entries[i]->box), i);
    }
    fn_7100212a80(self, &nodes, 0, nodes.count, arg, 0);
    ShrinkToFit(self);
    nodes.Free();
}
