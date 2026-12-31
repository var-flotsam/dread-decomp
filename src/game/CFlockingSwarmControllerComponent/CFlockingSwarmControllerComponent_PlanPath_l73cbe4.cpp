// CFlockingSwarmControllerComponent unit: plans a navigation path for the swarm between two points,
// refusing when either point is off the mesh or when neither end's cell lies on the side the swarm
// wants and both lie on the same one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CFlockingSwarmControllerComponent.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU2568.h"
#include "game/UnkTU357.h"
#include "game/UnkTU367.h"
#include "types.h"

using base::math::CVector2D;

struct UnkStruct_7100286798;
struct UnkActor_7100286798;
struct UnkStruct_7100286624;

// The navigation query as this function fills it.
struct UnkSwarmNavQuery_l73cbe4 {
    u8 pad_0x0[0x154];
    u32 field_0x154;
    u8 pad_0x158[0x54];
    u32 field_0x1ac;
    u8 pad_0x1b0[0x8];
};
static_assert(sizeof(UnkSwarmNavQuery_l73cbe4) == 0x1b8, "UnkSwarmNavQuery_l73cbe4 placeholder layout");

struct UnkSwarmNavParams_l73cbe4 {
    u8 pad_0x0[0x58];
    u8 field_0x58;  // nonzero: the swarm wants cells with flag 2
    u8 pad_0x59[0x3ff];
    u32 field_0x458;
};

struct UnkSwarmComponent_l73cbe4 {
    u8 pad_0x0[0x30];
    UnkActor_7100286798* owner;
    u8 pad_0x38[0x2f0];
    UnkSwarmNavParams_l73cbe4* params;  // +0x328
};

static inline UnkNavMeshManager* NavMeshManager_710073cbe4() {
    if (!g_unk_71726a4510) {
        UnkNavMeshManager* m = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(m);
        g_unk_71726a4510 = m;
    }
    return g_unk_71726a4510;
}

// The cell flag that says which side it lies on.
enum { UnkSwarmCell_Side = 2 };

bool fn_710073cbe4(UnkRedenkiSwarm_ovb0084* swarm, CVector2D* from, CVector2D* to, UnkRedenkiScratch_ovb0084* path,
                   bool any_side) {
    UnkSwarmComponent_l73cbe4* self = reinterpret_cast<UnkSwarmComponent_l73cbe4*>(swarm);
    UnkNavMeshManager* manager = NavMeshManager_710073cbe4();
    UnkNavMesh* mesh = manager->navmesh;
    u16 from_cell = CNavMesh_FindCellIndexAtPoint(mesh, from, 0);
    if (from_cell == 0xffff)
        return false;
    u16 to_cell = CNavMesh_FindCellIndexAtPoint(mesh, to, 0);
    if (to_cell == 0xffff)
        return false;

    UnkSwarmNavQuery_l73cbe4 query;
    UnkNavQuery* q = reinterpret_cast<UnkNavQuery*>(&query);
    fn_710028659c(q);
    fn_7100286920(q, from, from_cell, 0xff);
    fn_7100286964(q, to, to_cell, nullptr);
    InitNavQueryFromActor(reinterpret_cast<UnkStruct_7100286798*>(&query), self->owner);
    query.field_0x1ac = self->params->field_0x458;

    bool result = false;
    bool plan = true;
    if (!any_side) {
        const u32 from_flags = fn_71002b009c(&fn_710027a328(mesh, from_cell));
        u32 same_side = 0;
        u32 starts_wrong = 0;  // nonzero: the route starts on the side the swarm doesn't want
        if ((self->params->field_0x58 != 0) != ((from_flags & UnkSwarmCell_Side) != 0)) {
            const u32 to_flags = fn_71002b009c(&fn_710027a328(mesh, to_cell));
            const u32 crossing = (from_flags ^ to_flags) & UnkSwarmCell_Side;
            same_side = crossing == 0;
            starts_wrong = same_side | crossing;
        }
        if (!starts_wrong)
            query.field_0x154 = 2;
        else if (same_side)
            plan = false;
    }
    if (plan)
        result = fn_7100ebfa6c(manager, q, path);
    fn_7100286624(reinterpret_cast<UnkStruct_7100286624*>(&query));
    return result;
}
