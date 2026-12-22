// sound::SGUISoundEventsSelector's unit: forgets the playing event whose sound is the given one, moving
// the last entry into its place. Names and layouts are placeholders.
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "types.h"

using base::snd::SoundHandle;

// The sound a handle names while its slot still has the handle's count.
inline UnkSound* base::snd::SoundHandle::Get() const {
    if (ref && ref->serial == serial && serial != -1)
        return ref->object;
    return nullptr;
}

// A playing sound and the rumble started with it.
struct UnkPlayingEvent_lfcabdc {
    SoundHandle sound;
    SoundHandle rumble;
};

// The sounds playing, by key: two parallel arrays.
struct UnkPlayingEvents_lfcabdc {
    u8 pad_0x0[0x10];
    UnkPlayingEvent_lfcabdc* values;  // 0x10
    u64* keys;                        // 0x18
    u32 count;                        // 0x20

    // A position among the events.
    struct Iterator {
        UnkPlayingEvent_lfcabdc* event;

        bool operator!=(const Iterator& other) const { return event != other.event; }
        void operator++() { ++event; }
        UnkPlayingEvent_lfcabdc& operator*() const { return *event; }
    };

    Iterator begin() { return {values}; }
    Iterator end() { return {values + count}; }

    // Moves the last entry into the place of the erased one.
    void EraseAt(u32 index) {
        if (index != count - 1) {
            values[index] = values[count - 1];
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
static_assert(__builtin_offsetof(UnkPlayingEvents_lfcabdc, count) == 0x20, "layout");

void fn_7100fcabdc(UnkPlayingEvents_lfcabdc* self, UnkSound* sound) {
    if (!sound)
        return;
    for (auto it = self->begin(); it != self->end(); ++it) {
        if ((*it).sound.Get() == sound) {
            self->Remove(self->keys[static_cast<u32>(it.event - self->values)]);
            return;
        }
    }
}
