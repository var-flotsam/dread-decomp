// CFixedDynamicSmartLinkRule's unit: follows the sides of the navigation mesh from a side of a cell, adding up their
// lengths and recording the sides passed, until the walk is long enough or a side breaks the rule of its kind.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkIdKindKey.h"
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/IsNear.h"
#include "base/math/UnkSegment2D.h"
#include "game/GetOrGrowOwnedListAt.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkTU367.h"
#include "game/navmesh/CFixedDynamicSmartLinkRule.h"
#include "game/navmesh/CNavMesh.h"
#include "game/navmesh/UnkShape_l26f790.h"
#include "types.h"

using base::global::CRntVector;
using base::math::CVector2D;

struct UnkNavMesh_l27d180;
struct UnkNavWidthsCd40;
bool fn_710027d180(UnkNavMesh_l27d180* self, const u16* cell, const u8* side, bool forward, u32 flags);
bool fn_71002b106c(UnkNavMesh* mesh, u16 cell_id, u8 side, u32 cell_flags, u32 neighbour_flags, u32* reason);

// An edge with the length and direction of its side.
struct UnkNavMeshEdgeLayout_l2707c0 {
    u8 pad_0x0[0x8];
    f32 length;
    CVector2D direction;  // +0xc
    void* field_0x18;
};

static inline const UnkNavMeshEdgeLayout_l2707c0* Layout_71002707c0(const UnkNavMeshEdge* edge) {
    return reinterpret_cast<const UnkNavMeshEdgeLayout_l2707c0*>(edge);
}

// The words a cell's own word is masked with.
struct UnkCellFilter_l2707c0 {
    u8 pad_0x0[0x64];
    u32 mask;
};

struct UnkSideWalker_l2707c0 {
    u8 pad_0x0[0x18];
    const UnkCellFilter_l2707c0* filter;
    u8 pad_0x20[0x50];
    f32 near_distance;  // +0x70
    u32 near_word;
    f32 far_distance;
    u32 far_word;
};
static_assert(__builtin_offsetof(UnkSideWalker_l2707c0, near_distance) == 0x70, "UnkSideWalker layout");

// `v` seen in a mirror that swaps left and right.
static inline CVector2D MirroredX_71002707c0(const CVector2D& v) {
    return {-v.x, v.y};
}

static inline const u16* FindCell_71002707c0(const CRntVector<u16>* cells, const u16& cell) {
    for (u32 i = 0; i < cells->count; ++i)
        if (cells->data[i] == cell)
            return &cells->data[i];
    return &cells->data[cells->count];
}

// Appends `key`, growing the array when it is full.
inline void Append_71002707c0(CRntVector<UnkIdKindKey>* sides, const UnkIdKindKey& key) {
    u32 n = sides->count;
    u32 new_capacity = sides->capacity;
    if (new_capacity <= n && sides->step != 0)
        new_capacity = sides->GrownCapacity(n);
    if ((s32)n >= (s32)new_capacity)
        for (;;) {
        }
    sides->Reserve(new_capacity);
    new (&sides->data[sides->count]) UnkIdKindKey(key);
    ++sides->count;
}

// `distance` against `direction`.
static inline CVector2D Backwards_71002707c0(CVector2D direction, f32 distance) {
    return {-(distance * direction.x), -(distance * direction.y)};
}

// The point `distance` along the side from the end the walk enters it at.
inline void PointOnSide_71002707c0(CVector2D* point, const UnkNavMeshSideSegment& segment, const UnkNavMeshEdge* edge,
                                   bool forward, f32 distance) {
    const UnkVec2Result from(reinterpret_cast<const UnkVec2Result&>(forward ? segment.start : segment.end));
    point->x = from.x;
    point->y = from.y;
    CVector2D offset;
    if (forward)
        offset = {distance * Layout_71002707c0(edge)->direction.x, distance * Layout_71002707c0(edge)->direction.y};
    else
        offset = Backwards_71002707c0(Layout_71002707c0(edge)->direction, distance);
    point->x = offset.x + point->x;
    point->y = offset.y + point->y;
}

// Whether a side the walk lists may be `blocked` as it is.
static inline bool PassesListed_71002707c0(const UnkShape_l26f790* rule, bool blocked) {
    if (rule->cell_kind == 1)
        return !blocked;
    return !blocked || rule->cell_kind != 4;
}

static inline u32 FilterMask_71002707c0(const UnkSideWalker_l2707c0* self) {
    return self->filter ? self->filter->mask : 0;
}

bool fn_71002707c0(UnkRule_l26f790* self_, UnkNavMesh* mesh, u32 flags, bool forward, bool* out_forward,
                   bool mirrored, u16 first_cell, u8 first_side, UnkShape_l26f790* rule, void* side_lists,
                   u32 cell_flags, u32 neighbour_flags, UnkCells_l26f790* cells_, UnkSides_l26f790* sides_,
                   UnkSides_l26f790* near_sides_, UnkSides_l26f790* far_sides_, bool* walk_forward, u16& far_cell,
                   u8& far_side, CVector2D& far_point, u16* cell, u8* side, bool to_near, u16* near_cell,
                   u8* near_side, CVector2D* near_point, bool match_near) {
    UnkSideWalker_l2707c0* self = reinterpret_cast<UnkSideWalker_l2707c0*>(self_);
    CRntVector<u16>* cells = reinterpret_cast<CRntVector<u16>*>(cells_);
    CRntVector<UnkIdKindKey>* sides = reinterpret_cast<CRntVector<UnkIdKindKey>*>(sides_);
    CRntVector<UnkIdKindKey>* near_sides = reinterpret_cast<CRntVector<UnkIdKindKey>*>(near_sides_);
    CRntVector<UnkIdKindKey>* far_sides = reinterpret_cast<CRntVector<UnkIdKindKey>*>(far_sides_);
    if (rule->cell_kind == 4 &&
        !fn_710027d180(reinterpret_cast<UnkNavMesh_l27d180*>(mesh), &first_cell, &first_side, forward, flags))
        return false;

    *cell = 0xffff;
    *side = 0xff;
    const f32 sign = to_near ? -1.0f : 1.0f;
    u16 from_cell = first_cell;
    u8 from_side = first_side;
    bool next_forward = forward;
    bool starts_closed = true;
    bool had_run = false;
    bool had_open_run = false;
    // The length walked since the sides last changed between open and closed.
    bool run_open = false;
    f32 run_length = 0.0f;
    f32 total = 0.0f;
    bool first_run_open = false;
    f32 first_run_length = 0.0f;
    bool result = false;
    for (;;) {
        const CVector2D rule_widths = mirrored ? MirroredX_71002707c0(reinterpret_cast<const CVector2D&>(rule->first))
                                               : reinterpret_cast<const CVector2D&>(rule->first);
        const CVector2D widths = {sign * rule_widths.x, sign * rule_widths.y};
        if (!fn_710027cd40(mesh, from_cell, from_side, forward, reinterpret_cast<const UnkNavWidthsCd40*>(&widths),
                           rule->limit, flags, cell, side, &next_forward))
            break;
        if (FindCell_71002707c0(cells, *cell) == &cells->data[cells->count])
            cells->PushBack(*cell);
        if (rule->list_sides && (rule->cell_kind == 1 || rule->cell_kind == 4 || rule->cell_kind == 5)) {
            UnkIdKindKey key(*cell, *side);
            Append_71002707c0(sides, key);
        }

        forward = next_forward;
        UnkNavMeshCell* current = fn_710027a328(mesh, *cell);
        UnkNavMeshEdge* edge = fn_71002afbe4(current, side);
        const bool open = rule->cell_kind != 6 && fn_71002afcd8(current, edge, flags);
        u32 reason;
        bool blocked = !fn_71002b106c(mesh, *cell, *side, cell_flags, neighbour_flags, &reason);
        if (side_lists && !blocked)
            blocked = fn_71002882d0(side_lists, *cell, *side);

        const u32 kind = rule->cell_kind;
        if (!((open && rule->cell_kind == 2) || rule->cell_kind == 3 || rule->cell_kind == 6 || rule->cell_kind == 4 ||
              (!open && rule->cell_kind == 1) || (blocked && !open && rule->cell_kind == 5)))
            break;
        if (!open || kind == 6) {
            const CVector2D normal = {-Layout_71002707c0(edge)->direction.y, Layout_71002707c0(edge)->direction.x};
            const CVector2D direction = mirrored ? MirroredX_71002707c0(reinterpret_cast<const CVector2D&>(rule->second))
                                                 : reinterpret_cast<const CVector2D&>(rule->second);
            if (!IsNear(normal.x, direction.x) || !IsNear(normal.y, direction.y))
                break;
        }

        if (!(had_open_run && had_run) && kind == 3) {
            if (run_open && !open) {
                run_open = false;
                run_length = 0.0f;
            } else if (!run_open && open) {
                run_open = true;
                run_length = 0.0f;
            }
            run_length += Layout_71002707c0(edge)->length;
            if (had_run || open) {
                if (open && run_length >= 200.0f)
                    had_open_run = true;
            } else if (run_length >= 100.0f) {
                had_run = true;
            }
        }
        if (starts_closed && rule->cell_kind == 4) {
            if (first_run_open && !open)
                first_run_length = 0.0f;
            else if (!first_run_open && open)
                first_run_length = 0.0f;
            first_run_open = open;
            first_run_length += Layout_71002707c0(edge)->length;
            if (open && first_run_length > 101.0f)
                starts_closed = false;
        }
        total += Layout_71002707c0(edge)->length;

        if (rule->leaf && far_cell == 0xffff && far_side == 0xff && total >= self->far_distance) {
            const f32 distance = self->far_distance - (total - Layout_71002707c0(edge)->length);
            UnkNavMeshSideSegment segment = {};
            segment.field_0x10 = -1.0f;
            fn_71002afea8(current, side, &segment);
            PointOnSide_71002707c0(&far_point, segment, edge, forward, distance);
            far_cell = *cell;
            far_side = *side;
        }
        if (rule->leaf) {
            const u32 mask = FilterMask_71002707c0(self);
            if (mask != 0) {
                const u32 word = fn_71002b009c(current) & mask;
                if (self->far_word != word)
                    break;
            }
        }
        if (to_near) {
            UnkIdKindKey key(*cell, *side);
            Append_71002707c0(near_sides, key);
        }
        if (rule->leaf) {
            UnkIdKindKey key(*cell, *side);
            Append_71002707c0(far_sides, key);
        }
        if (to_near && near_cell && *near_cell == 0xffff && near_side && *near_side == 0xff && near_point &&
            total >= self->near_distance) {
            const f32 distance = self->near_distance - (total - Layout_71002707c0(edge)->length);
            UnkNavMeshSideSegment segment = {};
            segment.field_0x10 = -1.0f;
            fn_71002afea8(current, side, &segment);
            PointOnSide_71002707c0(near_point, segment, edge, forward, distance);
            *near_cell = *cell;
            *near_side = *side;
        }

        if (rule->cell_kind == 5 && !blocked)
            break;
        if ((rule->leaf || to_near) && !PassesListed_71002707c0(rule, blocked))
            break;
        if (match_near) {
            const u32 mask = FilterMask_71002707c0(self);
            if (mask != 0) {
                const u32 word = fn_71002b009c(fn_710027a328(mesh, *cell)) & mask;
                if (self->near_word != word)
                    break;
            }
        }

        if ((rule->stop == 2 && IsNear(total, rule->length)) || (rule->stop == 1 && total >= rule->length - 0.001f)) {
            if (rule->cell_kind == 4) {
                result = starts_closed &&
                         fn_710027d180(reinterpret_cast<UnkNavMesh_l27d180*>(mesh), cell, side, forward, flags);
            } else {
                const bool both_runs = had_open_run && had_run;
                result = rule->cell_kind != 3 || both_runs;
            }
            break;
        }
        if (rule->leaf)
            *walk_forward = forward;
        from_cell = *cell;
        from_side = *side;
    }
    *out_forward = forward;
    return result;
}
