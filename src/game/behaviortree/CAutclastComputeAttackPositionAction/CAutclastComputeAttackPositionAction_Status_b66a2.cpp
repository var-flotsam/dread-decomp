// behaviortree::CAutclastComputeAttackPositionAction unit (tools/tu_map.py, the name from reflection): the
// status it reports, 6 while its flag at +0x38 is clear, else 5.
// Inferred names, layouts and comments are unchecked unless marked.
#include "types.h"

struct UnkAutclastComputeAttackPositionAction_b66a2 {
    u8 pad_0x0[0x38];
    bool done;
};

s32 CAutclastComputeAttackPositionAction_GetStatus(UnkAutclastComputeAttackPositionAction_b66a2* self) {
    return self->done ? 5 : 6;
}
