// Unit 356: the point a search node for a cell side gets when it is reached from `parent`, over a link or
// directly, with the length of the way to it, its cost and the estimate to the goal.
// Names and layouts are placeholders.
#include <math.h>

#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/IsNear.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavPathNode.h"
#include "game/UnkObject_0x100.h"
#include "game/UnkTU356.h"
#include "types.h"

// A 2D point, copied component by component.
struct UnkPoint_l284cac {
    f32 x, y;

    UnkPoint_l284cac(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkPoint_l284cac(const UnkPoint_l284cac& other) : x(other.x), y(other.y) {}
    UnkPoint_l284cac& operator=(const UnkPoint_l284cac& other) {
        x = other.x;
        y = other.y;
        return *this;
    }
};

// The point of a cell side a node on it stands at.
UnkPoint_l284cac fn_71002860bc(UnkNavMeshQueryState* self, u16 cell, u8 side);

// A link between two cells that do not touch: the side, cell and point at either end.
struct UnkLink_l284cac {
    u8 field_0x0;
    u8 to_side;
    s16 to_cell;
    UnkPoint_l284cac to;  // 0x4
    u8 pad_0xc[0x10];
    u8 from_side;  // 0x1c
    u8 pad_0x1d;
    s16 from_cell;
    UnkPoint_l284cac from;  // 0x20
    u8 pad_0x28[0x10];
    base::global::StringPoolEntry* name;  // 0x38
    u8 pad_0x40[0xc];
    bool field_0x4c;
    u8 pad_0x4d[0x3];
    f32 extra_cost;  // 0x50

    bool IsSet() const { return to_cell != -1 && from_cell != -1; }
    bool HasName() const { return name != &g_string_pool->empty; }
};

// What the cost reads of the edge record: the length of the way across it.
struct UnkEdge_l284cac {
    u8 pad_0x0[0x8];
    f32 length;  // 0x8
};

inline const UnkPoint_l284cac& AsPoint_l284cac(const base::math::CVector2D& v) {
    return reinterpret_cast<const UnkPoint_l284cac&>(v);
}

inline const UnkPoint_l284cac& PosOf_l284cac(const UnkNavPathNode* node) {
    return reinterpret_cast<const UnkPoint_l284cac&>(node->pos);
}

inline const UnkPoint_l284cac& GoalOf_l284cac(const UnkNavMeshQueryState* self) {
    return reinterpret_cast<const UnkPoint_l284cac&>(self->goal_x);
}

// The link a search node was reached by.
inline const UnkLink_l284cac* LinkOf_l284cac(const UnkNavPathNode* node) {
    return reinterpret_cast<const UnkLink_l284cac*>(node->data);
}

inline f32 Distance_l284cac(const UnkPoint_l284cac& from, const UnkPoint_l284cac& to) {
    f32 dx = to.x - from.x;
    f32 dy = to.y - from.y;
    return sqrtf(dx * dx + dy * dy);
}

inline bool Same_l284cac(const UnkPoint_l284cac& a, const UnkPoint_l284cac& b) {
    return IsNear(a.x, b.x) && IsNear(a.y, b.y);
}

// The side a node is on.
inline u8 SideOf_l284cac(const UnkNavPathNode* node) {
    return node->side;
}

// The two ends of a side of a cell.
struct UnkSide_l284cac : UnkNavMeshSideSegment {
    UnkSide_l284cac() : UnkNavMeshSideSegment{{0.0f, 0.0f}, {0.0f, 0.0f}, -1.0f} {}
    void Read(const UnkNavMeshCell* cell, const u8& side) { fn_71002afea8(cell, &side, this); }
};

// The end the two sides share, or `otherwise` if they share none.
inline UnkPoint_l284cac SharedEnd_l284cac(const UnkNavMeshSideSegment& a, const UnkNavMeshSideSegment& b,
                                          const UnkPoint_l284cac& otherwise) {
    UnkPoint_l284cac point = otherwise;
    if (Same_l284cac(AsPoint_l284cac(b.start), AsPoint_l284cac(a.start)) ||
        Same_l284cac(AsPoint_l284cac(b.start), AsPoint_l284cac(a.end)))
        point = AsPoint_l284cac(b.start);
    else if (Same_l284cac(AsPoint_l284cac(b.end), AsPoint_l284cac(a.start)) ||
             Same_l284cac(AsPoint_l284cac(b.end), AsPoint_l284cac(a.end)))
        point = AsPoint_l284cac(b.end);
    return point;
}

inline const UnkNavMeshEdge* EdgeOf_l284cac(UnkNavMeshCell* cell, const u8& side) {
    return fn_71002afbe4(cell, &side);
}

void fn_7100284cac(UnkNavMeshQueryState* self, UnkNavPathNode* parent, u16 cell, u8 side, UnkNavPathPoint* pos,
                   const UnkObject_0x100* data, f32* cost, f32* estimate, f32* distance) {
    if (!parent)
        return;
    const UnkLink_l284cac* link = reinterpret_cast<const UnkLink_l284cac*>(data);
    UnkPoint_l284cac* point = reinterpret_cast<UnkPoint_l284cac*>(pos);
    *point = link ? UnkPoint_l284cac(link->from) : fn_71002860bc(self, cell, side);

    switch (parent->kind) {
    case 2:
        if (link) {
            f32 length;
            if (parent->parent) {
                const UnkNavMeshCell* own_cell = fn_710027a33c(self->mesh, parent->cell);
                UnkSide_l284cac own;
                own.Read(own_cell, SideOf_l284cac(parent));
                const UnkNavMeshCell* previous_cell = fn_710027a33c(self->mesh, parent->parent->cell);
                UnkSide_l284cac previous;
                previous.Read(previous_cell, SideOf_l284cac(parent->parent));
                UnkPoint_l284cac from = SharedEnd_l284cac(own, previous, PosOf_l284cac(parent));
                length = Distance_l284cac(from, link->to) + parent->costs[0];
            } else {
                length = Distance_l284cac(PosOf_l284cac(parent), link->to) + parent->costs[0];
            }
            *cost = length + Distance_l284cac(link->to, link->from);
        } else {
            const UnkLink_l284cac* reached_by = LinkOf_l284cac(parent);
            const bool linked = reached_by->IsSet();
            UnkNavMeshCell* own_cell = fn_710027a33c(self->mesh, parent->cell);
            if (linked) {
                UnkSide_l284cac own;
                own.Read(own_cell, SideOf_l284cac(parent));
                const UnkNavMeshCell* next_cell = fn_710027a33c(self->mesh, cell);
                UnkSide_l284cac next;
                next.Read(next_cell, side);
                UnkPoint_l284cac from = SharedEnd_l284cac(own, next, PosOf_l284cac(parent));
                *cost = Distance_l284cac(from, reached_by->from) + parent->costs[0];
                if (!reached_by->field_0x4c && reached_by->HasName())
                    *cost += reached_by->extra_cost;
            } else {
                const UnkEdge_l284cac* edge =
                    reinterpret_cast<const UnkEdge_l284cac*>(EdgeOf_l284cac(own_cell, SideOf_l284cac(parent)));
                *cost = parent->costs[0] + edge->length;
            }
        }
        break;
    case 1:
        *cost = parent->costs[0] + Distance_l284cac(PosOf_l284cac(parent), *point);
        break;
    default:
        *cost = 0.0f;
        break;
    }
    *distance = *cost;

    // The callback replaces the length of the last step.
    if (self->cost_fn.fn) {
        f32 step = *distance - parent->costs[0];
        *cost = *distance - step + self->cost_fn(step, self->field_0x5dc20, parent, cell, side, pos,
                                                 const_cast<UnkObject_0x100*>(data));
    }

    f32 to_goal = 0.0f;
    if (self->has_goal && (!link || !link->IsSet() || !link->field_0x4c))
        to_goal = Distance_l284cac(GoalOf_l284cac(self), *point);
    *estimate = to_goal;
}
