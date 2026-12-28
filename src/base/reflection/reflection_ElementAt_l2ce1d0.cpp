// Unit 395 (base::reflection): the element at an index of a growable array of 0x48-byte elements (a list, a
// string id, four numbers and a word); an index past the end grows the array to hold it first.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CStrId;

struct UnkElem_l2ce1d0 {
    base::global::CRntVector<void*> list{0xf};
    CStrId id{CStrId::Empty()};  // 0x28
    f32 field_0x30 = -1.0f;
    f32 field_0x34 = -1.0f;
    f32 field_0x38 = 0.0f;
    f32 field_0x3c = 0.0f;
    u64 field_0x40 = 0;
};
static_assert(sizeof(UnkElem_l2ce1d0) == 0x48, "UnkElem_l2ce1d0 layout");

struct UnkElement;
typedef base::global::CRntVector<UnkElement> UnkElements;
void fn_71002cd854(UnkElements* self, u32 capacity);

struct UnkElems_l2ce1d0 {
    UnkElem_l2ce1d0* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool grow_on_access;  // 0x14

    void Reserve(u32 n) { fn_71002cd854(reinterpret_cast<UnkElements*>(this), n); }
};

// Grows the array to hold `index`, constructing the new elements.
static inline void Grow(UnkElems_l2ce1d0* self, u32 index) {
    u32 capacity = self->capacity;
    if (capacity <= index && self->step != 0)
        capacity = (index / self->step + 1) * self->step;
    self->Reserve(capacity);
    u32 n = index + 1;
    self->Reserve(n);
    for (u32 i = self->count; i < n; ++i)
        new (&self->data[i]) UnkElem_l2ce1d0;
    self->count = n;
}

UnkElem_l2ce1d0* fn_71002ce1d0(UnkElems_l2ce1d0* self, u32 index) {
    if (self->grow_on_access && self->count <= index)
        Grow(self, index);
    return &self->data[index];
}
