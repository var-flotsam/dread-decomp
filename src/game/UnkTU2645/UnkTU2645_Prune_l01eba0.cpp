// Unit 2645: with `all`, stops every live sound of a keyed sound-handle table and empties it;
// otherwise drops the entries whose sound is gone or finished.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkAtExit.h"
#include "base/global/CRntVector.h"
#include "game/UnkSweptSoundTable.h"
#include "game/UnkTU101.h"
#include "game/UnkTU83.h"
#include "game/sound/SGUISoundEventsSelector.h"
#include "types.h"

// A walk over the handles that refer to anything, skipping the empty ones.
struct UnkUsedHandles_2645 {
    UnkSweptSoundHandle* it;
    UnkSweptSoundHandle* end;

    bool FindUsed() {
        while (it != end) {
            if (it->ref)
                return true;
            ++it;
        }
        return false;
    }
};

static inline UnkUsedHandles_2645 Used(const UnkSweptSoundTable& table) {
    return {table.handles, table.handles + table.count};
}

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

// The function-local static (the keys to remove, kept between calls) and its guard.
struct UnkFinishedStatic_l01eba0 {
    u64 guard;
    u8 pad_0x8[0x48];
    base::global::CRntVector<u64> finished;  // 0x50
};
extern UnkFinishedStatic_l01eba0 g_unk_71729f8418 __attribute__((visibility("hidden")));

void fn_710101eba0(void* self, bool all) {
    UnkSweptSoundTable* table = static_cast<UnkSweptSoundTable*>(self);
    if (all) {
        for (UnkUsedHandles_2645 used = Used(*table); used.FindUsed(); ++used.it) {
            if (UnkSweptSound* sound = used.it->Get())
                fn_7100105034(sound);
        }
        table->count = 0;
        return;
    }

    UnkFinishedStatic_l01eba0* state = &g_unk_71729f8418;
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&state->guard), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&state->guard)) {
            new (&state->finished) base::global::CRntVector<u64>(0xf);
            fn_7100000250(reinterpret_cast<void (*)(void*)>(fn_7100fca440), &state->finished, g_unk_7101a19000);
            __cxa_guard_release(&state->guard);
        }
    }
    base::global::CRntVector<u64>& finished = state->finished;

    finished.count = 0;
    for (auto it = table->begin(), end = table->end(); it != end; ++it) {
        UnkSweptSound* sound = (*it).Get();
        if (!sound || sound->finished)
            finished.PushBack(it.Key());
    }

    for (u32 i = 0; i < finished.count; ++i) {
        auto found = table->Find(*fn_71000d3b38(&finished, i));
        if (found != table->end())
            table->Erase(found);
    }
}
