// CAudioComponent's unit: stopping the sound slots a set of kinds selects. Each selected slot that is
// not stopping yet fades its sound out over its own time (fn_7100105a80, or fn_7100105034 at once) and
// its fader too (fn_7100072328, or fn_7100d7c604 on the owner when it has none); the live sound count
// drops for each.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "base/snd/UnkSound.h"
#include "game/CAudioComponent.h"
#include "game/UnkTU101.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU50.h"
#include "types.h"

struct UnkAudioRumbleRef_l719064 {
    void* rumble;
    s64 serial;
};

// A handle on a rumble: current while its serial is the block's.
struct UnkAudioRumbleHandle_l719064 {
    UnkAudioRumbleRef_l719064* ref;
    s64 serial;

    void* Get() const {
        if (!ref || ref->serial != serial || serial == -1)
            return nullptr;
        return ref->rumble;
    }
};

// A sound slot of the component (0xd0 bytes).
struct UnkAudioSlot_l719064 {
    enum Flags : u32 {
        kRestart = 2,
        kFlagA = 4,
        kFlagB = 8,
    };

    u8 pad_0x0[0x28];
    u64 path;  // 0x28: the sound's file-path id
    u8 pad_0x30[0x58 - 0x30];
    f32 fade_time;  // 0x58
    u8 pad_0x5c[0x76 - 0x5c];
    bool has_rumble;  // 0x76
    u8 pad_0x77;
    base::snd::SoundHandle handle;             // 0x78
    UnkAudioRumbleHandle_l719064 rumble;  // 0x88
    u8 pad_0x98[0xc0 - 0x98];
    bool stopping;  // 0xc0: set once the slot is told to stop
    u8 pad_0xc1[0xc4 - 0xc1];
    u32 flags;  // 0xc4
    u8 pad_0xc8[0xd0 - 0xc8];
};
static_assert(sizeof(UnkAudioSlot_l719064) == 0xd0, "UnkAudioSlot_l719064 layout");

struct UnkAudioStopComponent_l719064 {
    u8 pad_0x0[0x30];
    void* owner;  // 0x30
    u8 pad_0x38[0x48 - 0x38];
    UnkAudioSlot_l719064* sounds;  // 0x48
    u32 count;                          // 0x50
};

// Fades the slot's sound out over its own time, or stops it at once when it has none, and its rumble too.
static inline void StopSlot(UnkAudioStopComponent_l719064* self, UnkAudioSlot_l719064* slot) {
    if (UnkSound* sound = slot->handle.Get()) {
        if (slot->fade_time > 0.0f)
            fn_7100105a80(sound, slot->fade_time, 0.0f);
        else
            fn_7100105034(sound);
        if (void* rumble = slot->rumble.Get())
            fn_7100072328(rumble, slot->fade_time, 0.0f);
        else if (slot->has_rumble)
            fn_7100d7c604(self->owner, &slot->path);
    }
    slot->stopping = true;
    --g_unk_717270f61c;
}

void fn_7100719064(UnkEntitySoundComponent* component, bool a, bool b, bool c, bool d) {
    UnkAudioStopComponent_l719064* self = reinterpret_cast<UnkAudioStopComponent_l719064*>(component);
    if (!c && !d)
        return;
    for (UnkAudioSlot_l719064* it = self->sounds; it != self->sounds + self->count; ++it) {
        if (it->stopping)
            continue;
        // With both, every slot; otherwise the slots to restart go by `c`, the others by `d`.
        if (!(c && d) && ((!(it->flags & UnkAudioSlot_l719064::kRestart) && !d) ||
                          ((it->flags & UnkAudioSlot_l719064::kRestart) && !c)))
            continue;
        // Every slot when no kind is asked for; otherwise those of a kind asked for (and, when kind B is, of kind A).
        bool wanted;
        if (a && (it->flags & UnkAudioSlot_l719064::kFlagA))
            wanted = true;
        else if (b)
            wanted = (it->flags & UnkAudioSlot_l719064::kFlagB) ||
                     !(!(it->flags & UnkAudioSlot_l719064::kFlagA) && (a || b));
        else
            wanted = !a;
        if (!wanted)
            continue;
        StopSlot(self, it);
    }
}
