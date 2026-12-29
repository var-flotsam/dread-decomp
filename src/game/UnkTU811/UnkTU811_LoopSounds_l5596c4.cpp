// UnkTU811 (CEmmyAIComponent's unit): keeps the EMMI's three looping sounds (+0x294e8) in step with its
// state. When it is stopped (fn_71005436e8) or its owner's state is 2 they fade out; otherwise the first
// plays whenever it is not playing, and the other two play or fade out as the flag at +0x14c5a says.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/snd/UnkSound.h"
#include "game/UnkEmmyStateAI_b0193.h"
#include "game/UnkTU811.h"
#include "game/sound/UnkSoundDesc.h"
#include "base/snd/SoundHandle.h"
#include "base/UnkAtExit.h"
#include "types.h"
#include "game/UnkTU2523.h"

using base::global::CStrId;
using base::global::CFilePathStrId;

struct UnkEntityWithSound;

// The handle's view of the reference block.
struct UnkSoundRefView_l5596c4 {
    UnkSound* sound;
    s64 serial;
};

static inline UnkSound* Playing(const base::snd::SoundHandle& handle) {
    const UnkSoundRefView_l5596c4* ref = reinterpret_cast<const UnkSoundRefView_l5596c4*>(handle.ref);
    if (ref && ref->serial == handle.serial && handle.serial != -1)
        return ref->sound;
    return nullptr;
}

static inline bool IsPlaying(const base::snd::SoundHandle& handle) { return Playing(handle) != nullptr; }

// Fades the sound out if it is playing; says whether it was.
static inline bool FadeOut(const base::snd::SoundHandle& handle) {
    if (UnkSound* sound = Playing(handle)) {
        fn_7100105a80(sound, 0.2f, 0.0f);
        return true;
    }
    return false;
}

// The tunables the sounds' distances come from.
struct UnkEmmySoundParams_l5596c4 {
    u8 pad_0x0[0xb4];
    f32 min_distance;  // 0xb4
    f32 max_distance;  // 0xb8
    f32 volume;        // 0xbc
    f32 volume_2;      // 0xc0
};

struct UnkEmmySoundConfig_l5596c4;
struct UnkEmmySoundConfigVtable_l5596c4 {
    u8 pad_0x0[0xd8];
    const UnkEmmySoundParams_l5596c4* (*Params)(UnkEmmySoundConfig_l5596c4* self);  // 0xd8
};
struct UnkEmmySoundConfig_l5596c4 {
    UnkEmmySoundConfigVtable_l5596c4* vtable;

    const UnkEmmySoundParams_l5596c4* Params() { return vtable->Params(this); }
};

struct UnkEmmyState_l5596c4 {
    u8 pad_0x0[0x70];
    s32 state;  // 0x70
};

struct UnkEmmyEntity_l5596c4 {
    u8 pad_0x0[0x1b8];
    UnkEmmyState_l5596c4* state;  // 0x1b8
};

// The AI's flags from +0x14c58 on.
struct UnkEmmySoundFlags_l5596c4 {
    bool field_0x0;
    bool field_0x1;
    bool loud;  // 0x2
};

// The AI's three looping sounds (+0x294e8) and, further on, what their volumes come from.
struct UnkEmmyLoops_l5596c4 {
    base::snd::SoundHandle sounds[3];
    u8 pad_0x30[0x9f8 - 0x30];
    UnkEmmySoundConfig_l5596c4* config;  // 0x9f8
};

static inline UnkEmmyEntity_l5596c4* Entity(UnkEmmyStateAI_b0193* self) {
    return reinterpret_cast<UnkEmmyEntity_l5596c4*>(self->field_0x30);
}

static inline base::snd::SoundHandle Play(UnkEmmyStateAI_b0193* self, UnkSoundDesc* desc) {
    return fn_7100d7c374(reinterpret_cast<UnkEntityWithSound*>(self->field_0x30), desc,
                         const_cast<CStrId*>(&g_empty_str_id), false, true, true);
}

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

void fn_710034e0b8(void* desc);  // UnkSoundDesc's destructor

// The unit's statics from its loop paths (built by the unit's static initialiser) to the sound description.
struct UnkLoopStatics_l5596c4 {
    CFilePathStrId path_1;
    u8 pad_0x8[0x18 - 0x8];
    CFilePathStrId path_2;  // 0x18
    CFilePathStrId path_3;  // 0x20
    u8 pad_0x28[0x2d8 - 0x28];
    u64 guard;  // 0x2d8
    u8 pad_0x2e0[0x380 - 0x2e0];
    UnkSoundDesc sound;  // 0x380
};
static_assert(__builtin_offsetof(UnkLoopStatics_l5596c4, sound) == 0x380, "layout");
extern UnkLoopStatics_l5596c4 g_unk_71726e2010 __attribute__((visibility("hidden")));

void fn_71005596c4(UnkEmmyStateAI_b0193* self) {
    UnkEmmyLoops_l5596c4& loops = reinterpret_cast<UnkEmmyLoops_l5596c4&>(self->field_0x294e8);
    UnkEmmySoundFlags_l5596c4& flags = reinterpret_cast<UnkEmmySoundFlags_l5596c4&>(self->field_0x14c58);
    flags.field_0x0 = false;
    UnkEmmyEntity_l5596c4* entity;
    if (fn_71005436e8(reinterpret_cast<UnkEmmyAIComponent_b46a1*>(self)) ||
        ((entity = Entity(self)) && entity->state && entity->state->state == 2)) {
        FadeOut(loops.sounds[0]);
        if (!FadeOut(loops.sounds[1]))
            FadeOut(loops.sounds[2]);
        return;
    }
    UnkLoopStatics_l5596c4& statics = g_unk_71726e2010;
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&statics.guard), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&statics.guard)) {
            new (&statics.sound) UnkSoundDesc;
            __cxa_atexit(fn_710034e0b8, &statics.sound, g_unk_7101a19000);
            __cxa_guard_release(&statics.guard);
        }
    }
    UnkSoundDesc& sound = statics.sound;
    sound.kind.field_0x0 = 6;
    sound.field_0x6d = true;
    sound.field_0x3c = loops.config->Params()->min_distance;
    sound.field_0x40 = loops.config->Params()->max_distance;
    sound.field_0x44 = 1.0f;
    sound.field_0x6c = false;
    if (!IsPlaying(loops.sounds[0])) {
        sound.path = statics.path_1;
        sound.field_0x38 = loops.config->Params()->volume;
        loops.sounds[0] = Play(self, &sound);
        flags.field_0x1 = false;
    }
    {
        bool loud = flags.loud;
        UnkSound* playing = Playing(loops.sounds[1]);
        if (loud) {
            if (!playing) {
                sound.path = statics.path_2;
                sound.field_0x38 = loops.config->Params()->volume_2;
                loops.sounds[1] = Play(self, &sound);
            }
        } else if (playing) {
            fn_7100105a80(Playing(loops.sounds[1]), 0.2f, 0.0f);
        }
    }
    {
        bool loud = flags.loud;
        bool playing = IsPlaying(loops.sounds[2]);
        if (loud) {
            if (!playing) {
                sound.path = statics.path_3;
                sound.field_0x38 = loops.config->Params()->volume_2;
                loops.sounds[2] = Play(self, &sound);
            }
        } else if (playing) {
            fn_7100105a80(Playing(loops.sounds[2]), 0.2f, 0.0f);
        }
    }
}
