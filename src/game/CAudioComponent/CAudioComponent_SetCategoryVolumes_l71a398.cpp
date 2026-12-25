// CAudioComponent's unit (tools/tu_map.py unit 1148): sets the volume of the categories a mask selects,
// rescaling the playing sounds of each category to fit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/snd/SoundHandle.h"
#include "game/CAudioComponent.h"
#include "game/UnkSoundHandleTable.h"
#include "game/UnkTU101.h"
#include "types.h"

// A playing sound as the volume update reads it: its category and its volume.
struct UnkSoundVolume_l71a398 {
    u8 pad_0x0[0xb4];
    s32 category;  // 0xb4
    u8 pad_0xb8[0x34];
    f32 volume;  // 0xec
};

struct UnkSoundSlot_l71a398 {
    u8 pad_0x0[0x78];
    base::snd::SoundHandle handle;  // 0x78
    u8 pad_0x88[0x48];

    UnkSoundVolume_l71a398* Sound() const { return reinterpret_cast<UnkSoundVolume_l71a398*>(Resolve(handle)); }
};
static_assert(sizeof(UnkSoundSlot_l71a398) == 0xd0, "UnkSoundSlot_l71a398");

struct UnkAudioVolumes_l71a398 {
    u8 pad_0x0[0x48];
    UnkSoundSlot_l71a398* slots;  // 0x48
    u32 slot_count;               // 0x50
    u8 pad_0x54[0x98];
    f32 volumes[11];  // 0xec, by category

    UnkSoundSlot_l71a398* begin() { return slots; }
    UnkSoundSlot_l71a398* end() { return slots + slot_count; }
};
static_assert(__builtin_offsetof(UnkAudioVolumes_l71a398, volumes) == 0xec, "volumes");

// The categories, in the order they are updated.
extern const s32 g_unk_710164a8c0[11];

static inline bool IsNearZero(f32 value) {
    return value - 1e-5f <= 0.0f && value + 1e-5f >= 0.0f;
}

// Sound volumes stay within [0.001, 100].
static inline f32 ClampVolume(f32 value) {
    return value <= 0.001f ? 0.001f : value >= 100.0f ? 100.0f : value;
}

static inline void SetSoundVolume(UnkSoundVolume_l71a398* sound, f32 value, f32 time) {
    fn_7100105d34(reinterpret_cast<UnkInterp_7100105d34*>(sound), ClampVolume(value), false, time);
}

void fn_710071a398(UnkAudioVolumes_l71a398* self, u32* mask, f32 volume, f32 time) {
    for (s32 category : g_unk_710164a8c0) {
        if (!(*mask & (1 << category)))
            continue;
        f32& current = self->volumes[category];
        const f32 old = current;
        if (old == volume)
            continue;
        const f32 scale = IsNearZero(old) ? volume : volume / old;
        for (UnkSoundSlot_l71a398* slot = self->begin(); slot != self->end(); ++slot) {
            UnkSoundVolume_l71a398* sound = slot->Sound();
            if (sound && sound->category == category) {
                f32 value = sound->volume;
                if (value > old)
                    SetSoundVolume(sound, value * volume, time);
                else
                    SetSoundVolume(sound, scale * value, time);
            }
        }
        current = volume;
    }
}
