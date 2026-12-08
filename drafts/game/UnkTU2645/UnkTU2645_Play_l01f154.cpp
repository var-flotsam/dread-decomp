// Unit 2645 (tools/tu_map.py): plays a sound from a description through a sound player, one sound per
// path: an existing handle for the path is returned, a new one is kept in the player's map (grown through
// its allocator) and its sound is registered. Names and layouts are placeholders.
#include <string.h>

#include "base/global/CFilePathStrId.h"
#include "base/snd/CSoundSystem.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "game/UnkTU101.h"
#include "game/UnkTU23.h"
#include "game/sound/UnkSoundDesc.h"
#include "types.h"

using base::snd::SoundHandle;

inline UnkSound* base::snd::SoundHandle::Get() const { if (ref && ref->serial == serial && serial != -1) return ref->object; return nullptr; }

struct UnkAllocator_l01f154 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void* Alloc(u64 size, u32 align, u32 flags);  // 0x40
    virtual void Free(void* ptr);                          // 0x48
};

// The player's sounds, keyed by their path's key.
struct UnkSoundPlayer_l01f154 {
    u8 pad_0x0[0x8];
    u64 field_0x8;
    SoundHandle* sounds;  // 0x10
    u64* keys;            // 0x18
    u32 count;            // 0x20
    u32 capacity;         // 0x24
    u32 growth;           // 0x28
    u32 alloc_flags;      // 0x2c
    UnkAllocator_l01f154* allocator;  // 0x30

    SoundHandle* Find(u64 key) {
        u32 i = 0;
        for (; i < count; ++i) {
            if (keys[i] == key)
                return &sounds[i];
        }
        return &sounds[i];
    }

    SoundHandle& At(u64 key) {
        u32 i = 0;
        for (; i < count; ++i) {
            if (keys[i] == key)
                break;
        }
        return sounds[i];
    }
};

base::snd::SoundHandle fn_710101f154(void* player, const u32* params) {
    UnkSoundPlayer_l01f154* self = static_cast<UnkSoundPlayer_l01f154*>(player);
    u64 key = reinterpret_cast<const UnkInlineSoundDesc*>(params)->path.data->Key();
    if (self->Find(key) != &self->sounds[self->count])
        return self->At(key);
    SoundHandle handle = fn_71001080b0(g_unk_7101d4d820, reinterpret_cast<const UnkSoundRequest_b50*>(params));
    if (handle.Get() == g_unk_7108b6c460.Get())
        return handle;
    u32 n = self->count;
    if (n == self->capacity) {
        u32 new_capacity = self->growth + n;
        if (n < new_capacity) {
            SoundHandle* new_sounds = static_cast<SoundHandle*>(
                self->allocator->Alloc(u64(new_capacity) * sizeof(SoundHandle), 8, self->alloc_flags));
            u64* new_keys =
                static_cast<u64*>(self->allocator->Alloc(u64(new_capacity) * sizeof(u64), 8, self->alloc_flags));
            if (self->sounds) {
                SoundHandle* src = self->sounds;
                SoundHandle* dst = new_sounds;
                for (u32 i = 0; i < self->count; ++i)
                    *dst++ = *src++;
                self->allocator->Free(self->sounds);
            }
            if (self->keys) {
                memcpy(new_keys, self->keys, u64(self->count) * sizeof(u64));
                self->allocator->Free(self->keys);
            }
            self->sounds = new_sounds;
            self->keys = new_keys;
            self->capacity = new_capacity;
        }
    }
    self->keys[self->count] = key;
    self->sounds[self->count] = handle;
    ++self->count;
    fn_7100106024(handle.Get(), &self->field_0x8);
    return handle;
}
