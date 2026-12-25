// sound::CSoundManager unit: for the entry stored under a preset's key, passes each live sound
// handle's sound to fn_7100105a80 with the two given floats.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/snd/UnkSound.h"
#include "game/sound/CSoundManager.h"
#include "types.h"

struct UnkSoundRecord_l025628 {
    UnkSound* sound;  // 0x0
    u64 serial;       // 0x8
};

struct UnkSoundRef_l025628 {
    UnkSoundRecord_l025628* record;  // 0x0
    u64 serial;                      // 0x8

    UnkSound* Get() const {
        if (record && serial != ~0ull && record->serial == serial)
            return record->sound;
        return nullptr;
    }
};

// Walks the handles whose sound is still alive.
struct UnkLiveSoundIterator_l025628 {
    UnkSoundRef_l025628* current;
    UnkSoundRef_l025628* end;

    // Moves on to the next live handle, the current one included; false when there is none.
    bool FindLive() {
        for (; current != end; ++current) {
            if (current->Get())
                return true;
        }
        return false;
    }
    UnkSound* operator*() const { return current->Get(); }
    void operator++() { ++current; }
};

struct UnkSoundSlot_l025628 {
    UnkSoundRef_l025628* refs;  // 0x0
    u32 count;                  // 0x8
    u8 pad_0xc[0x1c];

    UnkLiveSoundIterator_l025628 Live() { return {refs, refs + count}; }
};

struct UnkDropTarget;

struct UnkSoundMap_l025628 {
    UnkSoundSlot_l025628* values;  // 0x0
    u64* keys;                     // 0x8
    u32 count;                     // 0x10

    UnkSoundSlot_l025628* End() { return &values[count]; }
    UnkSoundSlot_l025628* Find(UnkAudioPreset_b0038* preset) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i] == preset->key)
                return &values[i];
        return End();
    }
    bool Has(UnkAudioPreset_b0038* preset) { return Find(preset) != End(); }
    UnkSoundSlot_l025628& At(UnkAudioPreset_b0038* preset) {
        u64 i = 0;
        while (i < count && keys[i] != preset->key)
            ++i;
        return values[i];
    }
};

struct UnkSoundHolder_l025628 {
    u8 pad_0x0[0x68];
    UnkSoundMap_l025628 map;  // 0x68
};

void fn_7101025628(UnkDropTarget* self, UnkAudioPreset_b0038* preset, f32 blend, f32 start) {
    if (!preset)
        return;
    UnkSoundMap_l025628& map = reinterpret_cast<UnkSoundHolder_l025628*>(self)->map;
    if (!map.Has(preset))
        return;
    for (UnkLiveSoundIterator_l025628 it = map.At(preset).Live(); it.FindLive(); ++it)
        fn_7100105a80(*it, blend, start);
}
