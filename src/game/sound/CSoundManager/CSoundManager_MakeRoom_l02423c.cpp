// sound::CSoundManager unit: whether a preset may start another sound. Its playing sounds must all be
// loud enough, and at the preset's limit the loudest one is faded out and dropped.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <float.h>

#include "base/global/CRntVector.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/UnkSound.h"
#include "game/UnkSoundHandleTable.h"
#include "game/UnkTU101.h"
#include "game/sound/CSoundManager.h"
#include "types.h"

using base::global::CRntVector;
using base::snd::SoundHandle;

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

    // The key's place in the arrays, or the count.
    u64 IndexOf(UnkAudioPreset_b0038* preset) const {
        for (u64 i = 0; i < count; i++)
            if (keys[i] == preset->key)
                return i;
        return count;
    }
    CRntVector<SoundHandle>& At(UnkAudioPreset_b0038* preset) { return values[IndexOf(preset)]; }
};

struct UnkSoundHolder_l02423c {
    u8 pad_0x0[0x68];
    UnkSoundMap_l02423c map;  // 0x68
};

struct UnkDropTarget;
void fn_710102576c(UnkDropTarget* self, SoundHandle handle);

// The sound's volume; the largest float when the handle no longer plays.
static inline f32 Volume(const SoundHandle& handle) {
    UnkSound* sound = Get(&handle);
    return sound ? reinterpret_cast<UnkPlayingSound_l02423c*>(sound)->volume : FLT_MAX;
}

bool fn_710102423c(UnkDropTarget* self, UnkAudioPreset_b0038* preset) {
    if (!preset)
        return false;
    UnkSoundMap_l02423c& map = reinterpret_cast<UnkSoundHolder_l02423c*>(self)->map;
    if (!map.Has(preset))
        return true;
    CRntVector<SoundHandle>& list = map.At(preset);
    f32 min_volume = preset->min_volume;
    if (min_volume >= 0.0f && list.count != 0) {
        f32 quietest = FLT_MAX;
        for (const SoundHandle& handle : list) {
            f32 volume = Volume(handle);
            quietest = volume < quietest ? volume : quietest;
        }
        if (quietest < min_volume)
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
    UnkSound* sound = Get(&loudest);
    if (!sound)
        return false;
    fn_7100105a80(sound, 0.2f, 0.0f);
    fn_710102576c(self, loudest);
    return true;
}
