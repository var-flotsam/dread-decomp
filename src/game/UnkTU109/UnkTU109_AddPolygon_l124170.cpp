// Unit 109: builds an empty polygon, sets it up with a flag, inserts it into a polygon array at an index
// and returns the polygon now at that index (growing the array to it first).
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

// As src/game/UnkTU108/UnkTU108_InsertAt_l11f6a8.cpp defines it.
struct UnkPolygonArray_l11f6a8;
struct UnkPolygon_l11f6a8;
void fn_710011f6a8(UnkPolygonArray_l11f6a8* self, UnkPolygon_l11f6a8* value, u32 index);

void* fn_7100124170(void* self, u32 value, bool flag) {
    auto* array = static_cast<UnkPolygonArray_l124170*>(self);
    u32 index = value;
    UnkPolygon_l124170 polygon;
    fn_7100119f98(reinterpret_cast<UnkTileOutline*>(&polygon), flag);
    fn_710011f6a8(reinterpret_cast<UnkPolygonArray_l11f6a8*>(array), reinterpret_cast<UnkPolygon_l11f6a8*>(&polygon),
                  index);
    array->field_0x38 = true;
    if (array->grow_on_access && array->count <= index)
        Grow_l124170(array, index);
    return &array->data[index];
}
