// Unit 356 (navigation-mesh query state): whether a search node reaches the query's goal (its cell, one of the
// goal's sides, or a side its link touches); the point it reaches it at goes into the state.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU356.h"
#include "types.h"

static inline bool Same(const UnkNavGoalSide* one, const UnkNavGoalSide* other) {
    return one->cell == other->cell && one->side == other->side;
}

static inline bool IsGoalSide(const UnkNavSearch* self, const UnkNavGoalSide* side) {
    for (u32 i = 0; i < self->goal_count; ++i)
        if (Same(side, &self->goals[i].side))
            return true;
    return false;
}

bool fn_7100283064(UnkNavSearch* self, const UnkNavStep* node) {
    if (!node || !self->has_goal)
        return false;

    if (!self->goal_by_link) {
        if (node->kind == 2) {
            for (u32 i = 0; i < self->goal_count; ++i) {
                const UnkNavGoalEntry* goal = &self->goals[i];
                if (Same(&node->position, &goal->side)) {
                    self->found_x = goal->x;
                    self->found_y = goal->y;
                    self->found_cell = goal->side.cell;
                    self->found_side = goal->side.side;
                    return true;
                }
            }
        } else if (node->kind == 1) {
            if (node->position.cell == self->goal_cell) {
                self->found_x = self->goal_x;
                self->found_y = self->goal_y;
                self->found_cell = node->position.cell;
                return true;
            }
        }
    }

    if (node->from_cell == -1 || node->to_cell == -1)
        return false;
    if (!node->field_0x4c && !node->field_0x41)
        return false;
    for (const UnkNavGoalSide *side = node->sides, *end = side + node->side_count; side != end; ++side) {
        if (IsGoalSide(self, side)) {
            self->found_x = node->x;
            self->found_y = node->y;
            self->found_cell = side->cell;
            self->found_side = side->side;
            return true;
        }
    }
    return false;
}
