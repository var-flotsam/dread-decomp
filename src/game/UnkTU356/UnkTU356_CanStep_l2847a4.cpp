// Unit 356 (navigation-mesh query state): whether the search may step from a node to a side of a cell, over a link
// when there is one; otherwise says why not in *result. A link that touches a side of the goal ends the search
// there.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/UnkSegment2D.h"
#include "game/GetOrGrowOwnedListAt.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkTU1111.h"
#include "game/UnkTU356.h"
#include "game/UnkTU367.h"
#include "types.h"

struct UnkDirectionFilter;

bool fn_71002b106c(UnkNavMesh* mesh, u16 cell_id, u8 side, u32 cell_flags, u32 neighbour_flags, u32* reason);

static const u16 kNoCell = 0xffff;
static const u8 kNoSide = 0xff;

static inline bool Same(const UnkNavGoalSide* one, const UnkNavGoalSide* other) {
    return one->cell == other->cell && one->side == other->side;
}

static inline bool IsGoalSide(const UnkNavSearch* self, const UnkNavGoalSide* side) {
    for (u32 i = 0; i < self->goal_count; ++i)
        if (Same(side, &self->goals[i].side))
            return true;
    return false;
}

static inline bool Contains(const UnkNavVertexList* list, u16 vertex) {
    for (u32 i = 0; i < list->count; ++i)
        if (list->data[i] == vertex)
            return true;
    return false;
}

// Whether a side of a cell is in the table of barred sides.
static inline bool IsBarred(void* barred, u16 cell, u8 side) {
    return barred && cell != kNoCell && side != kNoSide && fn_71002882d0(barred, cell, side);
}

// Whether the search has already closed a node on the side (on any side of the cell for kNoSide).
static inline bool IsClosed(UnkNavSearch* self, u16 cell, u8 side) {
    for (UnkNavStep* step : self->closed) {
        if (step->position.cell == cell && (side == kNoSide || step->position.side == side))
            return true;
    }
    return false;
}

// Whether the state's tests keep the search off a link: its own test, a barred side, or a side whose vertices are
// not both in the state's list.
static inline bool IsLinkBarred(UnkNavSearch* self, const UnkNavStep* link) {
    if (self->link_test && !self->link_test(self->link_context, link, self->goal_cell))
        return true;
    if (self->blocked_sides && link->ToCell() != kNoCell && link->to_side != kNoSide &&
        fn_71002882d0(self->blocked_sides, link->ToCell(), link->to_side))
        return true;
    if (self->vertices && link->ToCell() != kNoCell && link->to_side != kNoSide) {
        UnkNavMeshCell* to = fn_710027a33c(self->mesh, link->ToCell());
        u8 to_side = link->to_side;
        UnkNavMeshSidePair ends = fn_71002afe60(to, &to_side);
        if (!Contains(self->vertices, ends.a) || !Contains(self->vertices, ends.b))
            return true;
    }
    return false;
}

struct UnkObject_0x100;
bool fn_71002847a4(UnkNavMeshQueryState* self, u16 cell, u8 side, UnkNavPathNode* parent_node,
                   const UnkObject_0x100* data, u32* result) {
    const UnkNavStep* parent = reinterpret_cast<const UnkNavStep*>(parent_node);
    const UnkNavStep* link = reinterpret_cast<const UnkNavStep*>(data);

    if (cell == kNoCell)
        return false;

    bool allowed = true;
    if (link) {
        if (IsLinkBarred(self, link)) {
            *result = 11;
            allowed = false;
        } else if (link->field_0x4c) {
            for (const UnkNavGoalSide *it = link->sides, *end = it + link->side_count; it != end; ++it) {
                if (IsGoalSide(self, it)) {
                    self->found_x = link->x;
                    self->found_y = link->y;
                    self->found_cell = it->cell;
                    self->found_side = it->side;
                    return true;
                }
            }
            *result = 12;
            allowed = false;
        }
    }

    u32 reason = 0;
    if (!fn_71002b106c(self->mesh, cell, side, self->side_flags, self->side_mode, &reason)) {
        switch (reason) {
        case 1:
            *result = 14;
            return false;
        case 2:
            *result = 15;
            return false;
        case 3:
            *result = 16;
            return false;
        case 4:
            *result = 17;
            return false;
        case 5:
            *result = 18;
            return false;
        case 6:
            *result = 19;
            return false;
        case 7:
            *result = 20;
            return false;
        case 8:
            *result = 21;
            return false;
        }
    }
    if (!allowed)
        return false;

    if (parent->kind == 2) {
        if (IsBarred(self->blocked_sides, cell, side)) {
            *result = 4;
            return false;
        }
        if (self->vertices && side != kNoSide) {
            UnkNavMeshSidePair ends = fn_71002afe60(fn_710027a33c(self->mesh, cell), &side);
            if (!Contains(self->vertices, ends.a) || !Contains(self->vertices, ends.b)) {
                *result = 4;
                return false;
            }
        }
    }
    if (!parent) {
        *result = 9;
        return false;
    }

    UnkNavMeshCell* to = fn_710027a33c(self->mesh, cell);
    u32 region_flags = self->region_flags;
    if (!link && region_flags) {
        u32 wanted = parent->field_0x108 & region_flags;
        u32 flags = fn_71002b009c(to);
        if (wanted != (self->region_flags & flags)) {
            *result = 10;
            return false;
        }
    }
    if (!fn_71002af6fc(reinterpret_cast<UnkRegion_710027a41c*>(to), self->cell_flags)) {
        *result = 8;
        return false;
    }

    if (IsClosed(self, cell, parent->kind == 1 ? kNoSide : side)) {
        *result = 3;
        return false;
    }

    if (self->step_test.fn &&
        !self->step_test(cell, side, parent, link, self->blocked_sides, self->side_flags, self->side_mode)) {
        *result = 5;
        return false;
    }
    if (side != kNoSide && parent->kind == 2) {
        UnkNavMeshSideSegment segment;
        segment.start = {0.0f, 0.0f};
        segment.end = {0.0f, 0.0f};
        segment.field_0x10 = -1.0f;
        fn_71002afea8(to, &side, &segment);
        if (!fn_71006f379c(reinterpret_cast<const UnkDirectionFilter*>(self->avoided_segment),
                           reinterpret_cast<const UnkSegment2D*>(&segment))) {
            *result = 13;
            return false;
        }
    }
    return true;
}
