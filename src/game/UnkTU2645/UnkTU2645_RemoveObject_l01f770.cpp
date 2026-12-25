// Unit 2645: removes the entry whose weak handle points at an object from a list of weak handles
// with a parallel key array (swap with the last entry).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkRefObject_l01f770 {
    void* object;
    s64 serial;
};

struct UnkWeakEntry_l01f770 {
    UnkRefObject_l01f770* ref;
    s64 serial;

    void* Get() const {
        return ref && (ref->serial == serial) & (serial != -1) ? ref->object : nullptr;
    }
};

struct UnkEntryIter_l01f770 {
    UnkWeakEntry_l01f770* entry;

    UnkWeakEntry_l01f770& operator*() const { return *entry; }
    UnkEntryIter_l01f770& operator++() {
        ++entry;
        return *this;
    }
    bool operator!=(const UnkEntryIter_l01f770& other) const { return entry != other.entry; }
};

struct UnkWeakList_l01f770 {
    u8 pad_0x0[0x8];
    UnkWeakEntry_l01f770* entries;
    u64* keys;
    u32 count;

    UnkEntryIter_l01f770 begin() { return {entries}; }
    UnkEntryIter_l01f770 end() { return {entries + count}; }

    // Moves the last entry into the place of the erased one.
    void EraseAt(u32 index) {
        if (index != count - 1) {
            entries[index] = entries[count - 1];
            u32 last = count - 1;
            keys[index] = keys[last];
        }
        --count;
    }

    // The place of `key` among the keys, or their end on a miss.
    u64* FindKey(u64 key) {
        for (u32 i = 0; i < count; ++i) {
            if (keys[i] == key)
                return &keys[i];
        }
        return keys + count;
    }

    void Remove(u64 key) {
        u64* found = FindKey(key);
        if (found != keys + count)
            EraseAt(static_cast<u32>(found - keys));
    }

    void RemoveObject(void* object) {
        for (UnkEntryIter_l01f770 it = begin(); it != end(); ++it) {
            if ((*it).Get() == object) {
                Remove(keys[static_cast<u32>(it.entry - entries)]);
                return;
            }
        }
    }
};

void fn_710101f770(UnkWeakList_l01f770* list, void* object) {
    if (object && list->count != 0)
        list->RemoveObject(object);
}
