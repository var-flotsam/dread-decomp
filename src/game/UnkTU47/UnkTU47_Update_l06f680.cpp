// Unit 47 (tools/tu_map.py): the rumble manager's table of players. Updates every player, gathers those
// that finished into a static list, then removes each of them.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkAtExit.h"
#include "base/global/CRntVector.h"
#include "game/UnkRumbleManagerState.h"
#include "types.h"

void fn_7100070a28(UnkRumblePlayer* self, void* arg, f32 dt, f32 scale);

struct UnkRumbleTable_l06f914;
void fn_710006f914(UnkRumbleTable_l06f914* self, UnkRumblePlayer_l06f914* player);

void fn_710006f8d8(char* p0);

struct UnkRumblePlayerState_l06f680 {
    u8 pad_0x0[0x1a2];
    bool finished;  // 0x1a2
};

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

// The function-local static (the players that finished) and its guard.
struct UnkFinishedStatic_l06f680 {
    u64 guard;
    base::global::CRntVector<UnkRumblePlayer*> finished;  // 0x8
};
extern UnkFinishedStatic_l06f680 g_unk_7101d583d0 __attribute__((visibility("hidden")));

static inline bool IsFinished(UnkRumblePlayer* player) {
    return reinterpret_cast<UnkRumblePlayerState_l06f680*>(player)->finished;
}

void fn_710006f680(UnkRumbleManagerState_l073af8* self, f32 dt, void* arg) {
    UnkFinishedStatic_l06f680* state = &g_unk_7101d583d0;
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&state->guard), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&state->guard)) {
            new (&state->finished) base::global::CRntVector<UnkRumblePlayer*>(0xf);
            fn_7100000250(reinterpret_cast<void (*)(void*)>(fn_710006f8d8), &state->finished, g_unk_7101a19000);
            __cxa_guard_release(&state->guard);
        }
    }
    base::global::CRntVector<UnkRumblePlayer*>& finished = state->finished;

    finished.count = 0;
    for (UnkRumblePlayer*& player : *self) {
        fn_7100070a28(player, arg, dt, self->scale);
        if (IsFinished(player))
            finished.PushBack(player);
    }
    for (UnkRumblePlayer* player : finished)
        fn_710006f914(reinterpret_cast<UnkRumbleTable_l06f914*>(self), self->KeyOf(player));
}
