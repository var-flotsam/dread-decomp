// Unit 356: assignment of an in-place counted array of 12-byte entries.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "types.h"

struct UnkEntryKey_l286420 {
    UnkEntryKey_l286420() {}

    u16 field_0x0;
    u8 field_0x2;
};

struct UnkEntry_l286420 {
    UnkEntry_l286420(const UnkEntry_l286420& o) : key(o.key), field_0x4(o.field_0x4), field_0x8(o.field_0x8) {}

    UnkEntry_l286420& operator=(const UnkEntry_l286420& o) {
        key = o.key;
        field_0x4 = o.field_0x4;
        field_0x8 = o.field_0x8;
        return *this;
    }

    UnkEntryKey_l286420 key;
    u32 field_0x4;
    u32 field_0x8;
};

struct UnkInner_l282c4c {
    UnkEntry_l286420* Data() { return reinterpret_cast<UnkEntry_l286420*>(storage); }
    const UnkEntry_l286420* Data() const { return reinterpret_cast<const UnkEntry_l286420*>(storage); }

    u32 count;
    alignas(4) u8 storage[16 * sizeof(UnkEntry_l286420)];
};

// Assigns over the entries both arrays have, then copy-constructs the rest.
UnkInner_l282c4c* fn_7100286420(UnkInner_l282c4c* self, const UnkInner_l282c4c* other) {
    if (self == other)
        return self;
    u32 old = self->count;
    if (old > other->count) {
        for (u64 i = 0; i < other->count; ++i) {
            UnkEntry_l286420& entry = self->Data()[i];
            entry = other->Data()[i];
        }
    } else {
        for (u64 i = 0; i < old; ++i) {
            UnkEntry_l286420& entry = self->Data()[i];
            entry = other->Data()[i];
        }
    }
    for (u64 i = old; i < other->count; ++i) {
        new (self->Data() + self->count) UnkEntry_l286420(other->Data()[i]);
        ++self->count;
    }
    self->count = other->count;
    return self;
}
