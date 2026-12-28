// Unit 2625 (sound::SGUISoundEventsSelector): stops the GUI's sounds. With `all`, stops every entry's two
// sounds and empties the map; otherwise drops the entries whose sound is gone or done, their keys collected
// first in a function-local static array.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkAtExit.h"
#include "base/global/CRntVector.h"
#include "base/snd/SoundHandle.h"
#include "game/UnkTU101.h"
#include "game/UnkTU50.h"
#include "game/UnkTU83.h"
#include "game/sound/SGUISoundEventsSelector.h"
#include "types.h"

struct UnkRumbleEffect_l073f48;

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

struct UnkSoundObject_lfca550 {
    u8 pad_0x0[0x119];
    bool done;  // 0x119
};

// The slot a handle names, as this unit reads it.
struct UnkSoundSlot_lfca550 {
    void* object;
    s64 serial;
};

// What a handle names while its slot still has the handle's serial; null otherwise.
static inline void* HandleObject_lfca550(const base::snd::SoundHandle* handle) {
    const UnkSoundSlot_lfca550* slot = reinterpret_cast<const UnkSoundSlot_lfca550*>(handle->ref);
    if (!slot)
        return nullptr;
    // Both tests are evaluated.
    const bool valid = (handle->serial != -1) & (slot->serial == handle->serial);
    return valid ? slot->object : nullptr;
}

struct UnkSoundMapEntry_lfca550 {
    base::snd::SoundHandle sound;
    base::snd::SoundHandle field_0x10;
};

// A map of entries with a parallel key array.
struct UnkSoundMap_lfca550 {
    void** vtable;
    void** vtable_8;
    UnkSoundMapEntry_lfca550* entries;  // 0x10
    u64* keys;                          // 0x18
    u32 count;                          // 0x20

    // An entry's place: the map and the entry.
    struct Iterator {
        UnkSoundMap_lfca550* map;
        UnkSoundMapEntry_lfca550* entry;

        bool operator!=(const Iterator& other) const { return map != other.map || entry != other.entry; }
        void operator++() { ++entry; }
        u32 Index() const { return entry - map->entries; }
        const u64& Key() const { return map->keys[Index()]; }
    };

    Iterator begin() { return {this, entries}; }
    Iterator end() { return {this, entries + count}; }

    // The entry with `key`, or end().
    Iterator Find(const u64& key) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i] == key)
                return {this, &entries[i]};
        return end();
    }

    // Removes the entry at `it`, moving the last one into its place.
    void Erase(const Iterator& it) {
        u32 index = it.Index();
        UnkSoundMapEntry_lfca550& entry = entries[index];
        if (index != count - 1) {
            entry = entries[count - 1];
            u32 last = count - 1;
            keys[index] = keys[last];
        }
        count = count - 1;
    }
};

// The function-local static (the keys to remove) and its guard.
struct UnkRemovedStatic_lfca550 {
    u64 guard;
    u8 pad_0x8[0x50];
    base::global::CRntVector<u64> removed;  // 0x58
};
extern UnkRemovedStatic_lfca550 g_unk_71729f0310 __attribute__((visibility("hidden")));

void fn_7100fca550(UnkSoundMap_lfca550* self, bool all) {
    if (all) {
        const UnkSoundMapEntry_lfca550* end = self->entries + self->count;
        for (const UnkSoundMapEntry_lfca550* it = self->entries; it != end; ++it) {
            const UnkSoundMapEntry_lfca550 entry = *it;
            if (void* sound = HandleObject_lfca550(&entry.sound))
                fn_7100105034(sound);
            if (void* effect = HandleObject_lfca550(&entry.field_0x10))
                fn_7100071e9c(static_cast<UnkRumbleEffect_l073f48*>(effect));
        }
        self->count = 0;
        return;
    }
    UnkRemovedStatic_lfca550* state = &g_unk_71729f0310;
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&state->guard), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&state->guard)) {
            new (&state->removed) base::global::CRntVector<u64>(0xf);
            fn_7100000250(reinterpret_cast<void (*)(void*)>(fn_7100fca440), &state->removed, g_unk_7101a19000);
            __cxa_guard_release(&state->guard);
        }
    }
    base::global::CRntVector<u64>& removed = state->removed;

    removed.count = 0;
    for (auto it = self->begin(), end = self->end(); it != end; ++it) {
        UnkSoundObject_lfca550* sound = static_cast<UnkSoundObject_lfca550*>(HandleObject_lfca550(&it.entry->sound));
        if (!sound || sound->done)
            removed.PushBack(it.Key());
    }
    for (u32 i = 0; i < removed.count; ++i) {
        auto found = self->Find(*fn_71000d3b38(&removed, i));
        if (found != self->end())
            self->Erase(found);
    }
}
