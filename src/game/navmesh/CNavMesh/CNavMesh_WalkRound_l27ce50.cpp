// navmesh::CNavMesh: the walk round a corner of a cell. From side `side` to the next one; it ends on a
// side facing `widths`, else goes on through an opening wide enough for `limit`.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/IsNear.h"
#include "game/UnkNavMeshCell.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

using base::math::CVector2D;

// The two widths the walks take (passed by value: its copy is out of line in the callee's view).
struct UnkNavWidthsCd40 {
    f32 x;
    f32 y;
    UnkNavWidthsCd40(const UnkNavWidthsCd40& o) : x(o.x), y(o.y) {}
};

struct UnkNavMeshCellSlot_l27ce50 {
    UnkNavMeshCell cell;
    u8 pad[0x70 - sizeof(UnkNavMeshCell)];
};

struct UnkNavMesh_l27ce50 {
    u8 pad_0x0[0x290];
    UnkNavMeshCellSlot_l27ce50* cells;  // +0x290
    u32 cell_count;                     // +0x298
};

struct UnkNavMeshEdge_l27ce50 {
    u8 index;
    u8 pad_0x1;
    u16 neighbour;      // +0x2
    u8 neighbour_side;  // +0x4
    u8 pad_0x5[0x3];
    f32 width;  // +0x8
};

static inline UnkNavMesh_l27ce50* L(UnkNavMesh* self) { return reinterpret_cast<UnkNavMesh_l27ce50*>(self); }

// The number of sides of a cell: the header's byte is the low byte of a word.
static inline u8 SideCount(const UnkNavMeshCell* c) { return (u8)*reinterpret_cast<const u32*>(&c->field_0x10); }

// The next side of `cell` going round it forwards or backwards.
static inline u8 StepSide(UnkNavMesh* self, u16 cell, u8 side, bool forward) {
    if (forward)
        return SideCount(&L(self)->cells[cell].cell) - 1 == side ? 0 : side + 1;
    if (side == 0)
        side = SideCount(&L(self)->cells[cell].cell);
    return side - 1;
}

static inline bool IsZero(f32 v) { return v - 0.001f <= 0.0f && v + 0.001f >= 0.0f; }

// Whether the edge on `side` of `cell` is crossable and wide enough for an object of half width
// `half`.
static inline bool Fits(UnkNavMesh* self, u32 index, u16 cell, const u16& key,
                        const u8& side, f32 half, u32 flags) {
    if (index < L(self)->cell_count && side < SideCount(&L(self)->cells[cell].cell)) {
        UnkNavMeshCell* c = &L(self)->cells[cell].cell;
        UnkNavMeshEdge* e = fn_71002afbe4(c, &side);
        if (fn_71002afcd8(c, e, flags)) {
            if (IsZero(half))
                return true;
            f32 full = half * 2.0f;
            if (full <= reinterpret_cast<const UnkNavMeshEdge_l27ce50*>(e)->width)
                return true;
            if (full <= fn_710027d34c(self, &key, &side, flags, full))
                return true;
        }
    }
    return false;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_710027ce50(UnkNavMesh* self, u16 cell, u8 side, bool forward, UnkNavWidthsCd40 widths, u32 flags,
                   f32 limit, u16* out_cell, u8* out_side, const u16& start_cell, const u8& start_side) {
    u16 id = cell;
    u32 index = id;
    if (index == 0xffff || side == 0xff)
        return false;
    UnkNavMeshCell* c = &L(self)->cells[cell].cell;
    u8 next;
    const UnkNavMeshEdge* edge;
    CVector2D normal;
    if (forward) {
        next = StepSide(self, cell, side, true);
        edge = fn_71002afc34(c, &next);
        normal.x = edge->field_0xc;
        normal.y = edge->field_0x10;
    } else {
        next = StepSide(self, cell, side, false);
        edge = fn_71002afc34(c, &next);
        normal.x = -edge->field_0xc;
        normal.y = -edge->field_0x10;
    }
    if (IsNear(normal.x, widths.x) && IsNear(normal.y, widths.y)) {
        *out_cell = cell;
        *out_side = next;
        return true;
    }
    const UnkNavMeshEdge_l27ce50* e = reinterpret_cast<const UnkNavMeshEdge_l27ce50*>(edge);
    if (e->neighbour == start_cell && e->neighbour_side == start_side)
        return false;
    if (!fn_71002afcd8(c, const_cast<UnkNavMeshEdge*>(edge), flags))
        return false;
    if (!Fits(self, index, cell, id, next, limit, flags))
        return false;
    return fn_710027ce50(self, e->neighbour, e->neighbour_side, forward, widths, flags, limit, out_cell, out_side,
                         start_cell, start_side);
}
