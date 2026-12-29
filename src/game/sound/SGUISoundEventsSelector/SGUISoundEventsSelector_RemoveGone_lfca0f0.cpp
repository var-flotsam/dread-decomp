// Unit 2625 (sound::SGUISoundEventsSelector): drops every entry of the GUI's sound map whose sound is gone,
// gathering the keys first in a static list.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkAtExit.h"
#include "base/global/CRntVector.h"
#include "game/UnkSoundHandleTable.h"
#include "game/UnkTU101.h"
#include "game/sound/SGUISoundEventsSelector.h"
#include "game/sound/UnkSoundMap.h"
#include "types.h"

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

// Removes the entries stored under `keys`.
static inline void RemoveKeys(UnkSoundMap* map, const base::global::CRntVector<u64>& keys) {
    for (const u64& key : keys) {
        UnkSoundMapEntry* found = map->Find(key);
        if (found != map->entries + map->count)
            map->EraseAt(found - map->entries);
    }
}

// The function-local static (the keys to remove, kept between calls) and its guard.
struct UnkGoneStatic_lfca0f0 {
    u64 guard;
    u8 pad_0x8[0x30];
    base::global::CRntVector<u64> gone;  // 0x38
};
extern UnkGoneStatic_lfca0f0 g_unk_71729f0308 __attribute__((visibility("hidden")));

void fn_7100fca0f0(UnkStateSink* self) {
    UnkSoundMap* map = reinterpret_cast<UnkSoundMap*>(self);
    UnkGoneStatic_lfca0f0* state = &g_unk_71729f0308;
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&state->guard), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&state->guard)) {
            new (&state->gone) base::global::CRntVector<u64>(0xf);
            fn_7100000250(reinterpret_cast<void (*)(void*)>(fn_7100fca440), &state->gone, g_unk_7101a19000);
            __cxa_guard_release(&state->guard);
        }
    }
    base::global::CRntVector<u64>& gone = state->gone;

    gone.count = 0;
    if (map->count == 0)
        return;
    auto it = map->begin(), end = map->end();
    for (; it.entry != end.entry; ++it.entry) {
        if (Get(&(*it).sound) == Resolve(g_unk_7108b6c460)) {
            u32 index = it.entry - map->entries;
            gone.PushBack(map->keys[index]);
        }
    }
    RemoveKeys(map, gone);
}
