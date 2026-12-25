// sound::CSoundManager unit: removes the last handle to a playing sound from the list stored under the
// sound's key.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/snd/SoundHandle.h"
#include "game/CSwarmControllerComponent.h"
#include "game/UnkSoundHandleTable.h"
#include "types.h"

using base::global::CRntVector;
using base::snd::SoundHandle;

// The sound, as far as the key of the preset it plays.
struct UnkKeyedSound_l02576c {
    u8 pad_0x0[0x88];
    u64 key;  // 0x88
};

struct UnkSoundMap_l02576c {
    CRntVector<SoundHandle>* values;  // 0x0
    u64* keys;                        // 0x8
    u32 count;                        // 0x10

    CRntVector<SoundHandle>* End() { return &values[count]; }
    CRntVector<SoundHandle>* Find(UnkKeyedSound_l02576c* sound) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i] == sound->key)
                return &values[i];
        return End();
    }
    bool Has(UnkKeyedSound_l02576c* sound) { return Find(sound) != End(); }

    // The key's place in the arrays, or the count.
    u64 IndexOf(UnkKeyedSound_l02576c* sound) const {
        for (u64 i = 0; i < count; i++)
            if (keys[i] == sound->key)
                return i;
        return count;
    }
    CRntVector<SoundHandle>& At(UnkKeyedSound_l02576c* sound) { return values[IndexOf(sound)]; }
};

struct UnkSoundHolder_l02576c {
    u8 pad_0x0[0x68];
    UnkSoundMap_l02576c map;  // 0x68
};

// Element `i` of a list of handles.
static inline SoundHandle& HandleAt(CRntVector<SoundHandle>& list, u32 i) {
    return *reinterpret_cast<SoundHandle*>(
        fn_7100748064(reinterpret_cast<CRntVector<UnkShotWeakRef>*>(&list), i));
}

// Removes element `index`, moving the later ones down.
static inline void EraseAt(CRntVector<SoundHandle>& list, u32 index) {
    if (index < list.count) {
        for (u64 i = index; i < list.count - 1; ++i) {
            SoundHandle* at = &list.data[i];
            *at = at[1];
        }
        --list.count;
    }
}

struct UnkDropTarget;

void fn_710102576c(UnkDropTarget* self, SoundHandle handle) {
    UnkKeyedSound_l02576c* sound = reinterpret_cast<UnkKeyedSound_l02576c*>(Get(&handle));
    if (!sound)
        return;
    UnkSoundMap_l02576c& map = reinterpret_cast<UnkSoundHolder_l02576c*>(self)->map;
    if (!map.Has(sound))
        return;
    CRntVector<SoundHandle>& list = map.At(sound);
    s32 i = list.count;
    while (true) {
        if (i-- <= 0)
            return;
        SoundHandle entry = HandleAt(list, i);
        UnkSound* removed = Get(&handle);
        if (Get(&entry) == removed)
            break;
    }
    EraseAt(list, i);
}
