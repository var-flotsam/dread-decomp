// Unit 2625 (sound::SGUISoundEventsSelector): drops from the GUI's sound map every entry whose sound no
// longer resolves to anything but what the empty handle does, their keys collected first in a function-local
// static array. Names and layouts are placeholders.
#include <new>

#include "base/UnkAtExit.h"
#include "base/global/CRntVector.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "game/UnkTU101.h"
#include "game/sound/SGUISoundEventsSelector.h"
#include "types.h"

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

inline UnkSound* base::snd::SoundHandle::Get() const {
    if (ref && ref->serial == serial && serial != -1)
        return ref->object;
    return nullptr;
}

// What a map entry's handle names while its slot still has the handle's serial; null otherwise.
static inline UnkSound* HandleObject_lfca0f0(const base::snd::SoundHandle* handle) {
    if (!handle->ref)
        return nullptr;
    // Both tests are evaluated.
    const bool valid = (handle->serial != -1) & (handle->ref->serial == handle->serial);
    return valid ? handle->ref->object : nullptr;
}

struct UnkSoundMapEntry_lfca0f0 {
    base::snd::SoundHandle sound;
    base::snd::SoundHandle field_0x10;
};

// A map of entries with a parallel key array.
struct UnkSoundMap_lfca0f0 {
    void** vtable;
    void** vtable_8;
    UnkSoundMapEntry_lfca0f0* entries;  // 0x10
    u64* keys;                          // 0x18
    u32 count;                          // 0x20

    // An entry's place: the map and the entry.
    struct Iterator {
        UnkSoundMap_lfca0f0* map;
        UnkSoundMapEntry_lfca0f0* entry;

        bool operator!=(const Iterator& other) const { return map != other.map || entry != other.entry; }
        void operator++() { ++entry; }
        u32 Index() const { return entry - map->entries; }
        const u64& Key() const { return map->keys[Index()]; }
    };

    Iterator begin() { return {this, entries}; }
    Iterator end() { return {this, entries + count}; }

    // The entry with `key`, or one past the last.
    UnkSoundMapEntry_lfca0f0* Find(const u64& key) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &entries[i];
        return &entries[count];
    }

    // Removes the entry at `it`, moving the last one into its place.
    void Erase(UnkSoundMapEntry_lfca0f0* it) {
        u32 index = it - entries;
        UnkSoundMapEntry_lfca0f0& entry = entries[index];
        if (index != count - 1) {
            entry = entries[count - 1];
            u32 last = count - 1;
            keys[index] = keys[last];
        }
        count = count - 1;
    }
};

// The function-local static (the keys to remove) and its guard.
struct UnkRemovedStatic_lfca0f0 {
    u64 guard;
    u8 pad_0x8[0x30];
    base::global::CRntVector<u64> removed;  // 0x38
};
extern UnkRemovedStatic_lfca0f0 g_unk_71729f0308 __attribute__((visibility("hidden")));

void fn_7100fca0f0(UnkStateSink* sink) {
    UnkSoundMap_lfca0f0* self = reinterpret_cast<UnkSoundMap_lfca0f0*>(sink);
    UnkRemovedStatic_lfca0f0* state = &g_unk_71729f0308;
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&state->guard), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&state->guard)) {
            new (&state->removed) base::global::CRntVector<u64>(0xf);
            fn_7100000250(reinterpret_cast<void (*)(void*)>(fn_7100fca440), &state->removed, g_unk_7101a19000);
            __cxa_guard_release(&state->guard);
        }
    }
    base::global::CRntVector<u64>& removed = state->removed;

    removed.Clear();
    for (auto it = self->begin(), end = self->end(); it != end; ++it) {
        if (HandleObject_lfca0f0(&it.entry->sound) == g_unk_7108b6c460.Get())
            removed.PushBack(it.Key());
    }
    for (const u64& key : removed) {
        UnkSoundMapEntry_lfca0f0* found = self->Find(key);
        if (found != &self->entries[self->count])
            self->Erase(found);
    }
}
