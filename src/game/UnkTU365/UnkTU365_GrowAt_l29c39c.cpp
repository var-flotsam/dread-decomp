// Unit 365 (navmesh::CNavMeshGenerator): the element at an index of a growable array of 0x60-byte
// elements (a value, two arrays and a flag); an index past the end grows the array first.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "types.h"

struct UnkElem_l29c39c {
    u32 field_0x0 = 0xffffffff;
    base::global::CRntVector<u8> field_0x8{0xf};
    base::global::CRntVector<u8> field_0x30{0xf};
    bool field_0x58 = false;
};
static_assert(sizeof(UnkElem_l29c39c) == 0x60);

// The array's out-of-line reserve.
void fn_71002a9960(char* p0, u32 p1);

static inline void Grow_l29c39c(base::global::CRntVector<UnkElem_l29c39c>* self, u32 index) {
    u32 capacity = self->capacity;
    if (capacity <= index && self->step != 0)
        capacity = (index / self->step + 1) * self->step;
    fn_71002a9960(reinterpret_cast<char*>(self), capacity);
    u32 n = index + 1;
    fn_71002a9960(reinterpret_cast<char*>(self), n);
    for (u32 i = self->count; i < n; ++i)
        new (&self->data[i]) UnkElem_l29c39c();
    self->count = n;
}

UnkElem_l29c39c* fn_710029c39c(base::global::CRntVector<UnkElem_l29c39c>* self, u32 index) {
    if (self->grow_on_access && self->count <= index)
        Grow_l29c39c(self, index);
    return &self->data[index];
}
