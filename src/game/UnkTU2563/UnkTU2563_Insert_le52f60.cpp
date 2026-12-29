// The CMinimapData unit (unit 2563): inserting a copy of a 0x60-byte record (an array of 3D vectors, an array of
// u16 and four words) into an array of them.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include "base/UnkFreedVectorPair.h"
#include "game/UnkTU83.h"
#include "game/UnkU16Array_b0228.h"
#include "types.h"

namespace {

// A base::global::CRntVector of 3D vectors, copied out of line.
struct UnkPoints {
    u8 raw[0x28];

    UnkPoints(const UnkPoints& other) {
        fn_71000cbae4(reinterpret_cast<UnkPart48*>(this), reinterpret_cast<const UnkPart48*>(&other));
    }
};

// The record as its copy constructor sees it.
struct UnkRecord_le52f60 {
    UnkPoints points;
    UnkU16Array_b0228 indices;  // base::global::CRntVector<u16>'s layout
    u32 field_0x50;
    u32 field_0x54;
    u32 field_0x58;
    u32 field_0x5c;

    UnkRecord_le52f60(const UnkRecord_le52f60& other)
        : points(other.points), indices(other.indices), field_0x50(other.field_0x50),
          field_0x54(other.field_0x54), field_0x58(other.field_0x58), field_0x5c(other.field_0x5c) {}
};
static_assert(sizeof(UnkRecord_le52f60) == 0x60, "UnkRecord_le52f60 layout");

}  // namespace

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
    new (&self->data[index]) UnkRecord_le52f60(*reinterpret_cast<const UnkRecord_le52f60*>(value));
    ++self->count;
}
