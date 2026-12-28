// UnkTU247: looks a key up in the source's table and copies its `count` floats into `out`; false when there is
// nothing to copy.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cstring>

#include "game/SaveListFlagsToPreviousAndOptionallyClear.h"
#include "types.h"

struct UnkSource_710020c780;  // the owner, as src/game_71001e2acc/fn_710020c780.cpp names it

// What this file reads of it.
struct UnkValueTableOwner {
    u8 pad_0x0[0x78];
    char* table;
};

static inline bool CanCopy(const u64& key, const f32* out) { return out && key != ~u64(0); }

bool fn_71001bc0b4(UnkSource_710020c780* source, const void* key, u32 count, f32* out) {
    const u64* id = static_cast<const u64*>(key);
    if (!CanCopy(*id, out))
        return false;
    const void* values = reinterpret_cast<const void*>(fn_710019964c(
        reinterpret_cast<UnkValueTableOwner*>(source)->table, reinterpret_cast<char*>(const_cast<u64*>(id))));
    if (!values)
        return false;
    std::memcpy(out, values, static_cast<s32>(count) * sizeof(f32));
    return true;
}
