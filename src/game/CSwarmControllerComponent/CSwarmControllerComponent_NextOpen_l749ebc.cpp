// CSwarmControllerComponent's unit (1163): whether a swarm member and the next member of its group stand
// in navigation-mesh cells that are both open (neither cell's +0x68 timer says otherwise).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU39.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// A swarm member (its vf_0x18 gives its position).
struct UnkSwarmMember_l749ebc {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual const CVector3D* GetPosition();  // vf_0x18
};

// A group of members.
struct UnkSwarmGroup_l749ebc {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual u32 Count();                            // vf_0x28
    virtual UnkSwarmMember_l749ebc* At(u32 index);  // vf_0x30
};

// A member's place: its group and its index in the group.
struct UnkSwarmSlot_l749ebc {
    u32 group;
    u32 index;

    UnkSwarmSlot_l749ebc(u32 group_, u32 index_) : group(group_), index(index_) {}
};

struct UnkSwarmController_l749ebc;
struct UnkSwarmControllerVtable_l749ebc {
    void* pad_0x0[0x1a8 / 8];
    UnkSwarmGroup_l749ebc* (*GetGroup)(UnkSwarmController_l749ebc* self, u32 group);  // 0x1a8
};
struct UnkSwarmController_l749ebc {
    UnkSwarmControllerVtable_l749ebc* vtable;
};

// The cell's state object (+0x68): its timer at +0x18.
struct UnkNavCellState_l749ebc {
    u8 pad_0x0[0x18];
    u8 timer[0x8];  // 0x18
};
struct UnkNavMeshCellState_l749ebc {
    u8 pad_0x0[0x68];
    UnkNavCellState_l749ebc* state;  // 0x68
};

static inline UnkNavMeshManager* NavMeshManager_l749ebc() {
    if (!g_unk_71726a4510) {
        UnkNavMeshManager* m = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(m);
        g_unk_71726a4510 = m;
    }
    return g_unk_71726a4510;
}

static inline UnkSwarmGroup_l749ebc* Group_l749ebc(UnkSwarmController_l749ebc* self, u32 group) {
    return self->vtable->GetGroup(self, group);
}

// The slot after `slot` in its group, wrapping around.
static inline UnkSwarmSlot_l749ebc NextSlot_l749ebc(UnkSwarmController_l749ebc* self, const UnkSwarmSlot_l749ebc& slot) {
    UnkSwarmGroup_l749ebc* group = Group_l749ebc(self, slot.group);
    if (!group)
        return slot;
    u32 count = group->Count();
    u32 index = slot.index;
    u32 following = index == count - 1 ? 0 : index + 1;
    return UnkSwarmSlot_l749ebc(slot.group, count == 0 ? index : following);
}

static inline UnkSwarmMember_l749ebc* Member_l749ebc(UnkSwarmController_l749ebc* self, const UnkSwarmSlot_l749ebc& slot) {
    UnkSwarmGroup_l749ebc* group = Group_l749ebc(self, slot.group);
    if (group && slot.index < group->Count())
        return group->At(slot.index);
    return nullptr;
}

static inline bool IsClosed_l749ebc(UnkNavMeshCell* cell) {
    return fn_710002fb70(reinterpret_cast<UnkNavMeshCellState_l749ebc*>(cell)->state->timer);
}

struct UnkSwarmController_l74e028;
struct UnkSwarmSlot_l74e028;

bool fn_7100749ebc(UnkSwarmController_l74e028* controller, UnkSwarmSlot_l74e028* place) {
    auto* self = reinterpret_cast<UnkSwarmController_l749ebc*>(controller);
    auto* slot = reinterpret_cast<const UnkSwarmSlot_l749ebc*>(place);
    UnkSwarmSlot_l749ebc next = NextSlot_l749ebc(self, *slot);
    UnkSwarmMember_l749ebc* member = Member_l749ebc(self, *slot);
    UnkSwarmMember_l749ebc* neighbour = Member_l749ebc(self, next);

    CVector2D from;
    fn_710007b430(&from, member->GetPosition());
    CVector2D to;
    fn_710007b430(&to, neighbour->GetPosition());

    UnkNavMesh* mesh = NavMeshManager_l749ebc()->navmesh;
    u16 fromCell = CNavMesh_FindCellIndexAtPoint(mesh, &from, 0);
    u16 toCell = CNavMesh_FindCellIndexAtPoint(mesh, &to, 0);
    if (fromCell == 0xffff || toCell == 0xffff)
        return false;
    UnkNavMeshCell* a = fn_710027a328(mesh, fromCell);
    UnkNavMeshCell* b = fn_710027a328(mesh, toCell);
    return !IsClosed_l749ebc(a) && !IsClosed_l749ebc(b);
}
