#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// The sound a handle names, as far as fn_7100fcdbb8 and fn_710101eba0 read it.
struct UnkSweptSound {
    u8 pad_0x0[0x119];
    bool finished;  // 0x119
};

struct UnkSweptSoundRef {
    UnkSweptSound* object;
    s64 serial;
};

// In base::snd::SoundHandle's layout; that one's Get makes the same tests in another order.
struct UnkSweptSoundHandle {
    UnkSweptSoundRef* ref;
    s64 serial;

    // The sound while it is still the one the handle was made for.
    UnkSweptSound* Get() const {
        if (ref && serial != -1 && ref->serial == serial)
            return ref->object;
        return nullptr;
    }
};

// Sound handles kept in one array and their keys in a parallel one, as units 2626 and 2645 sweep them (fn_7100fcdbb8,
// fn_710101eba0). The Find of game/UnkSoundHandleTable.h's table returns a handle, and it erases by index.
struct UnkSweptSoundTable {
    u8 pad_0x0[0x10];
    UnkSweptSoundHandle* handles;  // 0x10
    u64* keys;                     // 0x18
    u32 count;                     // 0x20

    // An entry: the table it is in and its handle there.
    struct Iterator {
        UnkSweptSoundTable* table;
        UnkSweptSoundHandle* handle;

        bool operator!=(const Iterator& other) const { return table != other.table || handle != other.handle; }
        void operator++() { ++handle; }
        UnkSweptSoundHandle& operator*() const { return *handle; }
        u32 Index() const { return handle - table->handles; }
        const u64& Key() const { return table->keys[Index()]; }
    };

    Iterator begin() { return {this, handles}; }
    Iterator end() { return {this, handles + count}; }

    // The entry stored under `key`, or end() on a miss.
    Iterator Find(const u64& key) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i] == key)
                return {this, &handles[i]};
        return end();
    }

    // Removes an entry by moving the last entry into its place.
    void Erase(const Iterator& it) {
        u32 i = it.Index();
        UnkSweptSoundHandle& handle = handles[i];
        if (i != count - 1) {
            handle = handles[count - 1];
            u32 last = count - 1;
            keys[i] = keys[last];
        }
        count = count - 1;
    }
};
