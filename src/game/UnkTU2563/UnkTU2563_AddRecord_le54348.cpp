// The CMinimapData unit (unit 2563): appends a key and a copy of a 0x60-byte record (an array of 3D
// vectors, an array of u16 and four words) to an array of records with a pointer array alongside.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include "base/UnkFreedVectorPair.h"
#include "game/UnkTU2563.h"
#include "game/UnkTU83.h"
#include "types.h"


// base::global::CRntVector<u16>'s layout.
struct UnkU16Array_le54348 {
    u16* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    // Takes the settings, reserves the source's capacity and copies the elements.
    UnkU16Array_le54348(const UnkU16Array_le54348& other)
        : data(nullptr), count(0), capacity(0), step(other.step), field_0x14(other.field_0x14),
          flags(other.flags), allocator(other.allocator) {
        u32 n = other.capacity;
        if (capacity < n) {
            u16* p = static_cast<u16*>(allocator->Allocate((u64)n * sizeof(u16), 8, flags));
            if (data) {
                __builtin_memcpy(p, data, (u64)count * sizeof(u16));
                allocator->Free(data);
            }
            data = p;
            capacity = n;
        }
        __builtin_memcpy(data, other.data, (u64)other.count * sizeof(u16));
        count = other.count;
    }
};

// A base::global::CRntVector of 3D vectors, copied out of line.
struct UnkPoints_le54348 {
    u8 raw[0x28];

    UnkPoints_le54348(const UnkPoints_le54348& other) {
        fn_71000cbae4(reinterpret_cast<UnkPart48*>(this), reinterpret_cast<const UnkPart48*>(&other));
    }
};

struct UnkRecord_le54348 {
    UnkPoints_le54348 points;
    UnkU16Array_le54348 indices;
    u32 field_0x50;
    u32 field_0x54;
    u32 field_0x58;
    u32 field_0x5c;

    UnkRecord_le54348(const UnkRecord_le54348& other)
        : points(other.points), indices(other.indices), field_0x50(other.field_0x50),
          field_0x54(other.field_0x54), field_0x58(other.field_0x58), field_0x5c(other.field_0x5c) {}
};
static_assert(sizeof(UnkRecord_le54348) == 0x60, "layout");

struct UnkKeyedRecords_le54348 {
    UnkRecord_le54348* data;
    u64* keys;
    u32 count;
    u32 capacity;
    u32 step;
};


void fn_7100e54348(UnkKeyedRecords_le54348* self, const u64* key, const UnkRecord_le54348* value) {
    if (self->count == self->capacity)
        ReserveRecord60AndPointerArrays(reinterpret_cast<UnkRecord60Array*>(self), self->step + self->count);
    u64* keys = self->keys;
    keys[self->count] = *key;
    new (&self->data[self->count]) UnkRecord_le54348(*value);
    ++self->count;
}
