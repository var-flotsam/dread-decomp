// Unit 2571: reads three counters back from the game manager's blackboard (section 0x229 of the
// reflection id table), the names fn_7100ec6714 stores them under; the first two can be kept as they
// are. Marks the counters loaded when all three were there.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkStrIdHandleBox_7100ae986c.h"
#include "game/UnkTU2571.h"
#include "types.h"

using base::global::CStrId;

// The counters' names in the blackboard.

struct UnkCounters_ec6c58 {
    s32* counts;  // three
    bool loaded;  // 0x8
};

static inline const CStrId& Section() {
    return GameManagerIdTable().field_0x1148;
}

// Whether the blackboard holds a value under `name`.
static inline bool Has(CBlackboard* blackboard, UnkStrIdHandleBox_7100ae986c& name) {
    return fn_71010474f4(blackboard, Section(), name.get()->id);
}

// The int under `name` (zero when the section is missing).
static inline s32 ReadInt(CBlackboard* blackboard, UnkStrIdHandleBox_7100ae986c& name) {
    s32 value = 0;
    if (CBlackboard::CSection* s = fn_7101047270(blackboard, Section()))
        fn_7100395a30(s, name.get(), &value);
    return value;
}

// With `keep`, the first two counters are left as they are and count as read.
void fn_7100ec6c58(UnkCounters_ec6c58* self, bool keep) {
    self->loaded = false;
    CBlackboard* blackboard = &g_unk_7101d47310->field_0x968;
    u32 found = 0;
    for (u32 i = 0; i < 3; ++i) {
        UnkStrIdHandleBox_7100ae986c name(g_unk_71729ce1a0[i]);
        bool present = Has(blackboard, name);
        if (keep && i < 2) {
            ++found;
            continue;
        }
        self->counts[i] = 0;
        if (present) {
            self->counts[i] = ReadInt(blackboard, name);
            ++found;
        }
    }
    if (found == 3)
        self->loaded = true;
}
