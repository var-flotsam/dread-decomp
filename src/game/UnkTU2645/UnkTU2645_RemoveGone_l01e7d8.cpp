// Unit 2645: drops every entry of a keyed sound-handle table whose sound is gone, gathering the keys first in a
// static list.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkAtExit.h"
#include "base/global/CRntVector.h"
#include "game/UnkSoundHandleTable.h"
#include "game/UnkTU101.h"
#include "game/sound/SGUISoundEventsSelector.h"
#include "types.h"

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

// The function-local static (the keys to remove, kept between calls) and its guard.
struct UnkGoneStatic_l01e7d8 {
    u64 guard;
    u8 pad_0x8[0x28];
    base::global::CRntVector<u64> gone;  // 0x30
};
extern UnkGoneStatic_l01e7d8 g_unk_71729f8410 __attribute__((visibility("hidden")));

void fn_710101e7d8(void* self) {
    UnkSoundHandleTable* table = static_cast<UnkSoundHandleTable*>(self);
    UnkGoneStatic_l01e7d8* state = &g_unk_71729f8410;
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&state->guard), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&state->guard)) {
            new (&state->gone) base::global::CRntVector<u64>(0xf);
            fn_7100000250(reinterpret_cast<void (*)(void*)>(fn_7100fca440), &state->gone, g_unk_7101a19000);
            __cxa_guard_release(&state->guard);
        }
    }
    base::global::CRntVector<u64>& gone = state->gone;

    gone.count = 0;
    if (table->count == 0)
        return;
    auto it = table->begin(), end = table->end();
    for (; it.handle != end.handle; ++it.handle) {
        if (Get(&*it) == Resolve(g_unk_7108b6c460)) {
            u32 index = it.handle - table->handles;
            gone.PushBack(table->keys[index]);
        }
    }
    RemoveKeys(table, gone);
}
