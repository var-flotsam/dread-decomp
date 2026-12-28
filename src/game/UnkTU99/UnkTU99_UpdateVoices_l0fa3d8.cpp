// Unit 99 (CTunableSoundSystemATK): runs the queued sound commands, updates every live voice by the
// frame time and stops the ones that have finished, the flagged list first, then the plain one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkAtExit.h"
#include "base/global/CRntVector.h"
#include "base/snd/UnkSoundSystemATK.h"
#include "base/snd/UnkSoundVoice2.h"
#include "types.h"

void fn_71000f9e84(base::snd::UnkSoundSystemATK* self);

struct UnkSoundSystemVoices_b56;
bool fn_71000fbf2c(UnkSoundSystemVoices_b56* self, UnkSoundVoice2_b56* voice, bool flag);
bool fn_71000fc074(UnkSoundSystemVoices_b56* self, UnkSoundVoice2_b56* voice);

void fn_71001051f4(UnkSoundVoice2_b56* voice, void* listener, f32 dt);

void fn_71000f76d4(char* p0);

using UnkVoiceList_l0fa3d8 = base::global::CRntVector<UnkSoundVoice2_b56*>;

struct UnkSoundSystemUpdate_l0fa3d8 {
    u8 pad_0x0[0xac];
    u8 listener[0x3f0 - 0xac];        // 0xac
    UnkVoiceList_l0fa3d8 flagged;    // 0x3f0
    UnkVoiceList_l0fa3d8 plain;      // 0x418
};
static_assert(__builtin_offsetof(UnkSoundSystemUpdate_l0fa3d8, flagged) == 0x3f0, "flagged");
static_assert(__builtin_offsetof(UnkSoundSystemUpdate_l0fa3d8, plain) == 0x418, "plain");

// The voice's state past the members UnkSoundVoice2_b56 spells out.
struct UnkVoiceState_l0fa3d8 {
    u8 pad_0x0[0x121];
    bool finished;  // 0x121
};

static inline bool IsFinished(UnkSoundVoice2_b56* voice) {
    return reinterpret_cast<UnkVoiceState_l0fa3d8*>(voice)->finished;
}

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

// The function-local static (the scratch list of finished voices) and its guard.
struct UnkFinishedStatic_l0fa3d8 {
    u64 guard;
    u8 pad_0x8[0x60];
    UnkVoiceList_l0fa3d8 finished;  // 0x68
};
extern UnkFinishedStatic_l0fa3d8 g_unk_7108b6aba0 __attribute__((visibility("hidden")));

void fn_71000fa3d8(UnkSoundSystemUpdate_l0fa3d8* self, f32 dt) {
    fn_71000f9e84(reinterpret_cast<base::snd::UnkSoundSystemATK*>(self));
    UnkFinishedStatic_l0fa3d8* state = &g_unk_7108b6aba0;
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&state->guard), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&state->guard)) {
            new (&state->finished) UnkVoiceList_l0fa3d8(0xf);
            fn_7100000250(reinterpret_cast<void (*)(void*)>(fn_71000f76d4), &state->finished,
                          g_unk_7101a19000);
            __cxa_guard_release(&state->guard);
        }
    }
    UnkVoiceList_l0fa3d8& finished = state->finished;
    UnkSoundSystemVoices_b56* voices = reinterpret_cast<UnkSoundSystemVoices_b56*>(self);

    finished.Clear();
    for (UnkSoundVoice2_b56*& voice : self->flagged) {
        fn_71001051f4(voice, self->listener, dt);
        if (IsFinished(voice))
            finished.PushBack(voice);
    }
    for (UnkSoundVoice2_b56* voice : finished)
        fn_71000fbf2c(voices, voice, false);

    finished.Clear();
    for (UnkSoundVoice2_b56*& voice : self->plain) {
        fn_71001051f4(voice, self->listener, dt);
        if (IsFinished(voice))
            finished.PushBack(voice);
    }
    for (UnkSoundVoice2_b56* voice : finished)
        fn_71000fc074(voices, voice);
}
