// The CMinimapData unit (unit 2563): inserting a copy of a 0x60-byte record (an array of 3D vectors, an array of
// u16 and four words) into an array of them.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include "base/UnkFreedVectorPair.h"
#include "game/UnkArrayPair_7100e52f60.h"
#include "types.h"

// Inserts a copy of a record at `index`: an append goes to the PushBack; otherwise the array grows by its step
// through the out-of-line Reserve and the later records move up one.
void fn_7100e52f60(UnkPairArray* self, const UnkFreedVectorPair* value, u32 index) {
    u32 n = self->count;
    if (n == index) {
        PushBackRecord60Copy(self, value);
        return;
    }
    u32 new_capacity = self->capacity;
    if (new_capacity <= n && self->step != 0)
        new_capacity = (n / self->step + 1) * self->step;
    fn_7100e52b58(self, new_capacity);
    for (u32 i = self->count - 1; i >= index; --i) {
        UnkFreedVectorPair* q = &self->data[i];
        new (q + 1) UnkFreedVectorPair(static_cast<UnkFreedVectorPair&&>(*q));
        self->data[i].~UnkFreedVectorPair();
        if (i == 0)
            break;
    }
    new (&self->data[index]) UnkArrayPair_7100e52f60(*reinterpret_cast<const UnkArrayPair_7100e52f60*>(value));
    ++self->count;
}
