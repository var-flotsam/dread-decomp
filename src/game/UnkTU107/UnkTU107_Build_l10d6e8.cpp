// Unit 107 (the kd-tree builder's boxes): builds the box tree over a list of items, one box per item made
// with its index, the tree's array first cleared and reserved for twice as many nodes as items.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkBoxVector_b0236.h"
#include "game/UnkTU107.h"
#include "types.h"

struct UnkBox_710010e470;
struct UnkItem_l10d6e8;
using E = UnkBox_710010e470;

char* fn_710010d664(char* p0, char* p1, u32 p2);
void fn_710010d9fc(base::global::CRntVector<E>* tree, base::global::CRntVector<E>* boxes, u32 first, u32 last);

// Sets the number of boxes, constructing the new ones (ResizeBoxVector, inlined in the original).
inline void SetBoxCount_l10d6e8(UnkBoxVector_b0236* self, u32 n) {
    self->Reserve(n);
    for (u32 i = self->count; i < n; ++i)
        fn_710010d604(&self->data[i]);
    self->count = n;
}

void fn_710010d6e8(UnkBoxVector_b0236* tree, base::global::CRntVector<UnkItem_l10d6e8*>* items) {
    tree->count = 0;
    u32 n = items->count;
    if (n == 0)
        return;
    tree->Reserve(n * 2);

    UnkBoxVector_b0236 boxes;
    boxes.step = 10;
    boxes.data = nullptr;
    boxes.count = 0;
    boxes.capacity = 0;
    boxes.grows = true;
    boxes.flags = 3;
    boxes.allocator = GetDefaultAllocator();
    boxes.Reserve(n);

    for (UnkItem_l10d6e8*& item : *items) {
        SetBoxCount_l10d6e8(&boxes, boxes.count + 1);
        u32 count = boxes.count;
        UnkBox_b0236* end = &boxes.data[count];
        UnkBox_b0236* last = count ? end - 1 : end;
        fn_710010d664(reinterpret_cast<char*>(last), reinterpret_cast<char*>(item), &item - items->begin());
    }

    fn_710010d9fc(reinterpret_cast<base::global::CRntVector<E>*>(tree),
                  reinterpret_cast<base::global::CRntVector<E>*>(&boxes), 0, boxes.count);

    if (boxes.data) {
        boxes.count = 0;
        boxes.allocator->Free(boxes.data);
        boxes.capacity = 0;
    }
}
