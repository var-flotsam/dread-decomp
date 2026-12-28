// Three tests in the CEmmyAIComponent unit, one code with a different id: whether the string id
// the blackboard at +0x1260 holds under the property g_unk_71726e20a8 (in the section the id table
// names at +0x1b58) equals a fixed id (fn_710051d464 reads it; an empty id when the section or the
// property is missing). The read follows src/game/CScenario.cpp's fn_71011a2500.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CBlackboard.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU811.h"
#include "game/behaviortree/CEmmyPatrolAction.h"
#include "game/behaviortree/CEmmyPatrolSearchingAction.h"
#include "game/behaviortree/CEmmySearchingAction.h"
#include "types.h"

using base::global::CStrId;

// The ids compared with, declared as raw storage (as CEmmyStateOverrideLogicAction_SetUp_b55.cpp does
// g_unk_71726ded60).

struct UnkEmmyStateIdTest_b56a3 {
    u8 pad_0x0[0x1260];
    CBlackboard blackboard;
};

namespace {

// A string id built empty inline (as CScenario.cpp's UnkScenarioEmptyStrId).
struct UnkEmptyStrId_b56a3 {
    union {
        CStrId id;
    };

    UnkEmptyStrId_b56a3() {
        id.data = nullptr;
        if (!g_string_pool)
            base::global::EnsureStringPool();
        id.data = &g_string_pool->empty;
    }
    ~UnkEmptyStrId_b56a3() { id.~CStrId(); }
};

}  // namespace

static inline __attribute__((always_inline)) bool IsStateId_b56a3(UnkEmmyStateIdTest_b56a3* self, const CStrId& want) {
    UnkEmptyStrId_b56a3 value;
    CBlackboard* blackboard = &self->blackboard;
    const CStrId& section = *reinterpret_cast<const CStrId*>(reinterpret_cast<char*>(&GameManagerIdTable()) + 0x1b58);
    if (CBlackboard::CSection* s = fn_7101047270(blackboard, section))
        fn_710051d464(s, g_unk_71726e20a8, &value.id);
    return value.id.data == want.data;
}

bool fn_7100543b30(UnkEmmyStateIdTest_b56a3* self) { return IsStateId_b56a3(self, *reinterpret_cast<const CStrId*>(g_unk_71726df1a0)); }
bool fn_710054ad2c(UnkEmmyStateIdTest_b56a3* self) { return IsStateId_b56a3(self, *reinterpret_cast<const CStrId*>(g_unk_71726ded60)); }
bool fn_710054aecc(UnkEmmyStateIdTest_b56a3* self) { return IsStateId_b56a3(self, *reinterpret_cast<const CStrId*>(g_unk_71726df038)); }
