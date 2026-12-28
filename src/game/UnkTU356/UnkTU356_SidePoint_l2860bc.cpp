// From unit 356: the point a path crosses a cell side at: the side's midpoint, or, with a goal set,
// that midpoint moved by the side solver for the agent's size.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "game/InitNavQueryFromActor.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkTU356.h"
#include "game/UnkTU367.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

using base::math::CVector2D;

struct UnkUnit357Object;

struct UnkSize2f {
    f32 x, y;
    UnkSize2f(f32 x, f32 y) : x(x), y(y) {}
    UnkSize2f(const UnkSize2f& o) : x(o.x), y(o.y) {}
};

struct UnkLinePoint_7100126418;
void fn_7100126418(CVector2D* gap, UnkLinePoint_7100126418* pointA, UnkLinePoint_7100126418* pointB, f32* sA, f32* sB,
                   const CVector2D* offset, const CVector2D* dirA, const CVector2D* dirB, f32 halfA, f32 halfB);

// The edge record with the length at +0x8 that the header leaves as padding.
struct UnkEdgeView_l2860bc {
    u8 pad_0x0[0x8];
    f32 length;
    UnkVec2Result normal;
};

// The part of the query state the function reads.
struct UnkQuery_l2860bc {
    CVector2D start;  // 0x5dc90
    u8 pad_0x8[0x8];
    bool has_goal;   // 0x5dca0
    CVector2D goal;  // 0x5dca4
    u8 pad_0x1c[0x154 - 0x1c];
    f32 length;               // 0x5dde4
    UnkVec2Result direction;  // 0x5dde8
};
static_assert(__builtin_offsetof(UnkQuery_l2860bc, length) == 0x154, "UnkQuery_l2860bc layout");

struct UnkState_l2860bc {
    UnkNavMesh* mesh;
    u8 pad_0x8[0x5dc20 - 0x8];
    u8 sizer[0x70];          // 0x5dc20
    UnkQuery_l2860bc query;  // 0x5dc90
};
static_assert(__builtin_offsetof(UnkState_l2860bc, query) == 0x5dc90, "UnkState_l2860bc layout");

static const f32 kDiagonal = 0.70710677f;

static inline CVector2D Middle_71002860bc(const CVector2D& a, const CVector2D& b) {
    return a + (b - a) * 0.5f;
}

static inline const CVector2D& Vertex_71002860bc(UnkNavMesh* mesh, u16 index) {
    return *reinterpret_cast<const CVector2D*>(CNavMesh_GetVertex(mesh, index));
}

UnkPoint_l284cac fn_71002860bc(UnkNavMeshQueryState* state, u16 cell_id, u8 side) {
    UnkState_l2860bc* self = reinterpret_cast<UnkState_l2860bc*>(state);
    UnkPoint_l284cac result(0.0f, 0.0f);
    UnkNavMesh* mesh = self->mesh;
    if (mesh != nullptr) {
        UnkNavMeshCell* cell = fn_710027a328(mesh, cell_id);
        const UnkEdgeView_l2860bc* edge = reinterpret_cast<const UnkEdgeView_l2860bc*>(fn_71002afbe4(cell, &side));
        UnkNavMeshSidePair ends = fn_71002afe60(cell, &side);
        const CVector2D from = Vertex_71002860bc(mesh, ends.a);
        const CVector2D middle = Middle_71002860bc(from, Vertex_71002860bc(mesh, ends.b));
        const UnkQuery_l2860bc& query = self->query;
        if (query.has_goal) {
            UnkUnit357Object* sizer = reinterpret_cast<UnkUnit357Object*>(self->sizer);
            const CVector2D centre = Middle_71002860bc(query.start, query.goal);
            UnkVec2Result direction = query.direction;
            UnkVec2Result normal = edge->normal;
            CVector2D delta = middle - centre;
            f32 half_width = query.length * 0.5f;
            f32 half_length = edge->length * 0.5f;
            UnkSize2f size = fn_7100286a0c(sizer, fn_71002b009c(cell));
            // Half of the agent's size along the side: its height at a wall, its width at a floor or a ceiling.
            f32 margin = -size.y * 0.5f;
            if (edge->normal.y < -kDiagonal || edge->normal.y > kDiagonal)
                margin = -size.x * 0.5f;
            CVector2D gap = {0.0f, 0.0f};
            CVector2D point_a = {0.0f, 0.0f};
            CVector2D point_b = {0.0f, 0.0f};
            f32 along_a;
            f32 along_b;
            fn_7100126418(&gap, reinterpret_cast<UnkLinePoint_7100126418*>(&point_a),
                          reinterpret_cast<UnkLinePoint_7100126418*>(&point_b), &along_a, &along_b, &delta,
                          reinterpret_cast<const CVector2D*>(&direction), reinterpret_cast<const CVector2D*>(&normal),
                          half_width, half_length + margin);
            result.x = middle.x + point_b.x;
            result.y = middle.y + point_b.y;
        } else {
            result.x = middle.x;
            result.y = middle.y;
        }
    }
    return result;
}
