// sound::SGUISoundEventsSelector's unit: plays a sound event once per key. A key already playing gives back
// its sound; otherwise the sound (and its rumble, if the event has one) is started and recorded under the key.
// Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/input/UnkRumbleManager.h"
#include "base/snd/CSoundSystem.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "game/UnkHandle.h"
#include "game/UnkTU101.h"
#include "game/UnkTU23.h"
#include "types.h"

using base::input::UnkRumbleManager;
using base::snd::SoundHandle;

struct UnkTunableRumble_l074c60;
UnkHandle fn_7100074c60(UnkRumbleManager* self, const UnkTunableRumble_l074c60* rumble);

// The sound a handle names while its slot still has the handle's count.
inline UnkSound* base::snd::SoundHandle::Get() const {
    if (ref && ref->serial == serial && serial != -1)
        return ref->object;
    return nullptr;
}

// The event's description, as far as this function reads it.
struct UnkSoundEventDesc_lfca8cc {
    u8 pad_0x0[0x30];
    u64 key;  // 0x30
};

struct UnkSoundEvent_lfca8cc {
    u8 pad_0x0[0x20];
    UnkSoundEventDesc_lfca8cc* desc;  // 0x20
    u8 pad_0x28[0x46];
    bool has_rumble;  // 0x6e
};

// A playing sound and the rumble started with it.
struct UnkPlayingEvent_lfca8cc {
    SoundHandle sound;
    UnkHandle rumble;
};

// The sounds playing, by key: two parallel arrays.
struct UnkPlayingEvents_lfca8cc {
    u8 pad_0x0[8];
    u8 owner[8];                      // 0x8
    UnkPlayingEvent_lfca8cc* values;  // 0x10
    u64* keys;                        // 0x18
    u32 count;                        // 0x20
    u32 capacity;                     // 0x24
    u32 step;                         // 0x28
    u32 alloc_flags;                  // 0x2c
    base::IAllocator* allocator;      // 0x30

    UnkPlayingEvent_lfca8cc* Find(u64 key) {
        for (u32 i = 0; i < count; i++)
            if (keys[i] == key)
                return &values[i];
        return &values[count];
    }

    bool Contains(u64 key) { return Find(key) != &values[count]; }

    // The key's place in the arrays, or the count.
    u64 IndexOf(u64 key) const {
        for (u64 i = 0; i < count; i++)
            if (keys[i] == key)
                return i;
        return count;
    }

    UnkPlayingEvent_lfca8cc& Get(u64 key) { return values[IndexOf(key)]; }
};

SoundHandle fn_7100fca8cc(void* player, const u32* params) {
    UnkPlayingEvents_lfca8cc* self = static_cast<UnkPlayingEvents_lfca8cc*>(player);
    const UnkSoundEvent_lfca8cc* event = reinterpret_cast<const UnkSoundEvent_lfca8cc*>(params);
    u64 key = event->desc->key;
    if (self->Contains(key))
        return self->Get(key).sound;

    SoundHandle sound = fn_71001080b0(g_unk_7101d4d820, reinterpret_cast<const UnkSoundRequest_b50*>(event));
    UnkHandle rumble = {nullptr, ~0ull};
    if (event->has_rumble) {
        if (!g_unk_7101d47348) {
            UnkRumbleManager* manager =
                static_cast<UnkRumbleManager*>(AllocateObject(sizeof(UnkRumbleManager), 0x3f));
            fn_71000733e4(manager);
            g_unk_7101d47348 = manager;
        }
        rumble = fn_7100074c60(g_unk_7101d47348, reinterpret_cast<const UnkTunableRumble_l074c60*>(event));
    }
    if (sound.Get() == g_unk_7108b6c460.Get())
        return g_unk_7108b6c460;

    u32 n = self->count;
    if (n == self->capacity) {
        u32 grown = n + self->step;
        if (n < grown) {
            base::IAllocator* allocator = self->allocator;
            UnkPlayingEvent_lfca8cc* values = static_cast<UnkPlayingEvent_lfca8cc*>(
                allocator->Allocate(grown * sizeof(UnkPlayingEvent_lfca8cc), 8, self->alloc_flags));
            u64* keys = static_cast<u64*>(
                self->allocator->Allocate(grown * sizeof(u64), 8, self->alloc_flags));
            if (self->values) {
                UnkPlayingEvent_lfca8cc* src = self->values;
                UnkPlayingEvent_lfca8cc* dst = values;
                for (u32 i = 0; i < self->count; i++)
                    *dst++ = *src++;
                self->allocator->Free(self->values);
            }
            if (self->keys) {
                __builtin_memcpy(keys, self->keys, self->count * sizeof(u64));
                self->allocator->Free(self->keys);
            }
            n = self->count;
            self->values = values;
            self->keys = keys;
            self->capacity = grown;
        }
    }
    self->keys[n] = key;
    UnkPlayingEvent_lfca8cc& entry = self->values[self->count];
    entry.sound = sound;
    entry.rumble = rumble;
    self->count++;
    fn_7100106024(sound.Get(), self->owner);
    return g_unk_7108b6c460;
}
