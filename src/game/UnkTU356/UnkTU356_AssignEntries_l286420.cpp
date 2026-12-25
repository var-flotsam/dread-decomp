// Unit 356: assignment of an in-place counted array of 12-byte entries.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "types.h"

namespace {

// Four bytes copied one by one. The copy loop only matches with the entry's middle word built from parts like these.
struct UnkBytes_l286420 {
    UnkBytes_l286420(u8 b0, u8 b1, u8 b2, u8 b3) : field_0x0(b0), field_0x1(b1), field_0x2(b2), field_0x3(b3) {}
    UnkBytes_l286420(const UnkBytes_l286420& o) : UnkBytes_l286420(o.field_0x0, o.field_0x1, o.field_0x2, o.field_0x3) {}
    UnkBytes_l286420& operator=(const UnkBytes_l286420& o) = default;

    u8 field_0x0;
    u8 field_0x1;
    u8 field_0x2;
    u8 field_0x3;
};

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
    UnkBytes_l286420 field_0x4;
    u32 field_0x8;
};

}  // namespace

struct UnkInner_l282c4c;

struct UnkEntries_l286420 {
    UnkEntry_l286420* Data() { return reinterpret_cast<UnkEntry_l286420*>(storage); }
    UnkEntry_l286420& At(u32 index) { return Data()[index]; }
    const UnkEntry_l286420* Data() const { return reinterpret_cast<const UnkEntry_l286420*>(storage); }

    u32 count;
    alignas(4) u8 storage[16 * sizeof(UnkEntry_l286420)];
};

// Assigns over the entries both arrays have, then copy-constructs the rest.
UnkInner_l282c4c* fn_7100286420(UnkInner_l282c4c* self_, const UnkInner_l282c4c* other_) {
    UnkEntries_l286420* self = reinterpret_cast<UnkEntries_l286420*>(self_);
    const UnkEntries_l286420* other = reinterpret_cast<const UnkEntries_l286420*>(other_);
    if (self == other)
        return self_;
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
        new (&self->At(i)) UnkEntry_l286420(other->Data()[i]);
        self->count = i + 1;
    }
    self->count = other->count;
    return self_;
}
