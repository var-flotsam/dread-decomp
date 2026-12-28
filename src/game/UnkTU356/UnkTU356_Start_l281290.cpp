// Unit 356 (navigation mesh query state): starts a self-> It empties the state, takes the settings over, finds
// the cells of the two points and measures the way between them, then sets the status: ready, already at the goal
// (3), out of reach (4), no mesh (5) or nothing to start from (6), and tells the actor's component.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVectorOps.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavPathNode.h"
#include "game/UnkNavPathPoint.h"
#include "game/UnkTU356.h"
#include "game/UnkTU358.h"
#include "game/UnkTU367.h"
#include "types.h"

using base::math::CVector2D;

struct UnkNavQuery;
struct UnkNavQuery_2866a8;
struct UnkSettings_l282c4c;
struct UnkNavQueryState_l282e88;
struct UnkNavComponent;

void fn_71002866a8(UnkNavQuery_2866a8* self);
UnkSettings_l282c4c* fn_7100282c4c(UnkSettings_l282c4c* self, const UnkSettings_l282c4c* other);
void fn_7100286c8c(UnkNavQuery* self, UnkNavMesh* mesh);
bool fn_7100282e88(UnkNavQueryState_l282e88* self);
void fn_710028720c(UnkNavPathNode* self, UnkNavMesh* mesh, u16 cell, u8 side, u32 kind, const UnkNavPathPoint* pos);

// The navigation component of the query's actor.
struct UnkComponentVtbl_l281290 {
    u8 pad_0x0[0x558];
    void (*vf_0x558)(UnkNavComponent* self, const void* query);
};
struct UnkComponent_l281290 {
    const UnkComponentVtbl_l281290* vtbl;
};
struct UnkActor_l281290 {
    u8 pad_0x0[0x240];
    UnkComponent_l281290* component;
};

// The query: the settings the search runs with.
struct UnkQuery_l281290 {
    u8 pad_0x0[0x50];
    UnkActor_l281290* actor;
    u8 pad_0x58[0x8];
    u32 cell_flags;
    u8 pad_0x64[0xc];
    UnkNavPathPoint start;  // 0x70
    u16 start_cell;
    u8 start_side;
    u32 start_kind;  // 0x7c
    bool has_goal;   // 0x80
    UnkNavPathPoint goal;  // 0x84
    u8 pad_0x8c[0x1b8 - 0x8c];
};
static_assert(sizeof(UnkQuery_l281290) == 0x1b8, "UnkQuery_l281290 layout");

// What the search found: the point, its cell and side, and the way to the goal.
struct UnkFound_l281290 {
    UnkNavPathPoint point;
    u16 cell;
    u8 side;
    f32 distance;
    CVector2D direction;
};

// The node lists: counts with the storage behind them.
struct UnkNodes_l281290 {
    u32 free_count;
    u8 pad_0x4[0x2580];
    u32 node_count;  // 0x2584
    UnkNavPathNode nodes[1200];

    void Clear() {
        free_count = 0;
        for (u64 i = 0; i < node_count; ++i)
            fn_71002872f4(&nodes[i]);
        node_count = 0;
    }
};

struct UnkState_l281290 {
    UnkNavMesh* mesh;
    u32 open_count;  // 0x8
    u8 pad_0xc[0x2580];
    u32 closed_count;  // 0x258c
    u8 pad_0x2590[0x2580];
    UnkNodes_l281290 nodes;    // 0x4b10
    u32 status;                // 0x5dc18
    UnkQuery_l281290 query;    // 0x5dc20
    UnkFound_l281290 found;    // 0x5ddd8

    void ClearFound() {
        found.point.x = 0.0f;
        found.point.y = 0.0f;
        found.cell = 0xffff;
        found.side = 0xff;
        found.direction.y = 0.0f;
        found.direction.x = 0.0f;
        found.distance = 0.0f;
    }
};
static_assert(__builtin_offsetof(UnkState_l281290, nodes) == 0x4b10, "UnkState_l281290 layout");
static_assert(__builtin_offsetof(UnkState_l281290, status) == 0x5dc18, "UnkState_l281290 layout");
static_assert(sizeof(UnkState_l281290) == 0x5ddf0, "UnkState_l281290 layout");

// A search node on the stack.
struct UnkLocalNode_l281290 {
    alignas(UnkNavPathNode) u8 storage[sizeof(UnkNavPathNode)];  // the node; fn_710028720c constructs it

    UnkNavPathNode* Node() { return reinterpret_cast<UnkNavPathNode*>(storage); }

    UnkLocalNode_l281290(UnkNavMesh* mesh, u16 cell, u8 side, u32 kind, const UnkNavPathPoint& pos) {
        fn_710028720c(Node(), mesh, cell, side, kind, &pos);
    }
    ~UnkLocalNode_l281290() { fn_71002872f4(Node()); }
};

static inline const CVector2D& AsVector_7100281290(const UnkNavPathPoint& point) {
    return reinterpret_cast<const CVector2D&>(point);
}

// Tells the navigation component of the query's actor.
inline void Notify_7100281290(UnkQuery_l281290& query) {
    if (UnkActor_l281290* actor = query.actor)
        if (UnkComponent_l281290* component = actor->component)
            component->vtbl->vf_0x558(reinterpret_cast<UnkNavComponent*>(component), &query);
}

void fn_7100281290(UnkNavQueryState_b0202* state, const UnkSettings_l282c4c* settings) {
    UnkState_l281290* self = reinterpret_cast<UnkState_l281290*>(state);
    self->open_count = 0;
    self->closed_count = 0;
    self->nodes.Clear();
    self->status = 1;
    UnkQuery_l281290& query = self->query;
    fn_71002866a8(reinterpret_cast<UnkNavQuery_2866a8*>(&query));
    self->ClearFound();
    self->status = 2;
    fn_7100282c4c(reinterpret_cast<UnkSettings_l282c4c*>(&query), settings);
    fn_7100286c8c(reinterpret_cast<UnkNavQuery*>(&query), self->mesh);
    self->ClearFound();
    if (query.has_goal) {
        const UnkNavPathPoint start = query.start;
        const UnkNavPathPoint goal = query.goal;
        self->found.point = goal;
        self->found.direction = AsVector_7100281290(start) - AsVector_7100281290(goal);
        self->found.distance = Length(self->found.direction);
        self->found.direction.x = self->found.direction.x / self->found.distance;
        self->found.direction.y = self->found.direction.y / self->found.distance;
    }

    if (query.start_kind == 0) {
        self->status = 6;
    } else if (!self->mesh) {
        self->status = 5;
    } else if (!fn_7100282e88(reinterpret_cast<UnkNavQueryState_l282e88*>(self))) {
        self->status = 4;
    } else if (query.start_cell != 0xffff) {
        if (fn_71002af6fc(reinterpret_cast<UnkRegion_710027a41c*>(fn_710027a33c(self->mesh, query.start_cell)),
                      query.cell_flags)) {
            UnkLocalNode_l281290 node(self->mesh, query.start_cell, query.start_side, query.start_kind,
                                      UnkNavPathPoint(query.start));
            if (fn_7100283064(reinterpret_cast<UnkNavSearch*>(self), reinterpret_cast<const UnkNavStep*>(&node)))
                self->status = 3;
        }
    }
    Notify_7100281290(query);
}
