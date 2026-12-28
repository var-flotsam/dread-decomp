// Unit 281 (base::reflection): removes the first 0x28-byte entry with the given key from an entry's
// list, shifting the later entries down, and says whether one was found.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "../../game_s7/UnkIter.h"

struct UnkUnit280Entry;

struct UnkErasePair_l2027a8 {
    f32 x, y;
};

struct UnkEraseItem_l2027a8 {
    const void* key;                  // 0x0
    u64 field_0x8;                    // 0x8
    u32 field_0x10;                   // 0x10
    UnkErasePair_l2027a8 field_0x14;  // 0x14
    u32 field_0x1c;                   // 0x1c
    u8 field_0x20;                    // 0x20

    UnkEraseItem_l2027a8& operator=(const UnkEraseItem_l2027a8& o) {
        key = o.key;
        field_0x8 = o.field_0x8;
        field_0x10 = o.field_0x10;
        field_0x14 = o.field_0x14;
        field_0x1c = o.field_0x1c;
        field_0x20 = o.field_0x20;
        return *this;
    }
};
static_assert(sizeof(UnkEraseItem_l2027a8) == 0x28, "size");

struct UnkEraseList_l2027a8 {
    typedef UnkIter<UnkEraseItem_l2027a8> Iter;

    u8 pad_0x0[8];
    UnkEraseItem_l2027a8* entries;  // 0x8
    u32 count;                      // 0x10

    Iter begin() const { return Iter{entries}; }
    Iter end() const { return Iter{entries + count}; }

    Iter Find(const void* key) const {
        for (Iter it = begin(); it != end(); ++it) {
            if (it.p->key == key)
                return it;
        }
        return end();
    }

    void EraseAt(UnkEraseItem_l2027a8* data, u32 index) {
        if (index >= count)
            return;
        u64 i = index;
        bool more = i < count - 1;
        while (more) {
            UnkEraseItem_l2027a8* item = &data[i];
            ++i;
            *item = item[1];
            more = i < count - 1;
            data = entries;
        }
        count = count - 1;
    }
};

bool fn_71002027a8(UnkUnit280Entry* entry, void* arg) {
    UnkEraseList_l2027a8* self = reinterpret_cast<UnkEraseList_l2027a8*>(entry);
    UnkEraseList_l2027a8::Iter found = self->Find(arg);
    if (found == self->end())
        return false;
    self->EraseAt(self->entries, found - self->begin());
    return true;
}
