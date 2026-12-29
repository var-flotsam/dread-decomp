// CAudioComponent (tools/tu_map.py unit 1148): the component's update. Moves the listener, updates every sound slot
// and link, then runs the audio presets' level fades; a fade that is back at 1 is dropped once no link uses its
// preset.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/snd/CSoundSystem.h"
#include "game/UnkTU23.h"
#include "types.h"

struct UnkAudioComponent_l71f208;
struct UnkAudioEntry_l71f208;
void fn_710071f208(UnkAudioComponent_l71f208* self, UnkAudioEntry_l71f208* entry);

struct UnkAudio_l71e668;
struct UnkSoundEntry_l71e668;
void fn_710071e668(UnkAudio_l71e668* self, UnkSoundEntry_l71e668* entry, f32 dt);

struct UnkAudioSlot_l71e27c {
    u8 data[0xd0];
};

struct UnkAudioLink_l71e27c {
    u8 pad_0x0[0xa0];
    const void* preset;  // 0xa0
    u8 pad_0xa8[0x8];
};
static_assert(sizeof(UnkAudioLink_l71e27c) == 0xb0, "UnkAudioLink_l71e27c layout");

// Whether two levels are within a hundred-thousandth.
static inline bool IsNear(f32 a, f32 b) {
    f32 low = a - 1e-5f;
    f32 high = a + 1e-5f;
    return (low <= b) & (high >= b);
}

static inline f32 AtMostOne(f32 v) {
    return v >= 1.0f ? 1.0f : v;
}

// A value on its way from one level to another (the sound voices of UnkTU101 have the same).
struct UnkLevelFade_l71e27c {
    f32 value;
    f32 from;      // 0x4
    f32 to;        // 0x8
    f32 duration;  // 0xc
    f32 elapsed;   // 0x10

    bool IsDone() const { return IsNear(value, to); }

    // Moves on by `dt` and gives the new value.
    f32 Update(f32 dt) {
        elapsed += dt;
        if (elapsed < duration) {
            f32 t = AtMostOne(elapsed / duration);
            value = from + t * (to - from);
        } else {
            value = to;
        }
        return value;
    }
};

// The fade of a preset's level (0x18 bytes).
struct UnkAudioFade_l71e27c {
    f32 field_0x0;  // counts up by the frame's time
    UnkLevelFade_l71e27c level;
};
static_assert(sizeof(UnkAudioFade_l71e27c) == 0x18, "UnkAudioFade_l71e27c layout");

// The fades by preset: values and keys side by side.
struct UnkAudioFades_l71e27c {
    UnkAudioFade_l71e27c* values;
    const void** keys;
    u32 count;

    // Removes entry `i` by moving the last entry into its place. Returns the entry now at `i`.
    UnkAudioFade_l71e27c* EraseAt(u32 i) {
        UnkAudioFade_l71e27c& fade = values[i];
        if (i != count - 1) {
            fade = values[count - 1];
            u32 last = count - 1;
            keys[i] = keys[last];
        }
        --count;
        return &values[i];
    }
};

struct UnkAudioComponent_l71e27c {
    u8 pad_0x0[0x48];
    base::global::CRntVector<UnkAudioSlot_l71e27c> slots;  // 0x48
    base::global::CRntVector<UnkAudioLink_l71e27c> links;  // 0x70
    UnkAudioFades_l71e27c fades;                           // 0x98
    u8 pad_0xb0[0xc4 - 0xb0];
    base::math::CVector3D position;  // 0xc4
    base::math::CVector3D field_0xd0;
    base::math::CVector3D field_0xdc;

    // How many links play the preset.
    u32 CountUsers(const void* preset) const {
        if (links.count == 0)
            return 0;
        u32 users = 0;
        for (const UnkAudioLink_l71e27c& link : links) {
            if (link.preset == preset)
                ++users;
        }
        return users;
    }
};
static_assert(__builtin_offsetof(UnkAudioComponent_l71e27c, position) == 0xc4, "UnkAudioComponent_l71e27c layout");

void fn_710071e27c(UnkAudioComponent_l71e27c* self, f32 dt) {
    fn_7100108084(g_unk_7101d4d820, &self->position, &self->field_0xd0, &self->field_0xdc);
    for (UnkAudioSlot_l71e27c& slot : self->slots)
        fn_710071e668(reinterpret_cast<UnkAudio_l71e668*>(self), reinterpret_cast<UnkSoundEntry_l71e668*>(&slot), dt);
    for (UnkAudioLink_l71e27c& link : self->links)
        fn_710071f208(reinterpret_cast<UnkAudioComponent_l71f208*>(self),
                      reinterpret_cast<UnkAudioEntry_l71f208*>(&link));
    UnkAudioFade_l71e27c* fade = self->fades.values;
    while (self->fades.values + self->fades.count != fade) {
        fade->field_0x0 += dt;
        if (!fade->level.IsDone())
            fade->level.Update(dt);
        u32 index = fade - self->fades.values;
        if (self->CountUsers(self->fades.keys[index]) == 0 && fade->level.value == 1.0f && fade->level.IsDone()) {
            fade = self->fades.EraseAt(index);
        } else {
            ++fade;
        }
    }
}
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
