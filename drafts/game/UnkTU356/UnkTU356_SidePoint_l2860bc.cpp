// From unit 356: the point a path crosses a cell side at: the side's midpoint, or, with a goal set,
// that midpoint moved by the side solver for the agent's size. Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "game/UnkNavMeshCell.h"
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

UnkSize2f fn_7100286a0c(UnkUnit357Object* self, u32 arg);

void fn_7100126418(f32 half_width, f32 half_length, CVector2D* out_a, CVector2D* out_b, CVector2D* out_offset,
                   f32* out_c, f32* out_d, const CVector2D* delta, const CVector2D* widths,
                   const CVector2D* normal);

// The edge record with the length at +0x8 that the header leaves as padding.
struct UnkNavMeshEdgeView {
    u8 pad_0x0[0x8];
    f32 length;
    f32 normal_x;
    f32 normal_y;
};

struct UnkNavSidePoint {
    f32 x, y;
    UnkNavSidePoint() : x(0.0f), y(0.0f) {}
    UnkNavSidePoint(const UnkNavSidePoint& o) : x(o.x), y(o.y) {}
};

struct UnkNavSideQuery {
    UnkNavMesh* mesh;
    u8 pad_0x8[0x5dc20 - 0x8];
    u8 size_source[0x70];  // +0x5dc20
    CVector2D start;       // +0x5dc90
    u8 pad_0x5dc98[0x8];
    bool use_goal;         // +0x5dca0
    CVector2D goal;        // +0x5dca4
    u8 pad_0x5dcac[0x5dde4 - 0x5dcac];
    f32 width;             // +0x5dde4
    f32 widths_x;          // +0x5dde8
    f32 widths_y;          // +0x5ddec
};
static_assert(__builtin_offsetof(UnkNavSideQuery, start) == 0x5dc90, "UnkNavSideQuery layout");
static_assert(__builtin_offsetof(UnkNavSideQuery, use_goal) == 0x5dca0, "UnkNavSideQuery layout");
static_assert(__builtin_offsetof(UnkNavSideQuery, width) == 0x5dde4, "UnkNavSideQuery layout");

UnkNavSidePoint fn_71002860bc(UnkNavSideQuery* self, u16 cell_id, u8 side) {
    UnkNavSidePoint result;
    UnkNavMesh* mesh = self->mesh;
    if (mesh == nullptr)
        return result;

    UnkNavMeshCell* cell = fn_710027a328(mesh, cell_id);
    const UnkNavMeshEdgeView* edge = reinterpret_cast<const UnkNavMeshEdgeView*>(fn_71002afbe4(cell, &side));
    UnkNavMeshSidePair ends = fn_71002afe60(cell, &side);
    const CVector2D* a = reinterpret_cast<const CVector2D*>(CNavMesh_GetVertex(mesh, ends.a));
    f32 ax = a->x;
    f32 ay = a->y;
    const CVector2D* b = reinterpret_cast<const CVector2D*>(CNavMesh_GetVertex(mesh, ends.b));
    f32 mid_y = ay + (b->y - ay) * 0.5f;
    f32 mid_x = ax + (b->x - ax) * 0.5f;

    if (self->use_goal) {
        CVector2D widths = {self->widths_x, self->widths_y};
        CVector2D normal = {edge->normal_x, edge->normal_y};
        CVector2D delta;
        delta.x = mid_x - (self->start.x + (self->goal.x - self->start.x) * 0.5f);
        delta.y = mid_y - (self->start.y + (self->goal.y - self->start.y) * 0.5f);
        f32 half_width = self->width * 0.5f;
        f32 half_length = edge->length * 0.5f;
        UnkSize2f size =
            fn_7100286a0c(reinterpret_cast<UnkUnit357Object*>(self->size_source), fn_71002b009c(cell));
        f32 across;
        if (edge->normal_y < -0.70710677f || !(edge->normal_y <= 0.70710677f))
            across = size.x;
        else
            across = size.y;
        CVector2D out_a = {0.0f, 0.0f};
        CVector2D out_b = {0.0f, 0.0f};
        CVector2D offset = {0.0f, 0.0f};
        f32 out_c;
        f32 out_d;
        fn_7100126418(half_width, half_length + across * -0.5f, &out_a, &out_b, &offset, &out_c, &out_d, &delta,
                      &widths, &normal);
        result.x = mid_x + offset.x;
        result.y = mid_y + offset.y;
    } else {
        result.x = mid_x;
        result.y = mid_y;
    }
    return result;
}
