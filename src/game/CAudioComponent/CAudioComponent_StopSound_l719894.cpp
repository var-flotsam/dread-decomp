// CAudioComponent (tools/tu_map.py unit 1148): stops the sound a handle names: the slot playing it fades its sound
// and its rumble out and leaves the slot array, and the live sound count drops. A slot that already fades out over
// (about) this time is left.
#include <new>

#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "base/snd/UnkSound.h"
#include "game/AudioSoundSlots.h"
#include "game/CAudioComponent.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU50.h"
#include "types.h"

struct UnkAudioRumbleRef_l719894 {
    void* rumble;
    s64 serial;
};

// A handle on a rumble: current while its serial is the block's.
struct UnkAudioRumbleHandle_l719894 {
    UnkAudioRumbleRef_l719894* ref;
    s64 serial;

    void* Get() const {
        if (!ref || ref->serial != serial || serial == -1)
            return nullptr;
        return ref->rumble;
    }
};

// A sound slot of the component (0xd0 bytes): copied with fn_710071faf4, released with fn_710071f878.
struct UnkAudioSlot_l719894 {
    u8 pad_0x0[0x20];
    const void* name;  // 0x20: the sound's string id
    u64 path;          // 0x28: the sound's file-path id
    u8 pad_0x30[0x58 - 0x30];
    f32 fade_time;  // 0x58
    u8 pad_0x5c[0x76 - 0x5c];
    bool has_rumble;  // 0x76
    u8 pad_0x77;
    base::snd::SoundHandle handle;             // 0x78
    UnkAudioRumbleHandle_l719894 rumble;  // 0x88
    u8 pad_0x98[0xc0 - 0x98];
    bool stopping;  // 0xc0: set once the slot is told to stop
    u8 pad_0xc1[0xd0 - 0xc1];

    UnkAudioSlot_l719894(UnkAudioSlot_l719894&& other) {
        fn_710071faf4(reinterpret_cast<UnkStruct_710071faf4*>(this),
                      reinterpret_cast<const UnkStruct_710071faf4*>(&other));
    }
    ~UnkAudioSlot_l719894() { fn_710071f878(reinterpret_cast<UnkAudioSound_ovb0015*>(this)); }
};
static_assert(sizeof(UnkAudioSlot_l719894) == 0xd0, "UnkAudioSlot_l719894 layout");

// The component's array of sound slots (a base::global::CRntVector).
struct UnkAudioSlots_l719894 {
    UnkAudioSlot_l719894* data;
    u32 count;
    u8 pad_0xc[0x28 - 0xc];

    // Destroys the slot at `index` and moves the later ones down.
    void EraseAt(u32 index) {
        if (index < count) {
            data[index].~UnkAudioSlot_l719894();
            for (u64 i = index; i < count - 1; ++i) {
                UnkAudioSlot_l719894* slot = &data[i];
                new (slot) UnkAudioSlot_l719894(static_cast<UnkAudioSlot_l719894&&>(slot[1]));
                (&data[i])[1].~UnkAudioSlot_l719894();
            }
            --count;
        }
    }
};

// Whether a time is within a thousandth of `other`.
static inline bool IsNearly(f32 time, f32 other) {
    return time - 0.001f <= other && time + 0.001f >= other;
}

struct UnkAudioComponent_l719894 {
    u8 pad_0x0[0x30];
    void* owner;  // 0x30
    u8 pad_0x38[0x48 - 0x38];
    UnkAudioSlots_l719894 sounds;  // 0x48
};

// Fades the rumble of a slot out, or stops the owner's when it has none.
static inline void FadeRumble(UnkAudioComponent_l719894* self, UnkAudioSlot_l719894* slot, f32 time, f32 value) {
    if (void* rumble = slot->rumble.Get())
        fn_7100072328(rumble, time, value);
    else if (slot->has_rumble)
        fn_7100d7c604(self->owner, &slot->path);
}

void fn_7100719894(void* player, base::snd::SoundHandle handle, f32 time, f32 value) {
    UnkAudioComponent_l719894* self = static_cast<UnkAudioComponent_l719894*>(player);
    UnkSound* target = handle.Get();
    if (!target)
        return;
    if (self->sounds.count == 0)
        return;
    bool stopped = false;
    u64 i = 0;
    UnkAudioSlot_l719894* it = self->sounds.data;
    UnkAudioSlot_l719894* pos = self->sounds.data;  // the slot to erase
    for (; !stopped && i != self->sounds.count; ++i) {
        UnkAudioSlot_l719894* slot = &self->sounds.data[i];
        if (it->handle.Get() == target) {
            // A negative time asks for the slot's own.
            f32 fade = time < 0.0f ? it->fade_time : time;
            // Already fading out over (about) this time: leave it.
            if (!(it->stopping && !IsNearly(fade, 0.0f) && IsNearly(fade, it->handle.Get()->field_0x100))) {
                slot->stopping = true;
                fn_7100105a80(slot->handle.Get(), fade, value);
                FadeRumble(self, slot, fade, value);
                self->sounds.EraseAt(pos - self->sounds.data);
                --g_unk_717270f61c;
                stopped = true;
            }
        }
        pos = slot + 1;
        ++it;
    }
}
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
