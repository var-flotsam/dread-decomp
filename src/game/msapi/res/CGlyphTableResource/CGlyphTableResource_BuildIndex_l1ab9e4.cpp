// Unit 233 (msapi::res::CGlyphTableResource): on first use, resolves the loaded table's relative entry
// pointer and indexes the entry values by key, keeping the first value of each key.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntSmallDictionary.h"
#include "types.h"

struct UnkGlyphEntry_l1ab9e4 {
    u16 key;
    u32 value;
};

// A table loaded as one block: the entry pointer is stored as an offset from the table itself.
struct UnkGlyphTable_l1ab9e4 {
    u8 pad_0x0[0x8];
    u32 count;
    UnkGlyphEntry_l1ab9e4* entries;

    void Relocate() {
        if (entries)
            entries = reinterpret_cast<UnkGlyphEntry_l1ab9e4*>(reinterpret_cast<u64>(entries) + reinterpret_cast<u64>(this));
    }
};

struct UnkGlyphIndex_l1ab9e4 {
    bool built;
    u8 pad_0x1[0xf];
    UnkGlyphTable_l1ab9e4* table;
    base::global::CRntSmallDictionary<u32, u32> values;
};
static_assert(__builtin_offsetof(UnkGlyphIndex_l1ab9e4, values) == 0x18, "layout");

inline bool Contains(const base::global::CRntSmallDictionary<u32, u32>& dict, u32 key) {
    return dict.Find(key) != dict.End();
}

// Appends an entry, growing the arrays by the step when they are full.
inline void Add(base::global::CRntSmallDictionary<u32, u32>& dict, u32 key, const u32& value) {
    if (dict.count == dict.capacity)
        dict.Grow(dict.count + dict.step);
    new (&dict.keys[dict.count]) u32(key);
    new (&dict.values[dict.count]) u32(value);
    ++dict.count;
}

void fn_71001ab9e4(UnkGlyphIndex_l1ab9e4* self, void*) {
    if (!self->table || self->built)
        return;
    self->table->Relocate();
    for (u64 i = 0; i < self->table->count; ++i) {
        const UnkGlyphEntry_l1ab9e4& entry = self->table->entries[i];
        u32 key = entry.key;
        if (!Contains(self->values, key))
            Add(self->values, key, entry.value);
    }
    self->built = true;
}
