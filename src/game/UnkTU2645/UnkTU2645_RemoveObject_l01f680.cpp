// Unit 2645: removes the entry whose weak handle points at an object from a list of weak handles
// with a parallel key array (swap with the last entry).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkRefObject_l01f680 {
    void* object;
    s64 serial;
};

struct UnkWeakEntry_l01f680 {
    UnkRefObject_l01f680* ref;
    s64 serial;

    void* Get() const {
        return ref && (ref->serial == serial) & (serial != -1) ? ref->object : nullptr;
    }
};

struct UnkEntryIter_l01f680 {
    UnkWeakEntry_l01f680* entry;

    UnkWeakEntry_l01f680& operator*() const { return *entry; }
    UnkEntryIter_l01f680& operator++() {
        ++entry;
        return *this;
    }
    bool operator!=(const UnkEntryIter_l01f680& other) const { return entry != other.entry; }
};

struct UnkWeakList_l01f680 {
    u8 pad_0x0[0x10];
    UnkWeakEntry_l01f680* entries;
    u64* keys;
    u32 count;

    UnkEntryIter_l01f680 begin() { return {entries}; }
    UnkEntryIter_l01f680 end() { return {entries + count}; }

    // Moves the last entry into the place of the erased one.
    void EraseAt(u32 index) {
        if (index != count - 1) {
            entries[index] = entries[count - 1];
            u32 last = count - 1;
            keys[index] = keys[last];
        }
        --count;
    }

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
};

void fn_710101f680(UnkWeakList_l01f680* list, void* object) {
    if (!object)
        return;
    for (UnkEntryIter_l01f680 it = list->begin(); it != list->end(); ++it) {
        if ((*it).Get() == object) {
            list->Remove(list->keys[static_cast<u32>(it.entry - list->entries)]);
            return;
        }
    }
}
