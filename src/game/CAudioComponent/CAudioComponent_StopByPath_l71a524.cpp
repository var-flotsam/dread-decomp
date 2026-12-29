// CAudioComponent's unit: stopping every sound slot whose file-path id is `*path`. Each one fades its
// sound out (fn_7100105a80) and its fader too (fn_7100072328, or fn_7100d7c604 on the owner when it has
// none), then leaves the slot array, and the live sound count drops.
#include <new>

#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "base/snd/UnkSound.h"
#include "game/AudioSoundSlots.h"
#include "game/CAudioComponent.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU50.h"
#include "types.h"

struct UnkAudioFadeRef_l71a524 {
    void* fader;
    s64 serial;
};

// A handle on a fader: current while its serial is the block's.
struct UnkAudioFadeHandle_l71a524 {
    UnkAudioFadeRef_l71a524* ref;
    s64 serial;

    void* Get() const {
        if (!ref || ref->serial != serial || serial == -1)
            return nullptr;
        return ref->fader;
    }
};

// Whether a time is within a thousandth of `other`.
static inline bool IsNearly(f32 time, f32 other) {
    return time - 0.001f <= other && time + 0.001f >= other;
}

// A sound slot of the component (0xd0 bytes): copied with fn_710071faf4, released with fn_710071f878.
struct UnkAudioStopSound_l71a524 {
    u8 pad_0x0[0x28];
    u64 path;  // 0x28: the sound's file-path id
    u8 pad_0x30[0x58 - 0x30];
    f32 fade_time;  // 0x58
    u8 pad_0x5c[0x76 - 0x5c];
    bool field_0x76;
    u8 pad_0x77;
    base::snd::SoundHandle handle;             // 0x78
    UnkAudioFadeHandle_l71a524 fader;  // 0x88
    u8 pad_0x98[0xc0 - 0x98];
    bool stopping;  // 0xc0: set once the slot is told to stop
    u8 pad_0xc1[0xd0 - 0xc1];

    UnkAudioStopSound_l71a524(UnkAudioStopSound_l71a524&& other) {
        fn_710071faf4(reinterpret_cast<UnkStruct_710071faf4*>(this),
                      reinterpret_cast<const UnkStruct_710071faf4*>(&other));
    }
    ~UnkAudioStopSound_l71a524() { fn_710071f878(reinterpret_cast<UnkAudioSound_ovb0015*>(this)); }

    // Whether the slot's sound already fades out over (about) this time, a time that is not zero.
    bool IsFadingOver(f32 fade) const {
        return stopping && handle.Get() && !IsNearly(fade, 0.0f) && IsNearly(fade, handle.Get()->field_0x100);
    }
};
static_assert(sizeof(UnkAudioStopSound_l71a524) == 0xd0, "UnkAudioStopSound_l71a524 layout");

// The component's array of sound slots (a base::global::CRntVector).
struct UnkAudioStopSounds_l71a524 {
    UnkAudioStopSound_l71a524* data;
    u32 count;
    u8 pad_0xc[0x28 - 0xc];

    // Destroys the slot at `index` and moves the later ones down.
    void EraseAt(u32 index) {
        if (index < count) {
            data[index].~UnkAudioStopSound_l71a524();
            for (u64 i = index; i < count - 1; ++i) {
                UnkAudioStopSound_l71a524* slot = &data[i];
                new (slot) UnkAudioStopSound_l71a524(static_cast<UnkAudioStopSound_l71a524&&>(slot[1]));
                (&data[i])[1].~UnkAudioStopSound_l71a524();
            }
            --count;
        }
    }
};

struct UnkAudioStopComponent_l71a524 {
    u8 pad_0x0[0x30];
    void* owner;  // 0x30
    u8 pad_0x38[0x48 - 0x38];
    UnkAudioStopSounds_l71a524 sounds;  // 0x48
};

// Fades the slot's rumble out, or stops the owner's when the slot has none.
static inline void FadeRumble(UnkAudioStopComponent_l71a524* self, UnkAudioStopSound_l71a524* slot, f32 fade) {
    if (void* rumble = slot->fader.Get())
        fn_7100072328(rumble, fade, 0.0f);
    else if (slot->field_0x76)
        fn_7100d7c604(self->owner, &slot->path);
}

void fn_710071a524(UnkEntitySoundComponent* component, void* path, f32 time, f32 value) {
    UnkAudioStopComponent_l71a524* self = reinterpret_cast<UnkAudioStopComponent_l71a524*>(component);
    const u64* key = static_cast<const u64*>(path);
    if (self->sounds.count == 0)
        return;
    UnkAudioStopSound_l71a524* it = self->sounds.data;
    do {
        if (it->path != *key) {
            ++it;
            continue;
        }
        if (!it->handle.Get()) {
            it->stopping = true;
            ++it;
            continue;
        }
        // A negative time asks for the slot's own.
        f32 fade = time < 0.0f ? it->fade_time : time;
        if (it->IsFadingOver(fade)) {
            ++it;
            continue;
        }
        it->stopping = true;
        // A fade over no time goes to silence; the fader always does.
        if (IsNearly(fade, 0.0f)) {
            fn_7100105a80(it->handle.Get(), fade, 0.0f);
            FadeRumble(self, it, fade);
        } else {
            fn_7100105a80(it->handle.Get(), fade, value);
            FadeRumble(self, it, fade);
        }
        u32 index = it - self->sounds.data;
        self->sounds.EraseAt(index);
        it = self->sounds.data + index;
        --g_unk_717270f61c;
    } while (self->sounds.data + self->sounds.count != it);
}
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
