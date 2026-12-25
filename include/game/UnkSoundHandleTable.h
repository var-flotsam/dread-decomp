#pragma once

// A table of sound handles kept by key, as units 2626 and 2645 sweep theirs (fn_7100fcd7f0, fn_710101e7d8).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "types.h"

// The sound an entry's handle names, if it is still the one the handle was made for.
static inline UnkSound* Get(const base::snd::SoundHandle* handle) {
    if (!handle->ref)
        return nullptr;
    const bool valid = (handle->serial != -1) & (handle->ref->serial == handle->serial);
    return valid ? handle->ref->object : nullptr;
}

// The sound a handle names while it is still the one the handle was made for.
static inline UnkSound* Resolve(const base::snd::SoundHandle& handle) {
    if (handle.ref && handle.ref->serial == handle.serial && handle.serial != -1)
        return handle.ref->object;
    return nullptr;
}

// Sound handles kept in one array and their keys in a parallel one.
struct UnkSoundHandleTable {
    u8 pad_0x0[0x10];
    base::snd::SoundHandle* handles;  // 0x10
    u64* keys;                        // 0x18
    u32 count;                        // 0x20

    // An entry: the table it is in and its handle there.
    struct Iterator {
        UnkSoundHandleTable* table;
        base::snd::SoundHandle* handle;

        base::snd::SoundHandle& operator*() const { return *handle; }
    };

    Iterator begin() { return {this, handles}; }
    Iterator end() { return {this, handles + count}; }

    // The handle stored under `key`, or one past the last on a miss.
    base::snd::SoundHandle* Find(const u64& key) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &handles[i];
        return handles + count;
    }

    // Removes entry `i` by moving the last entry into its place.
    void EraseAt(u32 i) {
        base::snd::SoundHandle& handle = handles[i];
        if (i != count - 1) {
            handle = handles[count - 1];
            u32 last = count - 1;
            keys[i] = keys[last];
        }
        count = count - 1;
    }
};

// Removes the entries stored under `keys`.
static inline void RemoveKeys(UnkSoundHandleTable* table, const base::global::CRntVector<u64>& keys) {
    for (const u64& key : keys) {
        base::snd::SoundHandle* found = table->Find(key);
        if (found != table->handles + table->count)
            table->EraseAt(found - table->handles);
    }
}
