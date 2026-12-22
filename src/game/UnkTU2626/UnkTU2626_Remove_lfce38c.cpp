// Unit 2626: removes the entry holding the given sound from a keyed sound-handle table, moving the last
// entry into its place. Names and layouts are placeholders.
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "types.h"

inline UnkSound* base::snd::SoundHandle::Get() const {
    return ref && (ref->serial == serial) & (serial != -1) ? ref->object : nullptr;
}

// Sound handles kept in one array and their keys in a parallel one.
struct UnkKeyedSounds_lfce38c {
    u8 pad_0x0[0x10];
    base::snd::SoundHandle* handles;  // 0x10
    u64* keys;                        // 0x18
    u32 count;                        // 0x20

    // A position among the handles.
    struct Iterator {
        base::snd::SoundHandle* handle;

        bool operator!=(const Iterator& other) const { return handle != other.handle; }
        void operator++() { ++handle; }
        base::snd::SoundHandle& operator*() const { return *handle; }
    };

    Iterator begin() { return {handles}; }
    Iterator end() { return {handles + count}; }

    // Moves the last entry into the place of the erased one.
    void EraseAt(u32 index) {
        if (index != count - 1) {
            handles[index] = handles[count - 1];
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
};
static_assert(__builtin_offsetof(UnkKeyedSounds_lfce38c, count) == 0x20, "layout");

void fn_7100fce38c(UnkKeyedSounds_lfce38c* self, UnkSound* sound) {
    if (!sound)
        return;
    for (auto it = self->begin(); it != self->end(); ++it) {
        if ((*it).Get() == sound) {
            self->Remove(self->keys[static_cast<u32>(it.handle - self->handles)]);
            return;
        }
    }
}
