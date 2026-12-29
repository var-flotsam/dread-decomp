// CMorphBallMovement's unit (hint only): plays one of the two spider-ball "oil out" sounds, picked at
// random, on the owner, with sound settings kept in a function-local static.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdlib.h>

#include <new>

#include "base/UnkAtExit.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/snd/SoundHandle.h"
#include "game/UnkTU2523.h"
#include "game/sound/UnkSoundDesc.h"
#include "types.h"

using base::global::CFilePathStrId;

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

struct UnkStepBall_l946a9c;

struct UnkBallSoundSelf_l9472cc {
    u8 pad_0x0[0x30];
    UnkEntityWithSound* owner;
};

// A path static of the unit's block and its guard.
struct UnkGuardedPath_l9472cc {
    base::global::FilePathStrIdBase path;
    u64 guard;

    const CFilePathStrId& Get(const char* text) {
        if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&guard), __ATOMIC_ACQUIRE) & 1), 0)) {
            if (__cxa_guard_acquire(&guard)) {
                new (static_cast<void*>(&path)) CFilePathStrId(text, true);
                __cxa_atexit(CFilePathStrId_Destroy, &path, g_unk_7101a19000);
                __cxa_guard_release(&guard);
            }
        }
        return static_cast<const CFilePathStrId&>(path);
    }
};

// The function's statics in the unit's block, from the settings' guard.
struct UnkOilOutStatics_l9472cc {
    u64 params_guard;
    UnkGuardedPath_l9472cc out01;  // 0x8
    UnkGuardedPath_l9472cc out02;  // 0x18
    u8 pad_0x28[0x218 - 0x28];
    UnkSoundDesc params;  // 0x218
};
static_assert(__builtin_offsetof(UnkOilOutStatics_l9472cc, params) == 0x218, "layout");
extern UnkOilOutStatics_l9472cc g_unk_7172739530 __attribute__((visibility("hidden")));

void fn_710034e0b8(void* desc);  // UnkSoundDesc's destructor

void fn_71009472cc(UnkStepBall_l946a9c* ball) {
    auto* self = reinterpret_cast<UnkBallSoundSelf_l9472cc*>(ball);
    UnkOilOutStatics_l9472cc& statics = g_unk_7172739530;
    UnkSoundDesc& params = statics.params;
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&statics.params_guard), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&statics.params_guard)) {
            new (&params) UnkSoundDesc;
            __cxa_atexit(fn_710034e0b8, &params, g_unk_7101a19000);
            __cxa_guard_release(&statics.params_guard);
        }
    }
    params.kind.field_0x0 = 0;
    params.field_0x6d = true;
    params.field_0x38 = 0.65f;
    params.field_0x3c = 500.0f;
    params.field_0x40 = 50000.0f;
    params.field_0x44 = 1.3f;
    const CFilePathStrId& out01 = statics.out01.Get("actors/morphball/spiderball_oil_out_01.wav");
    const CFilePathStrId& out02 = statics.out02.Get("actors/morphball/spiderball_oil_out_02.wav");
    if (rand() & 1)
        params.path = out02;
    else
        params.path = out01;
    fn_7100d7c374(self->owner, &params, &base::global::CStrId::Empty(), false, true, true);
}
