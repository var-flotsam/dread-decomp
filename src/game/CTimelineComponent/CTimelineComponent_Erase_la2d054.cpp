// CTimelineComponent unit: erases one entry of the keyed track table (values are unique_ptrs with a
// std::function deleter, keys in a parallel array), moving the later ones down, and returns the entry now in
// its place.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

// The original has several copies of libc++'s std::__throw_bad_function_call; this unit calls the one at
// 0x7100a2e300, so it is declared under that address before <functional> defines it.
// Only the matching compiler needs the label: elsewhere one copy serves every unit.
#if defined(__clang__) && __clang_major__ <= 9
namespace std {
inline namespace __1 {
[[noreturn]] void __throw_bad_function_call() asm("fn_7100a2e300");
}  // namespace __1
}  // namespace std
#endif

#include <functional>
#include <memory>
#include <new>
#include <utility>

#include "game/UnkTimelineComponent.h"
#include "types.h"

struct UnkTimelineTrack_ovb0089;
using UnkTimelineTrackPtr_ovb0089 =
    std::unique_ptr<UnkTimelineTrack_ovb0089, std::function<void(UnkTimelineTrack_ovb0089*)>>;

static inline UnkTimelineTrackPtr_ovb0089* Tracks(UnkKeyedTable* table) {
    return reinterpret_cast<UnkTimelineTrackPtr_ovb0089*>(table->values);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
UnkTableEntry* fn_7100a2d054(UnkKeyedTable* table, UnkTableEntry* entry) {
    u32 index = entry - table->values;
    Tracks(table)[index].~UnkTimelineTrackPtr_ovb0089();
    if (table->count > 1 && index != table->count - 1) {
        UnkTimelineTrackPtr_ovb0089* from = &Tracks(table)[index + 1];
        UnkTimelineTrackPtr_ovb0089* to = from - 1;
        for (u32 i = index; i < table->count - 1; ++i, ++from, ++to) {
            new (to) UnkTimelineTrackPtr_ovb0089(std::move(*from));
            from->~UnkTimelineTrackPtr_ovb0089();
        }
        u64* key = &table->keys[index];
        for (u32 i = index; i < table->count - 1; ++i, ++key)
            key[0] = key[1];
    }
    --table->count;
    return &table->values[index];
}
