// Unit 2645: removes the entry whose weak handle points at an object from a list of weak handles
// with a parallel key array (swap with the last entry).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkSerialRef_710101f680.h"
#include "types.h"

struct UnkWeakList_l01f770 {
    u8 pad_0x0[0x8];
    UnkSerialRef_710101f680* entries;
    u64* keys;
    u32 count;

    UnkSerialRefPointer_710101f680 begin() { return {entries}; }
    UnkSerialRefPointer_710101f680 end() { return {entries + count}; }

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
        for (UnkSerialRefPointer_710101f680 it = begin(); it != end(); ++it) {
            if ((*it).Get() == object) {
                Remove(keys[static_cast<u32>(it.pointer - entries)]);
                return;
            }
        }
    }
};

void fn_710101f770(UnkWeakList_l01f770* list, void* object) {
    if (object && list->count != 0)
        list->RemoveObject(object);
}
