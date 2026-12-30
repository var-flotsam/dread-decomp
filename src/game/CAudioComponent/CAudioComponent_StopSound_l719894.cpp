// CAudioComponent (tools/tu_map.py unit 1148): stops the sound a handle names: the slot playing it fades its sound
// and its rumble out and leaves the slot array, and the live sound count drops. A slot that already fades out over
// (about) this time is left.
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "base/snd/UnkSound.h"
#include "game/CAudioComponent.h"
#include "game/UnkAudioElementArray_710071f878.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU50.h"
#include "types.h"

// Whether a time is within a thousandth of `other`.
static inline bool IsNearly(f32 time, f32 other) {
    return time - 0.001f <= other && time + 0.001f >= other;
}

struct UnkAudioComponent_l719894 {
    u8 pad_0x0[0x30];
    void* owner;  // 0x30
    u8 pad_0x38[0x48 - 0x38];
    // 0x48: the component's array of sound slots.
    UnkAudioElementArray_710071f878 sounds;
};

// Fades the rumble of a slot out, or stops the owner's when it has none.
static inline void FadeRumble(UnkAudioComponent_l719894* self, UnkAudioElement_710071f878* slot, f32 time, f32 value) {
    if (void* rumble = slot->field_0x88.Get())
        fn_7100072328(rumble, time, value);
    else if (slot->field_0x76)
        fn_7100d7c604(self->owner, &slot->field_0x28);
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
    UnkAudioElement_710071f878* it = self->sounds.data;
    UnkAudioElement_710071f878* pos = self->sounds.data;  // the slot to erase
    for (; !stopped && i != self->sounds.count; ++i) {
        UnkAudioElement_710071f878* slot = &self->sounds.data[i];
        if (it->handle.Get() == target) {
            // A negative time asks for the slot's own.
            f32 fade = time < 0.0f ? it->field_0x58 : time;
            // Already fading out over (about) this time: leave it.
            if (!(it->field_0xc0 && !IsNearly(fade, 0.0f) && IsNearly(fade, it->handle.Get()->field_0x100))) {
                slot->field_0xc0 = true;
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
