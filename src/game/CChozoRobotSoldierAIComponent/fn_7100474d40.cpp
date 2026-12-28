// CChozoRobotSoldierAIComponent's unit (tools/tu_map.py): the base answer (fn_710110a6bc); when it is 1
// and the actor the owner acts against is busy (+0x208, fn_71009e12d0) and the manager's node set does
// not take the owner (fn_7100475aac), 2 when the owner is the manager's attacking actor (+0x2a0), else 1.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../CChozoRobotSoldierDashSlashAttack/UnkRobotSoldierAttack_b49.h"
#include "game/UnkActor.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2702.h"
#include "types.h"

struct UnkNodeSet695_b43a1;

bool fn_7100475aac(UnkNodeSet695_b43a1* self, u64 v);
// As src/game/CYamplotXAIComponent/CYamplotXAIComponent_Nearest_l6f2de0.cpp declares it (three
// arguments, which this override passes through).
struct UnkYamplotXAIView_l6f2de0;
struct UnkYamplotXCandidate_l6f2de0;
struct UnkYamplotXPosOverride_l6f2de0;

struct UnkRobotSoldierManager_l474d40 {
    u8 pad_0x0[0x228];
    u8 node_set[0x78];  // 0x228
    UnkActor* actor;    // 0x2a0
};

struct UnkRobotSoldierAI_l474d40 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
};

static inline UnkRobotSoldierManager_l474d40* Manager_l474d40() {
    return reinterpret_cast<UnkRobotSoldierManager_l474d40*>(GetRobotSoldierManager());
}

// NON_MATCHING(functional): Control flow differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
s32 fn_7100474d40(UnkRobotSoldierAI_l474d40* self, const UnkYamplotXCandidate_l6f2de0* candidates,
                  const UnkYamplotXPosOverride_l6f2de0* over) {
    s32 result = fn_710110a6bc(reinterpret_cast<UnkYamplotXAIView_l6f2de0*>(self), candidates, over);
    UnkActor* target;
    if (result == 1 && (target = fn_7100d7c990(self->owner)) && target->field_0x208 &&
        fn_71009e12d0(target->field_0x208) &&
        !fn_7100475aac(reinterpret_cast<UnkNodeSet695_b43a1*>(Manager_l474d40()->node_set),
                       reinterpret_cast<u64>(self->owner)))
        return Manager_l474d40()->actor == self->owner ? 2 : 1;
    return result;
}
