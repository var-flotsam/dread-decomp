// Unit 108: the polygon at an index of a growable polygon array; an index past the end grows the array
// to hold it first.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/math/Vector3.h"
#include "game/UnkTU108.h"
#include "types.h"

// A polygon: its vertex array, then the cached length, flags, bounds and winding state.
struct UnkPolygon_l124170 {
    base::global::CRntVector<base::math::Vector3> vertices{7};
    f32 field_0x28 = 0.0f;
    bool closed = false;  // 0x2c
    bool dirty = true;    // 0x2d
    u8 pad_0x2e[2];
    f32 min_x = 3.402823466e+38f;   // 0x30
    f32 min_y = 3.402823466e+38f;   // 0x34
    f32 max_x = -3.402823466e+38f;  // 0x38
    f32 max_y = -3.402823466e+38f;  // 0x3c
    u32 state = 0;                  // 0x40
    u32 pad_0x44;

    ~UnkPolygon_l124170() { vertices.Free(); }
};
static_assert(sizeof(UnkPolygon_l124170) == 0x48, "UnkPolygon_l124170 layout");

struct UnkPolygonArray_l124170 {
    UnkPolygon_l124170* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool grow_on_access;  // 0x14
    u32 flags;
    base::IAllocator* allocator;
    u8 pad_0x28[0x10];
    bool field_0x38;

    // Out of line: grows the array to at least n elements.
    void Reserve(u32 n) asm("fn_710011f1ec");
};

// Grows the array to hold `index`, constructing the new polygons.
static inline void Grow_l124170(UnkPolygonArray_l124170* self, u32 index) {
    u32 capacity = self->capacity;
    if (capacity <= index && self->step != 0)
        capacity = (index / self->step + 1) * self->step;
    self->Reserve(capacity);
    u32 n = index + 1;
    self->Reserve(n);
    for (u32 i = self->count; i < n; ++i)
        new (&self->data[i]) UnkPolygon_l124170;
    self->count = n;
}

UnkPolygon_l124170* fn_710011faa0(UnkPolygonArray_l124170* self, u32 index) {
    if (self->grow_on_access && self->count <= index)
        Grow_l124170(self, index);
    return &self->data[index];
}
