// Unit 356 of tools/tu_map.py (navmesh query state, src/game/navmesh/UnkNavMeshQueryState.cpp): the
// query state's reset, the search driver that runs it to the end and builds the path, and the one that
// hands each opened node's cell to a callback until it answers.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/global/CRntVector.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkNavPathNode.h"
#include "game/UnkTU356.h"
#include "game/UnkTU357.h"
#include "game/UnkTU358.h"
#include "types.h"

struct UnkNavQuery;
struct UnkStruct_7100286624;
struct UnkNavPathNode;

// The reset: destroys the query, the nodes and clears the lists.
void fn_7100281134(UnkNavQueryState_b0202* self) {
    fn_7100286624(reinterpret_cast<UnkStruct_7100286624*>(&self->query));
    for (u64 i = 0; i < self->third.node_count; ++i)
        fn_71002872f4(reinterpret_cast<UnkNavPathNode*>(&self->third.nodes[i]));
    self->third.node_count = 0;
    self->third.count = 0;
    self->second_count = 0;
    self->open_count = 0;
}

// The step loop: opens nodes (fn_71002814e8) until it has nothing left to do, then, for a finished
// search, asks fn_7100281a24 to build the path in `path` and records the goal's cell in it.
struct UnkNavMeshPathIds;
bool fn_71002814e8(UnkNavQueryState_b0202* self);
struct UnkSettings_l282c4c;
void fn_7100281290(UnkNavQueryState_b0202* self, const UnkSettings_l282c4c* settings);
bool fn_7100281a24(UnkNavQueryState_b0202* self, UnkNavPathNode* node, UnkNavMeshPathIds* path);
void SNavMeshPath_AddUniqueId(UnkNavMeshPathIds* self, s16 id);

bool fn_71002811b4(UnkNavQueryState_b0202* self, void* settings, UnkNavMeshPathIds* path) {
    fn_7100281290(self, static_cast<const UnkSettings_l282c4c*>(settings));
    while (fn_71002814e8(self)) {
    }
    UnkNavQueryPart_b0202* query = &self->query;
    UnkNavPathNode* node;
    if (self->status == 3) {
        node = self->open_count ? *reinterpret_cast<UnkNavPathNode**>(&self->open_storage[0]) : nullptr;
    } else if (self->status == 4) {
        if (query->start_cell != -1)
            return false;
        node = nullptr;
    } else {
        return false;
    }
    if (!fn_7100281a24(self, node, path))
        return false;
    u16 cell = CNavMesh_FindCellIndexAtPoint(self->mesh, &query->goal, 1);
    if ((u16)~cell != 0)
        SNavMeshPath_AddUniqueId(path, cell);
    return true;
}

// A callback: a context and a function over a cell and the query's result.
struct UnkNavCellCallback_b0202 {
    void* ctx;
    void* (*fn)(void* ctx, UnkNavMeshCell* cell, void* result);
};

struct UnkNavQueryResult_b46a1;
void ResetSearchQueryResult(UnkNavQueryResult_b46a1* result);

static inline UnkNavMeshManager* GetRegistry() {
    UnkNavMeshManager* registry = g_unk_71726a4510;
    if (!registry) {
        registry = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(registry);
        g_unk_71726a4510 = registry;
    }
    return registry;
}

// Runs the search, calling `callback` after each step with the cell of the first open node until one answers.
void* fn_7100282b3c(UnkNavQueryState_b0202* self, void* settings, UnkNavCellCallback_b0202* callback) {
    fn_7100281290(self, static_cast<const UnkSettings_l282c4c*>(settings));
    UnkNavQueryPart_b0202* query = &self->query;
    if (query->to_goal)
        ResetSearchQueryResult(reinterpret_cast<UnkNavQueryResult_b46a1*>(query));
    while (fn_71002814e8(self)) {
        if (!self->open_count)
            break;
        UnkNavPathNode* node = *reinterpret_cast<UnkNavPathNode**>(&self->open_storage[0]);
        if (!node)
            break;
        UnkNavMeshManager* registry = GetRegistry();
        u16 cell = node->cell;
        if (cell == 0xffff)
            continue;
        UnkNavMeshCell* mesh_cell = &fn_710027a328(registry->navmesh, cell);
        if (callback->fn) {
            if (void* r = callback->fn(callback->ctx, mesh_cell, query))
                return r;
        }
    }
    return nullptr;
}
