// The CScenario unit: looks `*key` up in the three arrays of 0x60-byte groups of the object behind the
// game manager's +0x608 (game/UnkGameManager.h), each group searched by fn_71002636b0; null when no
// group has it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGameManager.h"
#include "game/UnkScenario.h"

struct UnkScenarioGroup_011a3d74 {
    u8 data[0x60];
};

struct UnkScenarioGroups_011a3d74 {
    UnkScenarioGroup_011a3d74* data;
    u8 pad_0x8[8];
    u32 count;
};

void* fn_71002636b0(UnkScenarioGroup_011a3d74* group, const u64* key);

static inline void* Find(UnkScenarioGroups_011a3d74* groups, const u64* key) {
    for (UnkScenarioGroup_011a3d74 *g = groups->data, *end = g + groups->count; g != end; ++g)
        if (void* found = fn_71002636b0(g, key))
            return found;
    return nullptr;
}

// NON_MATCHING(functional): Control flow differ from the original (an empty third array returns through its own copy of the epilogue, where the original shares one); behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
void* fn_71011a3d74(UnkGameManagerSub_0x608* points, const u64* key) {
    auto* self = reinterpret_cast<UnkScenario*>(points);
    if (void* found = Find(reinterpret_cast<UnkScenarioGroups_011a3d74*>(&self->field_0x20[8]), key))
        return found;
    if (void* found = Find(reinterpret_cast<UnkScenarioGroups_011a3d74*>(&self->field_0xe8[8]), key))
        return found;
    return Find(reinterpret_cast<UnkScenarioGroups_011a3d74*>(&self->field_0x1b0[8]), key);
}
