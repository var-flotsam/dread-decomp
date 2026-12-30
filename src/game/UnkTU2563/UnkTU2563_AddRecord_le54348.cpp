// The CMinimapData unit (unit 2563): appends a key and a copy of a 0x60-byte record (an array of 3D
// vectors, an array of u16 and four words) to an array of records with a pointer array alongside.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include "base/UnkFreedVectorPair.h"
#include "game/UnkArrayPair_7100e52f60.h"
#include "game/UnkTU2563.h"
#include "types.h"

struct UnkRecord_le54348;

struct UnkKeyedRecords_le54348 {
    UnkArrayPair_7100e52f60* data;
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
    new (&self->data[self->count]) UnkArrayPair_7100e52f60(*reinterpret_cast<const UnkArrayPair_7100e52f60*>(value));
    ++self->count;
}
