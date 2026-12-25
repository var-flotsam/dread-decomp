// Unit 2645: plays a sound from a description through a sound player, one sound per path: the handle
// the player holds for the path is returned, else a new sound is started, kept in the player's map (grown
// through its allocator) and given the player's +0x8 value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cstring>

#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/snd/CSoundSystem.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "game/UnkTU101.h"
#include "game/UnkTU23.h"
#include "game/UnkTU2645.h"
#include "game/sound/UnkSoundDesc.h"
#include "types.h"

using base::snd::SoundHandle;

// The sound a handle names while its slot still has the handle's count.
static inline UnkSound* SoundOf(const SoundHandle& handle) {
    base::snd::SoundSlot* ref = handle.ref;
    if (ref && ((handle.serial != -1) & (ref->serial == handle.serial)))
        return ref->object;
    return nullptr;
}

// The same for the empty handle, whose serial is compared first.
static inline UnkSound* EmptySound(const SoundHandle& handle) {
    base::snd::SoundSlot* ref = handle.ref;
    if (ref && ((ref->serial == handle.serial) & (handle.serial != -1)))
        return ref->object;
    return nullptr;
}

// Handles of the sounds started, and their paths' keys, in two arrays of one count.
struct UnkSoundMap_l01f154 {
    SoundHandle* handles;
    u64* keys;
    u32 count;     // 0x10
    u32 capacity;  // 0x14
    u32 step;      // 0x18
    u32 flags;     // 0x1c
    base::IAllocator* allocator;  // 0x20

    SoundHandle* End() { return &handles[count]; }
    SoundHandle* Find(u64 key) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &handles[i];
        return End();
    }
    bool Has(u64 key) { return Find(key) != End(); }
    SoundHandle& At(u64 key) {
        u64 i = 0;
        while (i < count && keys[i] != key)
            ++i;
        return handles[i];
    }

    void Reserve(u32 n) {
        if (count >= n)
            return;
        SoundHandle* new_handles =
            static_cast<SoundHandle*>(allocator->Allocate((u64)n * sizeof(SoundHandle), 8, flags));
        u64* new_keys = static_cast<u64*>(allocator->Allocate((u64)n * sizeof(u64), 8, flags));
        if (SoundHandle* old = handles) {
            SoundHandle* dst = new_handles;
            for (u32 i = 0; i < count; ++i, ++old, ++dst)
                *dst = *old;
            allocator->Free(handles);
        }
        if (keys) {
            memcpy(new_keys, keys, (u64)count * sizeof(u64));
            allocator->Free(keys);
        }
        handles = new_handles;
        keys = new_keys;
        capacity = n;
    }

    void Add(u64 key, const SoundHandle& handle) {
        if (count == capacity)
            Reserve(capacity + step);
        keys[count] = key;
        handles[count] = handle;
        ++count;
    }
};

struct UnkSoundPlayer_l01f154 {
    u64 field_0x0;
    u64 field_0x8;
    UnkSoundMap_l01f154 sounds;  // 0x10
};

base::snd::SoundHandle fn_710101f154(void* player, const u32* params) {
    UnkSoundPlayer_l01f154* self = static_cast<UnkSoundPlayer_l01f154*>(player);
    u64 key = reinterpret_cast<const UnkInlineSoundDesc*>(params)->path.data->Key();
    if (self->sounds.Has(key))
        return self->sounds.At(key);
    SoundHandle handle =
        fn_71001080b0(g_unk_7101d4d820, reinterpret_cast<const UnkSoundRequest_b50*>(params));
    if (SoundOf(handle) != EmptySound(g_unk_7108b6c460)) {
        self->sounds.Add(key, handle);
        fn_7100106024(SoundOf(handle), &self->field_0x8);
    }
    return handle;
}
