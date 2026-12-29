// Unit 2626: with `all`, stops every live sound of a keyed sound-handle table and empties it;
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

// Walks the handles whose sound is still alive.
struct UnkLiveSounds_2626 {
    UnkSweptSoundHandle* current;
    UnkSweptSoundHandle* end;

    // Moves on to the next live handle, the current one included; false when there is none.
    bool FindLive() {
        for (; current != end; ++current) {
            if (current->Get())
                return true;
        }
        return false;
    }
    UnkSweptSound* operator*() const { return current->Get(); }
    void operator++() { ++current; }
};

static inline UnkLiveSounds_2626 Live(const UnkSweptSoundTable& table) {
    return {table.handles, table.handles + table.count};
}

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

// The function-local static (the keys to remove, kept between calls) and its guard.
struct UnkFinishedStatic_lfcdbb8 {
    u64 guard;
    u8 pad_0x8[0x40];
    base::global::CRntVector<u64> finished;  // 0x48
};
extern UnkFinishedStatic_lfcdbb8 g_unk_71729f0558 __attribute__((visibility("hidden")));

void fn_7100fcdbb8(void* self, bool all) {
    UnkSweptSoundTable* table = static_cast<UnkSweptSoundTable*>(self);
    if (all) {
        for (UnkLiveSounds_2626 it = Live(*table); it.FindLive(); ++it)
            fn_7100105034(*it);
        table->count = 0;
        return;
    }

    UnkFinishedStatic_lfcdbb8* state = &g_unk_71729f0558;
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
