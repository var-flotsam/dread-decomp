#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/snd/SoundHandle.h"
#include "types.h"

// A playing sound and the rumble started with it.
struct UnkSoundMapEntry {
    base::snd::SoundHandle sound;
    base::snd::SoundHandle rumble;
};

// Sounds kept in one array and their keys in a parallel one (unit 2625).
struct UnkSoundMap {
    u8 pad_0x0[0x10];
    UnkSoundMapEntry* entries;  // 0x10
    u64* keys;                  // 0x18
    u32 count;                  // 0x20

    // An entry: the map it is in and its place there.
    struct Iterator {
        UnkSoundMap* map;
        UnkSoundMapEntry* entry;

        bool operator!=(const Iterator& other) const { return entry != other.entry; }
        void operator++() { ++entry; }
        UnkSoundMapEntry& operator*() const { return *entry; }
    };

    Iterator begin() { return {this, entries}; }
    Iterator end() { return {this, entries + count}; }

    // The entry stored under `key`, or one past the last on a miss.
    UnkSoundMapEntry* Find(const u64& key) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &entries[i];
        return entries + count;
    }

    // The place of `key` among the keys, or their end on a miss.
    u64* FindKey(u64 key) {
        for (u32 i = 0; i < count; ++i) {
            if (keys[i] == key)
                return &keys[i];
        }
        return keys + count;
    }

    // Removes entry `i` by moving the last entry into its place.
    void EraseAt(u32 i) {
        UnkSoundMapEntry& entry = entries[i];
        if (i != count - 1) {
            entry = entries[count - 1];
            u32 last = count - 1;
            keys[i] = keys[last];
        }
        count = count - 1;
    }

    void Remove(u64 key) {
        u64* found = FindKey(key);
        if (found != keys + count)
            EraseAt(static_cast<u32>(found - keys));
    }
};
static_assert(__builtin_offsetof(UnkSoundMap, count) == 0x20, "layout");
