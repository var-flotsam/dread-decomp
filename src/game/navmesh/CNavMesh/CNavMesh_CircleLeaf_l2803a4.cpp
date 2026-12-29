// navmesh::CNavMesh's unit: the leaf test of the circle query's tree walk (fn_710027b144). A cell whose corners
// fall inside the circle, or whose sides the circle reaches, is added to the query's list.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/UnkCircle2D.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavVertex_l27b144.h"
#include "game/UnkTU107.h"
#include "game/UnkTU367.h"
#include "game/malloc.h"
#include "game/navmesh/UnkNavCellSlot_l27b144.h"
#include "game/navmesh/UnkNavCircleQuery_l27b144.h"
#include "game/navmesh/UnkNavMesh_l27b144.h"
#include "game/navmesh/UnkNavTreeNode_l27b144.h"
#include "types.h"

// The cells found so far.
struct UnkNavCellList_l27b144 {
    u32 count;
    u16 cells[1024];

    void Add(u16 cell) {
        u32 n = count;
        cells[n] = cell;
        count = n + 1;
    }
};

static const f32 kTolerance = 0.001f;

// The inward normal of a side segment.
UnkNavVertex_l27b144 fn_7100126298(const UnkNavMeshSideSegment* seg);

bool fn_71002803a4(UnkNavCircleQuery_l27b144* query, const UnkNavTreeNode_l27b144* node) {
    s32 index = node->index;
    if (index >= 0)
        return true;
    UnkNavMeshCell* cell = &query->mesh->cells[index & 0xffff].cell;
    if (!fn_71002af6fc(reinterpret_cast<UnkRegion_710027a41c*>(cell), query->flags))
        return true;

    bool all_corners = query->flag;
    u8 side = 0;
    for (; side < cell->field_0x10; ++side) {
        UnkNavMeshSidePair pair = fn_71002afe60(cell, &side);
        UnkNavVertex_l27b144 point = query->mesh->vertices[pair.a];
        if (query->flag) {
            // goto: a corner outside sends every-corner mode to the side test; the original jumps there too
            if (!fn_710010f838(&query->circle, reinterpret_cast<const UnkCapsule2D*>(&point), kTolerance))
                goto check_sides;
        } else if (fn_710010f838(&query->circle, reinterpret_cast<const UnkCapsule2D*>(&point), kTolerance)) {
            // goto: one Add for every accepting path, as in the original
            goto add;
        }
    }
    // goto: the original jumps over the shared Add to the side test
    if (!all_corners)
        goto check_sides;

add:
    query->found->Add(index);
    return true;

check_sides:
    for (side = 0; side < cell->field_0x10; ++side) {
        UnkNavMeshSideSegment seg;
        seg.start.x = 0.0f;
        seg.start.y = 0.0f;
        seg.end.x = 0.0f;
        seg.end.y = 0.0f;
        seg.field_0x10 = -1.0f;
        fn_71002afea8(cell, &side, &seg);
        f32 distance = fn_71001262e0(reinterpret_cast<const UnkSegment2D_71001262e0*>(&seg),
                                     reinterpret_cast<const base::math::CVector2D*>(&query->circle), nullptr,
                                     nullptr);
        // goto: back to the one shared Add, as in the original
        if (distance <= kTolerance * kTolerance)
            goto add;
        UnkNavVertex_l27b144 normal = fn_7100126298(&seg);
        f32 startX = seg.start.x;
        f32 centerX = query->circle.x;
        f32 centerY = query->circle.y;
        f32 dy = centerY - seg.start.y;
        f32 dx = centerX - startX;
        f32 normalX = normal.x;
        f32 normalY = normal.y;
        // goto: back to the one shared Add, as in the original
        if (dy * normalY + dx * normalX >= 0.0f)
            goto add;
    }
    return true;
}
