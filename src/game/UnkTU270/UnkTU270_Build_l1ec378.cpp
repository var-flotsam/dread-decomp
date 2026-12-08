// Unit 270: rebuilds the pool's tree of boxes from a list of entries: one leaf node per entry's box, the tree
// built over them, then the tree's array shrunk to its size. Names and layouts are placeholders.
#include <new>

#include "base/global/CRntVector.h"
#include "game/UnkPoolBox.h"
#include "game/UnkTU270.h"
#include "game/UnkTU307.h"
#include "types.h"

// A box and its corners quantised to tenths (0x40 bytes): a node of the tree. The box is kept as raw storage so
// that the node's constructor does not set the box's vtable (the box constructor does).
struct UnkTreeNode_ovb0254 {
    alignas(8) u8 boxStorage[sizeof(UnkPoolBox)];
    s32 cellMin[3];  // 0x20
    s32 cellMax[3];  // 0x2c
    s32 link;        // 0x38: negative for a leaf (its low 27 bits index the first table), else the next node to visit
    u32 pad_0x3c;

    UnkPoolBox* Box() { return reinterpret_cast<UnkPoolBox*>(boxStorage); }

    UnkTreeNode_ovb0254(UnkTreeNode_ovb0254&& other) {
        UnkPoolBox* box = Box();
        {
            UnkPoolBox* source = other.Box();
            base::math::Vector3 min = source->GetMin();
            base::math::Vector3 max = source->GetMax();
            fn_7100215dcc(box, &min, &max);
        }
        *reinterpret_cast<const char**>(box) = g_unk_7101a20090 + 0x10;
        base::math::Vector3 min = box->GetMin();
        base::math::Vector3 max = box->GetMax();
        cellMin[0] = (s32)(min.x * 10.0f);
        cellMin[1] = (s32)(min.y * 10.0f);
        cellMin[2] = (s32)(min.z * 10.0f);
        cellMax[0] = (s32)(max.x * 10.0f);
        cellMax[1] = (s32)(max.y * 10.0f);
        cellMax[2] = (s32)(max.z * 10.0f);
        link = other.link;
    }
    ~UnkTreeNode_ovb0254() { fn_7100215e1c(Box()); }
};
static_assert(sizeof(UnkTreeNode_ovb0254) == 0x40, "node layout");

using UnkTree_l1ec378 = base::global::CRntVector<UnkTreeNode_ovb0254>;

struct UnkTreeNode_l1eaca8;
struct UnkViewBox_b0247;
struct UnkUnit301Value;
void fn_710021273c(base::global::CRntVector<UnkTreeNode_l1eaca8>* self);
void fn_71001ec680(base::global::CRntVector<UnkTreeNode_ovb0254>* self, u32 n);
void fn_710021234c(UnkViewBox_b0247* self);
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

void fn_71001ec378(UnkTree_l1ec378* self, UnkTreeEntry_l1ec378** entries, u32 count, u32, u32 arg) {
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
