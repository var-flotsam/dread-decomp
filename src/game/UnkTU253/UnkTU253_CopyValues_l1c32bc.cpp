// UnkTU253: looks a key up in the source's table and copies its `count` floats into `out`; false when there is
// nothing to copy.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cstring>

#include "game/SaveListFlagsToPreviousAndOptionallyClear.h"
#include "game/UnkTU253.h"
#include "types.h"

// What this file reads of an UnkSource_710020c780 (src/game_71001e2acc/fn_710020c780.cpp).
struct UnkValueTableOwner {
    u8 pad_0x0[0x78];
    char* table;
};

static inline bool CanCopy(const u64& key, const f32* out) { return out && key != ~u64(0); }

bool fn_71001c32bc(UnkSource_710020c780* source, const u64* key, u32 count, f32* out) {
    if (!CanCopy(*key, out))
        return false;
    const void* values = reinterpret_cast<const void*>(fn_710019964c(
        reinterpret_cast<UnkValueTableOwner*>(source)->table, reinterpret_cast<char*>(const_cast<u64*>(key))));
    if (!values)
        return false;
    std::memcpy(out, values, static_cast<s32>(count) * sizeof(f32));
    return true;
}
