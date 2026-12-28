// Unit 2563 (CMinimapData hint): the element at an index of a growable array of 0x60-byte records (two
// vectors and an empty 2D bounds box), growing the array to it first.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkFreedVectorPair.h"
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkBoundsRecord_e536b8 {
    base::global::CRntVector<void*> first{0xf};   // 0x0
    base::global::CRntVector<void*> second{0xf};  // 0x28
    f32 min_x = 3.402823466e+38f;                 // 0x50
    f32 min_y = 3.402823466e+38f;                 // 0x54
    f32 max_x = -3.402823466e+38f;                // 0x58
    f32 max_y = -3.402823466e+38f;                // 0x5c
};
static_assert(sizeof(UnkBoundsRecord_e536b8) == 0x60, "placeholder layout");

struct UnkBoundsRecords_e536b8 {
    UnkBoundsRecord_e536b8* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool autoGrow;  // 0x14
};

static inline void Grow_e536b8(UnkBoundsRecords_e536b8* self, u32 index) {
    u32 capacity = self->capacity;
    if (capacity <= index && self->step != 0)
        capacity = (index / self->step + 1) * self->step;
    fn_7100e52b58(reinterpret_cast<UnkPairArray*>(self), capacity);
    u32 n = index + 1;
    fn_7100e52b58(reinterpret_cast<UnkPairArray*>(self), n);
    for (u32 i = self->count; i < n; ++i)
        new (&self->data[i]) UnkBoundsRecord_e536b8();
    self->count = n;
}

UnkBoundsRecord_e536b8* fn_7100e536b8(UnkBoundsRecords_e536b8* self, u32 index) {
    if (self->autoGrow && self->count <= index)
        Grow_e536b8(self, index);
    return &self->data[index];
}
