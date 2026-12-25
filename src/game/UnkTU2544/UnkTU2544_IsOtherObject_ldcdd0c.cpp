// CBossRushSurvivalConfiguration's unit (unit 2544): with a stage running, whether an object is any other than
// the one the stage names (by its second id when the first is empty).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPoolEntry;

struct UnkSurvivalObject_dcdd0c {
    u8 pad_0x0[0x18];
    StringPoolEntry* id;  // 0x18
};

struct UnkSurvivalStage_dcdd0c {
    u8 pad_0x0[0x8];
    CStrId primary;    // 0x8
    CStrId secondary;  // 0x10
    u8 pad_0x18[0x90];
};
static_assert(sizeof(UnkSurvivalStage_dcdd0c) == 0xa8, "layout");

struct UnkSurvivalConfiguration_dcdd0c {
    u8 pad_0x0[0xb8];
    bool active;  // 0xb8
    u8 pad_0xb9[0x47];
    u32 stage;  // 0x100
    u8 pad_0x104[0x34];
    UnkSurvivalStage_dcdd0c stages[13];  // 0x138
};

// The empty entry's address is worked out on integers: as pointers Clang swaps the cmp operands.
static inline bool IsEmpty(const StringPoolEntry* id) {
    return id == reinterpret_cast<const StringPoolEntry*>(reinterpret_cast<u64>(g_string_pool) + 0x10);
}

bool fn_7100dcdd0c(UnkSurvivalConfiguration_dcdd0c* self, UnkSurvivalObject_dcdd0c* object) {
    if (self->active) {
        u32 stage = self->stage;
        if (stage - 1 <= 11) {
            const UnkSurvivalStage_dcdd0c& s = self->stages[stage];
            const StringPoolEntry* id = IsEmpty(s.primary.data) ? s.secondary.data : s.primary.data;
            if (object && !IsEmpty(id) && object->id == id)
                return false;
            return true;
        }
    }
    return false;
}
