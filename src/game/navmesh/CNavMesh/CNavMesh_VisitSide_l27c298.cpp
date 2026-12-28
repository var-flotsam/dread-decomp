// navmesh::CNavMesh: the per-side visitor of fn_710027bbf0's nearest-side search. A side that the
// callbacks accept, that is open for the flags and nearer to the point than the best so far
// becomes the best.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "game/UnkNavMeshCallback.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshHit.h"
#include "game/UnkTU1111.h"
#include "game/UnkTU367.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;
using Cell = UnkNavMeshCell;

// The mesh, as far as this file reads it, with its 0x70-byte cell records.
struct UnkCellSlot_l27c298 {
    Cell cell;
    u8 pad[0x70 - sizeof(Cell)];
};
static_assert(sizeof(UnkCellSlot_l27c298) == 0x70, "UnkCellSlot_l27c298 layout");

struct UnkMeshLayout_l27c298 {
    u8 pad_0x0[0x290];
    UnkCellSlot_l27c298* cells;  // +0x290
};

struct UnkDirectionFilter;  // src/game/UnkDirectionFilter.cpp

// The visitor's closure (a lambda of fn_710027bbf0, capturing by reference), with its callbacks typed.
struct UnkNavMeshVisitor;
struct UnkVisitor_l27c298 {
    UnkMeshLayout_l27c298* mesh;
    f32* best_distance;
    UnkNavMeshHit* best;
    const CVector2D* point;
    u32* flags;
    const UnkNavMeshCallback<bool, const CVector2D*, u16, u8, void*, void*, u64, u32, u32>* point_filter;
    const UnkNavMeshCallback<bool, u16, u8, void*, void*, u64, u32, u32>* side_filter;
    const UnkNavMeshCallback<s32, UnkNavMeshSideSegment*>* verdict;
    UnkDirectionFilter* direction;
    u64* filter_arg;
    u32* filter_arg2;
    u32* filter_arg3;
};

void fn_710027c298(UnkNavMeshVisitor* visitor, u16 cell, u8 side) {
    UnkVisitor_l27c298* self = reinterpret_cast<UnkVisitor_l27c298*>(visitor);
    UnkMeshLayout_l27c298* mesh = self->mesh;
    if (*self->point_filter) {
        if (!(*self->point_filter)(self->point, cell, side, nullptr, nullptr, *self->filter_arg, *self->filter_arg2,
                                   *self->filter_arg3))
            return;
    } else if (*self->side_filter) {
        if (!(*self->side_filter)(cell, side, nullptr, nullptr, *self->filter_arg, *self->filter_arg2,
                                  *self->filter_arg3))
            return;
    }
    if (fn_71002afc84(&mesh->cells[cell].cell, &side, *self->flags))
        return;

    UnkNavMeshSideSegment segment;
    segment.start = {0, 0};
    segment.end = {0, 0};
    segment.field_0x10 = -1.0f;
    fn_71002afea8(&mesh->cells[cell].cell, &side, &segment);
    CVector2D closest = {0, 0};
    f32 distSq = fn_71001262e0(reinterpret_cast<const UnkSegment2D_71001262e0*>(&segment), self->point, &closest,
                               nullptr);
    if (!(distSq < *self->best_distance * *self->best_distance))
        return;

    bool accept;
    if (*self->verdict && (*self->verdict)(&segment) != 0)
        accept = (*self->verdict)(&segment) == 1;
    else
        accept = fn_71006f379c(self->direction, reinterpret_cast<const UnkSegment2D*>(&segment));
    if (accept) {
        *self->best_distance = sqrtf(distSq);
        self->best->cell = cell;
        self->best->side = side;
        CVector2D& point = self->best->point;
        point.x = closest.x;
        point.y = closest.y;
    }
}
