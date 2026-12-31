// CChozoRobotSoldierAIComponent's unit (tools/tu_map.py): the base answer (fn_710110a6bc); when it is 1
// and the actor the owner acts against is busy (+0x208, fn_71009e12d0) and the owner is not the only actor
// in the manager's set (fn_7100475aac), 2 when the owner is the manager's attacking actor (+0x2a0), else 1.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/IsActor_0x2a0.h"
#include "game/UnkActor.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2702.h"
#include "types.h"

struct UnkNodeSet695_b43a1;

bool fn_7100475aac(UnkNodeSet695_b43a1* self, u64 v);

struct UnkRobotSoldierAI_l474d40 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
};

static inline UnkManager_71726af468* Manager_l474d40() {
    if (!g_unk_71726af468) {
        UnkManager_71726af468* m = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(m);
        g_unk_71726af468 = m;
    }
    return g_unk_71726af468;
}

static inline bool IsCurrent_l474d40(UnkRobotSoldierAI_l474d40* self) {
    return IsActor_0x2a0(Manager_l474d40(), self->owner);
}

static inline bool TargetIsBusy_l474d40(UnkRobotSoldierAI_l474d40* self) {
    UnkActor* target = fn_7100d7c990(self->owner);
    return target && target->field_0x208 && fn_71009e12d0(target->field_0x208);
}

static inline bool IsLast_l474d40(UnkRobotSoldierAI_l474d40* self) {
    return fn_7100475aac(reinterpret_cast<UnkNodeSet695_b43a1*>(Manager_l474d40()->field_0x228),
                         reinterpret_cast<u64>(self->owner));
}

s32 fn_7100474d40(UnkRobotSoldierAI_l474d40* self, const UnkYamplotXCandidate_l6f2de0* candidates,
                  const UnkYamplotXPosOverride_l6f2de0* over) {
    s32 result = fn_710110a6bc(reinterpret_cast<UnkYamplotXAIView_l6f2de0*>(self), candidates, over);
    if (result == 1 && TargetIsBusy_l474d40(self) && !IsLast_l474d40(self) && IsCurrent_l474d40(self))
        result = 2;
    return result;
}
