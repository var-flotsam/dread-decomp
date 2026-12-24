// Copies of fn_710046f678 (src/game/CChozoRobotSoldierAIComponent/fn_710046f678.cpp) for other types, with their own callees and data (they name their own callees, data and strings; the comments describe the original): fn_71006ef540.
// Node routine that calls fn_71003ace0c and initialises or clears fields.
// Inferred names, layouts and comments are unchecked unless marked.
#include <new>

#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "game/CBehaviorTreeAIComponent.h"
#include "game/CBossAIComponent.h"
#include "types.h"

using base::global::CStrId;

struct UnkNode_71006ef540 {
    u8 pad_0x0[0x15a0];
    u64 field_0x15a0;
    u64 field_0x15a8;
};

void fn_71006ef540(UnkNode_71006ef540* self) {
    fn_71003695fc(self);
    self->field_0x15a8 = 0;
    self->field_0x15a0 = 0;
}
