// SLogicPathNode unit: erase the 8-byte entry (two words) an index iterator names from a vector and move the
// later entries down one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkPathPair_l060300 {
    u32 field_0x0;
    u32 field_0x4;

    UnkPathPair_l060300& operator=(const UnkPathPair_l060300& other) {
        field_0x0 = other.field_0x0;
        field_0x4 = other.field_0x4;
        return *this;
    }
};

using UnkPathPairVector_l060300 = base::global::CRntVector<UnkPathPair_l060300>;

// `entries` is the vector's data as the caller read it; it is read again after each move, as the count is.
static inline void EraseAt(UnkPathPairVector_l060300* self, UnkPathPair_l060300* entries, u32 index) {
    if (index >= self->count)
        return;
    u64 i = index;
    bool more = i < self->count - 1;
    while (more) {
        UnkPathPair_l060300* entry = &entries[i];
        ++i;
        *entry = entry[1];
        more = i < self->count - 1;
        entries = self->data;
    }
    self->count = self->count - 1;
}

void fn_7101060300(UnkPathPairVector_l060300* self, const u32* it) {
    UnkPathPair_l060300* base = reinterpret_cast<UnkPathPair_l060300*>(self);
    u64 offset = (u64)*it * sizeof(UnkPathPair_l060300);
    UnkPathPair_l060300* p = reinterpret_cast<UnkPathPair_l060300*>(reinterpret_cast<char*>(base) + offset);
    EraseAt(self, self->data, (u32)(p - base));
}
