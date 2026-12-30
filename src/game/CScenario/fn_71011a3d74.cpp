// The CScenario unit: looks `*key` up in the three arrays of 0x60-byte groups of the object behind the
// game manager's +0x608 (game/UnkGameManager.h), each group searched by fn_71002636b0; null when no
// group has it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGameManager.h"
#include "game/UnkScenario.h"

void* fn_71002636b0(UnkBoundMap_b260* group, const u64* key);

static inline void* Find(UnkLinkSets_l25bda0* groups, const u64* key) {
    for (UnkBoundMap_b260 *g = groups->field_0x8.values, *end = g + groups->field_0x8.count; g != end; ++g)
        if (void* found = fn_71002636b0(g, key))
            return found;
    return nullptr;
}

// NON_MATCHING(functional): Control flow differ from the original (an empty third array returns through its own copy of the epilogue, where the original shares one); behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
void* fn_71011a3d74(UnkGameManagerSub_0x608* points, const u64* key) {
    auto* self = reinterpret_cast<UnkScenario*>(points);
    if (void* found = Find(&self->field_0x20[0], key))
        return found;
    if (void* found = Find(&self->field_0x20[1], key))
        return found;
    return Find(&self->field_0x20[2], key);
}
