// sound::CSoundManager unit: whether a preset may start another sound. Its playing sounds must all be
// loud enough, and at the preset's limit the loudest one is faded out and dropped. Names and layouts
// are placeholders.
#include <float.h>

#include "base/global/CRntVector.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "base/snd/UnkSound.h"
#include "game/UnkTU101.h"
#include "game/sound/CSoundManager.h"
#include "types.h"

using base::global::CRntVector;
using base::snd::SoundHandle;

// The handle's sound, testing the empty count before the slot's: not the order SoundHandle::Get() has.
static inline UnkSound* SoundOf_l02423c(const SoundHandle& handle) {
    if (handle.ref && handle.serial != -1 && handle.ref->serial == handle.serial)
        return handle.ref->object;
    return nullptr;
}

struct UnkAudioPreset_b0038 {
    u8 pad_0x0[0x58];
    u64 key;  // 0x58
    u8 pad_0x60[0x578 - 0x60];
    s32 max_sounds;  // 0x578
    f32 min_volume;  // 0x57c
};

// The playing sound, as far as its volume.
struct UnkPlayingSound_l02423c {
    u8 pad_0x0[0x108];
    f32 volume;  // 0x108
};

struct UnkSoundMap_l02423c {
    CRntVector<SoundHandle>* values;  // 0x0
    u64* keys;                        // 0x8
    u32 count;                        // 0x10

    CRntVector<SoundHandle>* End() { return &values[count]; }
    CRntVector<SoundHandle>* Find(UnkAudioPreset_b0038* preset) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i] == preset->key)
                return &values[i];
        return End();
    }
    bool Has(UnkAudioPreset_b0038* preset) { return Find(preset) != End(); }
    CRntVector<SoundHandle>& At(UnkAudioPreset_b0038* preset) {
        u64 i = 0;
        while (i < count && keys[i] != preset->key)
            ++i;
        return values[i];
    }
};

struct UnkSoundHolder_l02423c {
    u8 pad_0x0[0x68];
    UnkSoundMap_l02423c map;  // 0x68
};

void fn_710102576c(UnkDropTarget* self, SoundHandle handle);

// The sound's volume; the largest float when the handle no longer plays.
static inline f32 Volume(const SoundHandle& handle) {
    UnkSound* sound = SoundOf_l02423c(handle);
    return sound ? reinterpret_cast<UnkPlayingSound_l02423c*>(sound)->volume : FLT_MAX;
}

bool fn_710102423c(UnkDropTarget* self, UnkAudioPreset_b0038* preset) {
    if (!preset)
        return false;
    UnkSoundMap_l02423c& map = reinterpret_cast<UnkSoundHolder_l02423c*>(self)->map;
    if (!map.Has(preset))
        return true;
    CRntVector<SoundHandle>& list = map.At(preset);
    if (preset->min_volume >= 0.0f && list.count != 0) {
        f32 quietest = FLT_MAX;
        const SoundHandle* it = list.data;
        const SoundHandle* end = it + list.count;
        do {
            f32 volume = Volume(*it++);
            quietest = volume < quietest ? volume : quietest;
        } while (it != end);
        if (quietest < preset->min_volume)
            return false;
    }

    s32 limit = preset->max_sounds;
    if (limit < 1 || limit > static_cast<s32>(list.count))
        return true;

    SoundHandle loudest = g_unk_7108b6c460;
    f32 loudest_volume = -FLT_MAX;
    for (SoundHandle handle : list) {
        f32 volume = Volume(handle);
        if (volume > loudest_volume) {
            loudest_volume = volume;
            loudest = handle;
        }
    }
    UnkSound* sound = SoundOf_l02423c(loudest);
    if (!sound)
        return false;
    fn_7100105a80(sound, 0.2f, 0.0f);
    fn_710102576c(self, loudest);
    return true;
}
