// Unit 2702 (hint CAIComponent): the base side check: whether the AI may cross side `side` of navmesh
// cell `id`, by the blocked-sides map and the navmesh's own test.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/GetOrGrowOwnedListAt.h"
#include "game/UnkActor.h"
#include "game/UnkChozoRobotSoldierAI.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU2702.h"
#include "types.h"

bool fn_71002b106c(UnkNavMesh* mesh, u16 cell_id, u8 side, u32 cell_flags, u32 neighbour_flags, u32* reason);

static inline bool ChecksBlocked(UnkChozoRobotSoldierAI_b66a2* ai) {
    if (!ai->settings->field_0x48a && fn_7100d7c990(ai->actor)) {
        const UnkAIState_l10f3cc& state = ai->state;
        if (state.field_0x0 && state.field_0x1 && !state.field_0x2)
            return state.field_0x3 != 0;
    }
    return true;
}

bool fn_710110f3cc(UnkChozoRobotSoldierAI_b66a2* self, u16 id, u32 a2, void* a3, void* a4, void* a5, u32 a6, u32 a7) {
    if (ChecksBlocked(self) && a5 &&
        fn_71002882d0(a5, id, a2))
        return false;
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(sizeof(UnkNavMeshManager), 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    if (manager->navmesh) {
        u32 reason = 0;
        if (!fn_71002b106c(manager->navmesh, id, a2, a6, a7, &reason))
            return false;
    }
    return true;
}
