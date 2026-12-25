// Unit 356 (navigation mesh query state): one step of the search. It takes the cheapest open node, stops when that
// one reaches the goal, and opens the nodes it leads to: through the links, and through the sides of its cell or
// the sides next to its own. Returns whether the search goes on.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "base/math/CVector.h"
#include "game/InitNavQueryFromActor.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavPathNode.h"
#include "game/UnkTU356.h"
#include "game/UnkTU367.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

using base::math::CVector2D;
using Mesh = UnkNavMesh;

struct UnkUnit357Object;
struct UnkObject_0x100;
struct UnkNavSearchState;
struct UnkNavNodeHead;
struct UnkTU356Search;
struct UnkTU356Node;
struct UnkNavOpenNode_l281838;

struct UnkSize2f {
    f32 x, y;
    UnkSize2f(f32 x, f32 y) : x(x), y(y) {}
    UnkSize2f(const UnkSize2f& o) : x(o.x), y(o.y) {}
};

typedef base::UnkCountedArray<UnkNavOpenNode_l281838*, 1200> UnkNavOpenList_l281838;

void fn_7100281838(UnkNavOpenList_l281838* open);
void fn_7100283970(UnkNavMeshQueryState* self);
u32 fn_7100283204(UnkNavSearchState* self, UnkNavNodeHead* node);
u32 fn_71002842e4(UnkTU356Search* self, UnkTU356Node* node);
bool fn_710027c7c4(Mesh* mesh, u16* cell, u8* side, u32 flags, f32 limit);

// The query, as far as the step reads it.
struct UnkQuery_l2814e8 {
    u8 pad_0x0[0x60];
    u32 cell_flags;  // 0x60
    u8 pad_0x64[0x14];
    u16 start_cell;  // 0x78
    u8 pad_0x7a[0x6];
    bool has_goal;  // 0x80
    u8 pad_0x81[0xb];
    u16 goal_cell;  // 0x8c
};

struct UnkState_l2814e8 {
    UnkNavMesh* mesh;
    UnkNavFixedArray<UnkNavPathNode*, 1200> open;    // 0x8
    UnkNavFixedArray<UnkNavPathNode*, 1200> closed;  // 0x258c
    UnkNavFixedArray<UnkNavPathNode*, 1200> others;  // 0x4b10
    u8 pad_0x7094[0x5dc18 - 0x7094];
    u32 status;  // 0x5dc18
    u8 pad_0x5dc1c[0x4];
    UnkQuery_l2814e8 query;  // 0x5dc20
};
static_assert(__builtin_offsetof(UnkState_l2814e8, closed) == 0x258c, "UnkState_l2814e8 layout");
static_assert(__builtin_offsetof(UnkState_l2814e8, others) == 0x4b10, "UnkState_l2814e8 layout");
static_assert(__builtin_offsetof(UnkState_l2814e8, query) == 0x5dc20, "UnkState_l2814e8 layout");

static const f32 kDiagonal = 0.70710677f;

static inline bool IsCellOpen_71002814e8(UnkState_l2814e8* self, u16 cell) {
    return fn_71002af6fc(reinterpret_cast<UnkRegion_710027a41c*>(fn_710027a33c(self->mesh, cell)),
                         self->query.cell_flags);
}

static inline UnkSize2f SizeAt_71002814e8(UnkState_l2814e8* self, const UnkNavPathNode* node) {
    return fn_7100286a0c(reinterpret_cast<UnkUnit357Object*>(&self->query), node->field_0x108);
}

static inline void FollowLinks_71002814e8(UnkState_l2814e8* self, UnkNavPathNode* node) {
    fn_7100283204(reinterpret_cast<UnkNavSearchState*>(self), reinterpret_cast<UnkNavNodeHead*>(node));
    fn_71002842e4(reinterpret_cast<UnkTU356Search*>(self), reinterpret_cast<UnkTU356Node*>(node));
}

static inline void Open_71002814e8(UnkState_l2814e8* self, u16 cell, u8 side, UnkNavPathNode* parent) {
    fn_710028340c(reinterpret_cast<UnkNavMeshQueryState*>(self), cell, side, parent, nullptr);
}

static inline const CVector2D* AsVector_71002814e8(const UnkSize2f& size) {
    return reinterpret_cast<const CVector2D*>(&size);
}

// Closes the node and opens the ones it leads to.
static inline void Expand_71002814e8(UnkState_l2814e8* self, UnkNavPathNode* node) {
    UnkUnit357Object* sizer = reinterpret_cast<UnkUnit357Object*>(&self->query);
    u8* slot = &self->closed.storage[self->closed.count * sizeof(UnkNavPathNode*)];
    *reinterpret_cast<UnkNavPathNode**>(slot) = node;
    ++self->closed.count;
    UnkSize2f size = fn_7100286a0c(sizer, node->field_0x108);
    switch (node->kind) {
        case 1: {
            FollowLinks_71002814e8(self, node);
            UnkNavMeshCell* cell = fn_710027a33c(self->mesh, node->cell);
            for (u8 side = 0; side < cell->field_0x10; ++side) {
                UnkNavMeshEdge* edge = fn_71002afbe4(cell, &side);
                f32 half = size.y * 0.5f;
                if (edge->field_0x10 < -kDiagonal || edge->field_0x10 > kDiagonal)
                    half = size.x * 0.5f;
                UnkNavMesh* mesh = self->mesh;
                u16 from = node->cell;
                if (fn_710027c7c4(mesh, &from, &side, self->query.cell_flags, half))
                    Open_71002814e8(self, edge->field_0x2, edge->pad_0x4[0], node);
            }
            break;
        }
        case 2: {
            FollowLinks_71002814e8(self, node);
            u16 next_cell = 0xffff;
            u8 next_side = 0xff;
            fn_710027c460(self->mesh, node->cell, node->side, true, AsVector_71002814e8(SizeAt_71002814e8(self, node)),
                          self->query.cell_flags, &next_cell, &next_side);
            Open_71002814e8(self, next_cell, next_side, node);
            u16 previous_cell = 0xffff;
            u8 previous_side = 0xff;
            fn_710027c460(self->mesh, node->cell, node->side, false,
                          AsVector_71002814e8(SizeAt_71002814e8(self, node)), self->query.cell_flags, &previous_cell,
                          &previous_side);
            Open_71002814e8(self, previous_cell, previous_side, node);
            break;
        }
        default:
            self->others.PushBack(node);
            break;
    }
}

bool fn_71002814e8(UnkNavQueryState_b0202* state) {
    UnkState_l2814e8* self = reinterpret_cast<UnkState_l2814e8*>(state);
    if (!self->mesh) {
        self->status = 5;
    } else if (self->status == 2) {
        if (self->query.start_cell != 0xffff && IsCellOpen_71002814e8(self, self->query.start_cell) &&
            (!self->query.has_goal || self->query.goal_cell == 0xffff ||
             IsCellOpen_71002814e8(self, self->query.goal_cell))) {
            if (self->open.count != 0) {
                UnkNavPathNode* node = *self->open.begin();
                if (fn_7100283064(reinterpret_cast<UnkNavSearch*>(self), reinterpret_cast<const UnkNavStep*>(node))) {
                    self->status = 3;
                } else {
                    fn_7100281838(reinterpret_cast<UnkNavOpenList_l281838*>(&self->open));
                    if (self->closed.IsFull())
                        self->status = 4;
                    else
                        Expand_71002814e8(self, node);
                }
            } else if (self->closed.count == 0) {
                fn_7100283970(reinterpret_cast<UnkNavMeshQueryState*>(self));
            } else {
                self->status = 4;
            }
        } else {
            self->status = 4;
        }
    }
    return self->status == 2;
}
