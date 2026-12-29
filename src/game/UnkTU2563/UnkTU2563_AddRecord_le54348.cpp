// The CMinimapData unit (unit 2563): appends a key and a copy of a 0x60-byte record (an array of 3D
// vectors, an array of u16 and four words) to an array of records with a pointer array alongside.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include "base/UnkFreedVectorPair.h"
#include "game/UnkTU2563.h"
#include "game/UnkTU83.h"
#include "game/UnkU16Array_b0228.h"
#include "types.h"


// A base::global::CRntVector of 3D vectors, copied out of line.
struct UnkPoints_le54348 {
    u8 raw[0x28];

    UnkPoints_le54348(const UnkPoints_le54348& other) {
        fn_71000cbae4(reinterpret_cast<UnkPart48*>(this), reinterpret_cast<const UnkPart48*>(&other));
    }
};

struct UnkRecord_le54348 {
    UnkPoints_le54348 points;
    UnkU16Array_b0228 indices;  // base::global::CRntVector<u16>'s layout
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
