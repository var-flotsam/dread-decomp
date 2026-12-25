// CAudioComponent unit: binds an audio entry to its playing sound, restarts or continues the preset's
// fade, and stops the sound once the component is out of the preset's range.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "game/UnkTU101.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

// What this function reads of a playing sound.
struct UnkSoundView_l71f208 {
    u8 pad_0x0[0x88];
    u64 field_0x88;
    u8 pad_0x90[0x8];
    f32 x, y, z;
};

inline UnkSoundView_l71f208* Resolve_l71f208(const base::snd::SoundHandle& handle) {
    if (handle.ref && handle.ref->serial == handle.serial && handle.serial != -1)
        return reinterpret_cast<UnkSoundView_l71f208*>(handle.ref->object);
    return nullptr;
}

inline UnkSound* GetSoundObject_l71f208(const base::snd::SoundHandle& handle) {
    if (handle.ref && handle.serial != -1 && handle.ref->serial == handle.serial)
        return handle.ref->object;
    return nullptr;
}

// The audio preset an entry plays (sound::CAudioPreset).
struct UnkAudioPreset_l71f208 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x50];
    u64 field_0x58;
    u8 pad_0x60[0x514];
    u32 field_0x574;
    u8 pad_0x578[0x8];
    f32 field_0x580;
    f32 field_0x584;
    u8 pad_0x588[0x2c];
    f32 field_0x5b4;
    f32 field_0x5b8;
    f32 field_0x5bc;
};
static_assert(__builtin_offsetof(UnkAudioPreset_l71f208, field_0x5bc) == 0x5bc, "layout");

struct UnkAudioEntry_l71f208 {
    base::snd::SoundHandle handle;
    u8 pad_0x10[0x80];
    CStrId id;
    CFilePathStrId path;
    UnkAudioPreset_l71f208* preset;
    u8 field_0xa8;
    u8 field_0xa9;
};
static_assert(__builtin_offsetof(UnkAudioEntry_l71f208, preset) == 0xa0, "layout");

struct UnkAudioSlot_l71f208 {
    u8 pad_0x0[0x78];
    base::snd::SoundHandle handle;
    u8 pad_0x88[0x48];
};
static_assert(sizeof(UnkAudioSlot_l71f208) == 0xd0, "layout");

// A ramp from one value to another over a duration, and the time spent on it so far.
struct UnkFadeRamp_l71f208 {
    f32 from;
    f32 to;
    f32 duration;
    f32 elapsed;

    UnkFadeRamp_l71f208(f32 from, f32 to, f32 duration) : from(from), to(to), duration(duration), elapsed(0.0f) {}
};

struct UnkFade_l71f208 {
    f32 field_0x0;
    f32 field_0x4;
    UnkFadeRamp_l71f208 ramp;
};

struct UnkVec3_l71f208 {
    f32 x, y, z;
};

struct UnkAudioComponent_l71f208 {
    u8 pad_0x0[0x30];
    void* field_0x30;
    u8 pad_0x38[0x10];
    UnkAudioSlot_l71f208* slots;
    u32 slotCount;
    u8 pad_0x54[0x44];
    UnkFade_l71f208* fades;
    const UnkAudioPreset_l71f208** fadeKeys;
    u32 fadeCount;
    u8 pad_0xac[0x14];
    bool field_0xc0;
    UnkVec3_l71f208 position;

    UnkFade_l71f208* FindFade(const UnkAudioPreset_l71f208* preset) {
        for (u64 i = 0; i != fadeCount; ++i) {
            if (fadeKeys[i] == preset)
                return &fades[i];
        }
        return &fades[fadeCount];
    }
};
static_assert(__builtin_offsetof(UnkAudioComponent_l71f208, position) == 0xc4, "layout");

inline bool IsNear_l71f208(f32 a, f32 b) {
    f32 low = a - 1e-5f;
    f32 high = a + 1e-5f;
    return (low <= b) & (high >= b);
}

inline bool InRange_l71f208(const UnkVec3_l71f208& at, const UnkSoundView_l71f208* sound, f32 radius) {
    if (fabsf(at.x - sound->x) > radius || fabsf(at.y - sound->y) > radius)
        return false;
    f32 dx = sound->x - at.x;
    f32 dy = sound->y - at.y;
    f32 dz = sound->z - at.z;
    if (dx * dx + dy * dy + dz * dz > radius * radius)
        return false;
    return true;
}

// Stops the entry's sound, if it still plays, and forgets it.
inline void Stop_l71f208(UnkAudioEntry_l71f208* entry) {
    if (UnkSoundView_l71f208* stopped = Resolve_l71f208(entry->handle)) {
        fn_7100105034(stopped);
        entry->field_0xa9 = 1;
        entry->handle = g_unk_7108b6c460;
        entry->field_0xa8 = 0;
    }
}

void fn_710071f208(UnkAudioComponent_l71f208* self, UnkAudioEntry_l71f208* entry) {
    if (entry->id.data == &g_string_pool->empty || entry->path.data == &g_file_path_pool->empty)
        return;
    UnkAudioPreset_l71f208* preset = entry->preset;
    if (!preset || !fn_710009d50c(preset->refl_GetDynamicClass(), fn_710102df18()))
        return;

    base::snd::SoundHandle handle = entry->handle;
    UnkSound* sound = GetSoundObject_l71f208(handle);
    if (!sound) {
        // Not bound yet: take the handle of the component's sound that plays this preset.
        for (UnkAudioSlot_l71f208 *slot = self->slots, *end = slot + self->slotCount; slot != end; ++slot) {
            UnkSoundView_l71f208* other = Resolve_l71f208(slot->handle);
            if (other && other->field_0x88 == preset->field_0x58) {
                entry->handle = slot->handle;
                return;
            }
        }
        return;
    }

    if (self->field_0xc0) {
        UnkFade_l71f208* fade = self->FindFade(entry->preset);
        if (fade != &self->fades[self->fadeCount] && preset->field_0x5b8 > 0.0f &&
            fade->field_0x0 > preset->field_0x5b8) {
            f32 start = fade->field_0x4;
            if (IsNear_l71f208(start, fade->ramp.to)) {
                fade->ramp = UnkFadeRamp_l71f208(start, preset->field_0x5b4, preset->field_0x5bc);
                fn_71001060e8(reinterpret_cast<char*>(GetSoundObject_l71f208(handle)), preset->field_0x5b4,
                              preset->field_0x5bc, 1.0f);
            } else {
                fn_71001060e8(reinterpret_cast<char*>(sound), fade->ramp.to,
                              fade->ramp.duration - fade->ramp.elapsed, start);
            }
        }
    }

    if (preset->field_0x574 == 1 && preset->field_0x580 > preset->field_0x584) {
        f32 radius = preset->field_0x580;
        const UnkSoundView_l71f208* playing = Resolve_l71f208(entry->handle);
        if (!self->field_0x30 || !InRange_l71f208(self->position, playing, radius))
            Stop_l71f208(entry);
    }
}
