// navmesh::CNavMesh: how wide the opening at a side of a cell is, up to `width`: the side's own width and, for an
// upright or level side, that of the open sides in line with it in the neighbouring cells on both ends; for a
// slanted one, how far the rays along its normal get from its two ends.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVectorOps.h"
#include "base/math/IsNear.h"
#include "game/UnkContact2D.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkSweep2D.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2568.h"
#include "game/UnkTU367.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

using base::math::CVector2D;

// The edge record: the opening's width and, at each end, the cell and the edge in line with it.
struct UnkEdge_l27d34c {
    u8 index;
    u8 pad_0x1[0x7];
    f32 width;  // 0x8
    CVector2D normal;
    u8 pad_0x14[0x4];
    const u16* before_cell;  // 0x18
    const u8* before_side;   // 0x20
    const u16* after_cell;   // 0x28
    const u8* after_side;    // 0x30
};
static_assert(sizeof(UnkEdge_l27d34c) == 0x38, "UnkEdge_l27d34c layout");

struct UnkCellSlot_l27d34c {
    UnkNavMeshCell cell;
    u8 pad[0x70 - sizeof(UnkNavMeshCell)];
};
static_assert(sizeof(UnkCellSlot_l27d34c) == 0x70, "UnkCellSlot_l27d34c layout");

struct UnkMesh_l27d34c {
    u8 pad_0x0[0x290];
    UnkCellSlot_l27d34c* cells;  // 0x290
    u32 cell_count;              // 0x298
};

// The manager's query result: the cell and side it stopped at, and the contact there.
struct UnkHit_l27d34c {
    u16 cell;
    u8 side;
    CVector2D field_0x4;
    CVector2D field_0xc;
    CVector2D field_0x14;
    CVector2D field_0x1c;
    f32 field_0x24;
    f32 param;  // 0x28, how far along the ray
    u32 flags;
};
static_assert(sizeof(UnkHit_l27d34c) == 0x30, "UnkHit_l27d34c layout");

struct UnkRay_l27d34c {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkRay_l27d34c(const CVector2D& from, const CVector2D& to) : start(from), end(to), delta(to - from) {}
};

static inline const UnkEdge_l27d34c* View_710027d34c(const UnkNavMeshEdge* edge) {
    return reinterpret_cast<const UnkEdge_l27d34c*>(edge);
}

static inline UnkNavMeshManager* Manager_710027d34c() {
    if (!g_unk_71726a4510) {
        UnkNavMeshManager* m = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(m);
        g_unk_71726a4510 = m;
    }
    return g_unk_71726a4510;
}

static inline void Clear_710027d34c(UnkHit_l27d34c& hit) {
    hit.cell = 0xffff;
    hit.side = 0xff;
    hit.field_0x4 = {0, 0};
    hit.field_0xc = {0, 0};
    hit.field_0x14 = {0, 0};
    hit.field_0x1c = {0, 0};
    hit.field_0x24 = 0;
    hit.param = 0;
    hit.flags = 0;
}

static inline bool Cast_710027d34c(const UnkRay_l27d34c& ray, const u16* cell, u32 flags, UnkHit_l27d34c& hit) {
    return fn_7100ebfd4c(Manager_710027d34c(), reinterpret_cast<const UnkSweep2D*>(&ray), *cell,
                         reinterpret_cast<Result*>(&hit), flags, 0.0f, -1.0f);
}

// Adds the width of the side to `total`; false when the side is closed or the total reaches `width`.
inline bool AddWidth_710027d34c(UnkMesh_l27d34c* mesh, const u16& cell, const u8& side, u32 flags, f32 width,
                                f32& total) {
    UnkNavMeshCell* c = &mesh->cells[cell].cell;
    if (side < c->field_0x10) {
        UnkNavMeshEdge* e = fn_71002afbe4(c, &side);
        if (!fn_71002afcd8(c, e, flags))
            return false;
        total += View_710027d34c(e)->width;
        if (total >= width)
            return false;
    }
    return true;
}

// Adds the widths of the open sides in line with the first one, going to the end before it.
static inline void WalkBefore_710027d34c(UnkMesh_l27d34c* mesh, const u16* first_cell, const u8* first_side, u32 flags,
                                      f32 width, f32& total) {
    u16 cell = *first_cell;
    u8 side = *first_side;
    bool open = true;
    while (open && cell < mesh->cell_count && side < mesh->cells[cell].cell.field_0x10) {
        const UnkEdge_l27d34c* edge = View_710027d34c(fn_71002afbe4(&mesh->cells[cell].cell, &side));
        if (!edge->before_cell || !edge->before_side)
            break;
        if (!fn_71002af6fc(reinterpret_cast<UnkRegion_710027a41c*>(const_cast<u16*>(edge->before_cell)), flags))
            break;
        cell = *edge->before_cell;
        side = *edge->before_side;
        open = AddWidth_710027d34c(mesh, cell, side, flags, width, total);
    }
}

// The same, going to the end after it.
static inline void WalkAfter_710027d34c(UnkMesh_l27d34c* mesh, const u16* first_cell, const u8* first_side, u32 flags,
                                      f32 width, f32& total) {
    u16 cell = *first_cell;
    u8 side = *first_side;
    bool open = true;
    while (open && cell < mesh->cell_count && side < mesh->cells[cell].cell.field_0x10) {
        const UnkEdge_l27d34c* edge = View_710027d34c(fn_71002afbe4(&mesh->cells[cell].cell, &side));
        if (!edge->after_cell || !edge->after_side)
            break;
        if (!fn_71002af6fc(reinterpret_cast<UnkRegion_710027a41c*>(const_cast<u16*>(edge->after_cell)), flags))
            break;
        cell = *edge->after_cell;
        side = *edge->after_side;
        open = AddWidth_710027d34c(mesh, cell, side, flags, width, total);
    }
}

f32 fn_710027d34c(UnkNavMesh* self, const u16* cell, const u8* side, u32 flags, f32 width) {
    UnkMesh_l27d34c* mesh = reinterpret_cast<UnkMesh_l27d34c*>(self);
    f32 total = 0.0f;
    if (*cell < mesh->cell_count) {
        UnkNavMeshCell* c = &mesh->cells[*cell].cell;
        if (*side < c->field_0x10) {
            UnkNavMeshEdge* e = fn_71002afbe4(c, side);
            const UnkEdge_l27d34c* edge = View_710027d34c(e);
            if (fn_71002afcd8(c, e, flags)) {
                total += edge->width;
                if (total < width) {
                    const CVector2D up = {0.0f, 1.0f};
                    f32 upright = fabsf(Dot(edge->normal, up));
                    if (IsNear(upright, 0.0f) || IsNear(upright, 1.0f)) {
                        WalkBefore_710027d34c(mesh, cell, side, flags, width, total);
                        if (total < width)
                            WalkAfter_710027d34c(mesh, cell, side, flags, width, total);
                    } else {
                        UnkNavMeshSideSegment segment;
                        segment.start = {0, 0};
                        segment.end = {0, 0};
                        segment.field_0x10 = -1.0f;
                        fn_71002afea8(c, side, &segment);
                        UnkRay_l27d34c ray(segment.start + edge->normal, segment.start - edge->normal * width);
                        UnkHit_l27d34c hit;
                        Clear_710027d34c(hit);
                        f32 measured = width;
                        if (Cast_710027d34c(ray, cell, flags, hit)) {
                            f32 first = hit.param;
                            UnkRay_l27d34c back(segment.end - edge->normal, segment.end + edge->normal * width);
                            UnkHit_l27d34c other;
                            Clear_710027d34c(other);
                            if (Cast_710027d34c(back, cell, flags, other))
                                measured = total + (first * width - 1.0f) + (other.param * width - 1.0f);
                        }
                        total = measured;
                    }
                }
            }
        }
    }
    return total > width ? width : total;
}
