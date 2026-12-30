// Unit 108: the polygon at an index of a growable polygon array; an index past the end grows the array
// to hold it first.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "game/UnkPolygonArray_710028f12c.h"
#include "game/UnkTU108.h"
#include "types.h"

struct UnkPolygonArray_l124170;

// Grows the array to hold `index`, constructing the new polygons.
static inline void Grow_l124170(UnkPolygonArray_710028f12c* self, u32 index) {
    u32 capacity = self->capacity;
    if (capacity <= index && self->step != 0)
        capacity = (index / self->step + 1) * self->step;
    self->Reserve(capacity);
    u32 n = index + 1;
    self->Reserve(n);
    for (u32 i = self->count; i < n; ++i)
        new (&self->data[i]) UnkPolygon_710028f12c;
    self->count = n;
}

UnkPolygon_710028f12c* fn_710011faa0(UnkPolygonArray_l124170* array, u32 index) {
    auto* self = reinterpret_cast<UnkPolygonArray_710028f12c*>(array);
    if (self->field_0x14 && self->count <= index)
        Grow_l124170(self, index);
    return &self->data[index];
}
