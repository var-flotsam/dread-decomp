// Unit 365 (navmesh::CNavMeshGenerator): the element at an index of a growable array of 0x60-byte
// elements (two small arrays each); an index past the end reserves capacity and constructs new ones.
// Names and layouts are placeholders.
#include <new>

#include "base/global/CRntVector.h"
#include "types.h"

struct UnkSmallArray_l29c39c {
    void* data = nullptr;
    u32 count = 0;
    u32 capacity = 0;
    u32 step = 0;
    bool growable = false;
    u32 flags = 0;
    base::IAllocator* allocator = nullptr;

    UnkSmallArray_l29c39c() {
        step = 10;
        growable = true;
        flags = 0xf;
        allocator = GetDefaultAllocator();
    }
};
static_assert(sizeof(UnkSmallArray_l29c39c) == 0x28, "layout");

struct UnkElem_l29c39c {
    u64 field_0x0 = 0xffffffff;
    UnkSmallArray_l29c39c first;
    UnkSmallArray_l29c39c second;
    bool field_0x58 = false;
    u8 pad_0x59[7];
};
static_assert(sizeof(UnkElem_l29c39c) == 0x60, "layout");

struct UnkArray_l29c39c {
    UnkElem_l29c39c* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;
};

void fn_71002a9960(UnkArray_l29c39c* self, u32 capacity);

UnkElem_l29c39c* fn_710029c39c(UnkArray_l29c39c* self, u32 index) {
    if (self->field_0x14 && self->count <= index) {
        u32 capacity = self->capacity;
        if (capacity <= index && self->step != 0)
            capacity = (index / self->step + 1) * self->step;
        fn_71002a9960(self, capacity);
        u32 n = index + 1;
        fn_71002a9960(self, n);
        for (u32 i = self->count; i < n; ++i)
            new (&self->data[i]) UnkElem_l29c39c();
        self->count = n;
    }
    return &self->data[index];
}
