// From translation unit 357 of data/tu_map.csv (0x710028659c-0x71002871cc, no class hint; its other
// functions are src/game_lo/fn_7100286624.cpp, the destructor, and fn_7100286798.cpp, which binds
// the actor): a navigation query of an actor, from a start point to a goal on the navigation mesh.
// fn_7100286c8c resolves both points' cells and collects the goal cell's sides that can be reached
// (asking the actor's component first, then the mesh near the goal).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/UnkNavActor.h"
#include "game/UnkNavComponent.h"
#include "game/UnkNavComponentVtbl.h"
#include "game/UnkNavMeshHit.h"
#include "game/UnkNavMeshHits.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkNavQuery.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU362.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;

struct UnkDirectionFilter;     // src/game/UnkDirectionFilter.cpp

bool fn_710027dab8(UnkNavMesh* mesh, const CVector2D* point, u16 cell, u32 flags, u64 filter_arg, u32 filter_arg2,
                   u32 filter_arg3, const UnkNavSideFilter& filter, UnkNavMeshHits* out);
bool fn_710027bbf0(UnkNavMesh* mesh, const CVector2D* point, u32 flags, u64 filter_arg, u32 filter_arg2,
                   u32 filter_arg3, UnkDirectionFilter* direction, UnkNavMeshHits* out, const void* arg_0x28,
                   const void* arg_0x30, const void* arg_0x38, f32 up, f32 down, f32 left, f32 right);

// The navigation component of the actor (+0x240): its sides for a goal cell (vf_0x548), and the
// result handed back (vf_0x550).
struct UnkNavComponent;

// What fn_710110c3d8 returns for the component: the name its links are kept under, at +0x30.
struct UnkNavGroupInfo {
    u8 pad_0x0[0x30];
    CStrId name;
};

// A callback as the original passes it: by value, with a copy constructor of its own.
template <class Callback>
struct UnkNavCallbackArg_l286c8c : Callback {
    UnkNavCallbackArg_l286c8c(const Callback& other) : Callback{other.ctx, other.fn} {}
    UnkNavCallbackArg_l286c8c(const UnkNavCallbackArg_l286c8c& other) : Callback{other.ctx, other.fn} {}
};
using UnkNavAnyArg_l286c8c = UnkNavCallbackArg_l286c8c<UnkNavCallback>;
using UnkNavFilterArg_l286c8c = UnkNavCallbackArg_l286c8c<UnkNavSideFilter>;
using UnkNavVerdictArg_l286c8c = UnkNavCallbackArg_l286c8c<UnkNavSegmentCallback>;

static inline UnkNavMeshManager* UnkNavManager() {
    if (!g_unk_71726a4510) {
        UnkNavMeshManager* m = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(m);
        g_unk_71726a4510 = m;
    }
    return g_unk_71726a4510;
}

// fn_710027bbf0 and fn_710027b780 (src/game/navmesh/CNavMesh.cpp) with their callbacks by value.
static inline bool FloodForSide_l286c8c(UnkNavMesh* mesh, const CVector2D* point, u32 flags, u64 filter_arg,
                                        u32 filter_arg2, u32 filter_arg3, UnkDirectionFilter* direction,
                                        UnkNavMeshHits* out, UnkNavAnyArg_l286c8c first,
                                        UnkNavFilterArg_l286c8c filter, UnkNavVerdictArg_l286c8c verdict, f32 up,
                                        f32 down, f32 left, f32 right) {
    return fn_710027bbf0(mesh, point, flags, filter_arg, filter_arg2, filter_arg3, direction, out, &first, &filter,
                         &verdict, up, down, left, right);
}

static inline bool SearchForSide_l286c8c(UnkNavMesh* mesh, const CVector2D* point, u32 flags, u64 filter_arg,
                                         u32 filter_arg2, u32 filter_arg3, UnkDirectionFilter* direction,
                                         UnkNavMeshHits* out, UnkNavFilterArg_l286c8c filter,
                                         UnkNavVerdictArg_l286c8c verdict) {
    return fn_710027b780(mesh, point, flags, filter_arg, filter_arg2, filter_arg3, direction, out, filter, verdict);
}

// Updates the query on `mesh`: the cells of the start and goal points (when not known yet), the
// actor's kept links (by the name its component gives, else "SP_Emmy"), and, when +0x80 is set and there
// are no sides yet, the goal cell's sides: from the component (vf_0x548), else from the goal cell,
// else from the side nearest the goal (flooding the cells around it, then through the tree) and
// the sides of the cells found. The component is told the result (vf_0x550). The actor is read
// without a check once +0x80 is found set, as in the game.
void fn_7100286c8c(UnkNavQuery* self, UnkNavMesh* mesh) {
    if (!mesh)
        return;
    if (self->start_cell == -1)
        self->start_cell = CNavMesh_FindCellIndexAtPoint(mesh, &self->start, 0);
    UnkNavActor* actor = self->actor;
    UnkNavGroupInfo* info = actor && actor->component ? fn_710110c3d8(actor->component) : nullptr;
    UnkNavMeshManager* manager = UnkNavManager();
    if (info)
        self->group = fn_7100ec13cc(manager, &info->name);
    else {
        CStrId name("SP_Emmy", true);
        self->group = fn_7100ec13cc(manager, &name);
    }
    if (!self->field_0x80)
        return;
    u16 cell = self->goal_cell;
    if (cell == 0xffff) {
        cell = CNavMesh_FindCellIndexAtPoint(mesh, &self->goal, self->flags);
        self->goal_cell = cell;
    }
    if (!(self->field_0x158 & 2))
        return;
    if (self->hits.count == 0) {
        if (UnkNavComponent* c = actor->component)
            c->vtable->vf_0x548(c, cell, self, self->hits.List());
        if (self->hits.count == 0) {
            fn_710027dab8(UnkNavManager()->navmesh, &self->goal, self->goal_cell, self->flags, self->field_0x190,
                          self->field_0x6c, self->field_0x68, self->filter, self->hits.List());
            if (self->hits.count == 0) {
                FloodForSide_l286c8c(UnkNavManager()->navmesh, &self->goal, self->flags, self->field_0x190,
                                     self->field_0x6c, self->field_0x68,
                                     reinterpret_cast<UnkDirectionFilter*>(self->direction), self->hits.List(),
                                     self->field_0x0, self->filter, self->field_0x40, 1000.0f, 400.0f, 700.0f, 700.0f);
                if (self->hits.count == 0) {
                    SearchForSide_l286c8c(UnkNavManager()->navmesh, &self->goal, self->flags, self->field_0x190,
                                          self->field_0x6c, self->field_0x68,
                                          reinterpret_cast<UnkDirectionFilter*>(self->direction), self->hits.List(),
                                          self->filter, self->field_0x40);
                }
                const u32 n = self->hits.count;
                for (u32 i = 0; i < n; ++i)
                    fn_710027dab8(UnkNavManager()->navmesh, &self->hits.At(i).point, self->hits.At(i).cell,
                                  self->flags, self->field_0x190, self->field_0x6c, self->field_0x68, self->filter,
                                  self->hits.List());
            }
        }
    }
    if (UnkNavComponent* c = actor->component)
        c->vtable->vf_0x550(c, self->goal_cell, self, self->hits.List());
}
