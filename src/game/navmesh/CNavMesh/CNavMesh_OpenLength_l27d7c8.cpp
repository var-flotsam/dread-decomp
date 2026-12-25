// navmesh::CNavMesh: follows the sides in line with a side of a cell and adds up their lengths: those of the first
// sides that fn_71002afc84 accepts, and those of all. Where the line ends with every side accepted, it goes on in
// the neighbour across the last side.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU367.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

using Cell = UnkNavMeshCell;

// The edge record: the neighbour and, at each end, the cell and the edge in line with it.
struct UnkEdge_l27d7c8 {
    u8 index;
    u8 pad_0x1;
    u16 neighbour;      // 0x2
    u8 neighbour_side;  // 0x4
    u8 pad_0x5[0x13];
    const u16* before_cell;  // 0x18
    const u8* before_side;   // 0x20
    const u16* after_cell;   // 0x28
    const u8* after_side;    // 0x30
};
static_assert(sizeof(UnkEdge_l27d7c8) == 0x38, "UnkEdge_l27d7c8 layout");

struct UnkCellSlot_l27d7c8 {
    Cell cell;
    u8 pad[0x70 - sizeof(Cell)];
};
static_assert(sizeof(UnkCellSlot_l27d7c8) == 0x70, "UnkCellSlot_l27d7c8 layout");

struct UnkMesh_l27d7c8 {
    u8 pad_0x0[0x290];
    UnkCellSlot_l27d7c8* cells;  // 0x290
    u32 cell_count;              // 0x298
};

static inline UnkNavMeshManager* Manager_710027d7c8() {
    if (!g_unk_71726a4510) {
        UnkNavMeshManager* m = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(m);
        g_unk_71726a4510 = m;
    }
    return g_unk_71726a4510;
}

static inline const UnkEdge_l27d7c8* Edge_710027d7c8(Cell* cell, const u8* side) {
    return reinterpret_cast<const UnkEdge_l27d7c8*>(fn_71002afbe4(cell, side));
}

static inline bool IsCellOpen_710027d7c8(const u16* cell, u32 flags) {
    return fn_71002af6fc(reinterpret_cast<UnkRegion_710027a41c*>(const_cast<u16*>(cell)), flags);
}

// The side in line with this one at one of its ends; false when there is none.
inline bool Next_710027d7c8(UnkMesh_l27d7c8* mesh, const u16& cell, const u8& side, bool before, u32 flags,
                            u16& next_cell, u8& next_side) {
    if (cell < mesh->cell_count && side < mesh->cells[cell].cell.field_0x10) {
        const UnkEdge_l27d7c8* edge = Edge_710027d7c8(&mesh->cells[cell].cell, &side);
        if (before) {
            if (edge->before_cell && edge->before_side && IsCellOpen_710027d7c8(edge->before_cell, flags)) {
                next_cell = *edge->before_cell;
                next_side = *edge->before_side;
                return true;
            }
        } else {
            if (edge->after_cell && edge->after_side && IsCellOpen_710027d7c8(edge->after_cell, flags)) {
                next_cell = *edge->after_cell;
                next_side = *edge->after_side;
                return true;
            }
        }
    }
    return false;
}

void fn_710027d7c8(UnkNavMesh* self, const u16* cell, const u8* side, bool forward, u32 flags, f32* out_a, f32* out_b) {
    UnkMesh_l27d7c8* mesh = reinterpret_cast<UnkMesh_l27d7c8*>(Manager_710027d7c8()->navmesh);
    u8 from_side = *side;
    u16 from_cell = *cell;
    u16 current_cell = from_cell;
    u8 current_side = from_side;
    bool open = true;
    bool first_line = true;
    f32 open_length = 0.0f;
    f32 length = 0.0f;
    for (;;) {
        UnkNavMeshSideSegment segment;
        segment.start = {0, 0};
        segment.end = {0, 0};
        segment.field_0x10 = -1.0f;
        Cell* current = &mesh->cells[current_cell].cell;
        open = open && fn_71002afc84(const_cast<Cell*>(current), &current_side, flags);
        fn_71002afea8(current, &current_side, &segment);
        const UnkSegment2D* line = reinterpret_cast<const UnkSegment2D*>(&segment);
        f32 side_length = fn_7100125fbc(line);
        if (open)
            open_length += fn_7100125fbc(line);
        length += side_length;
        from_cell = current_cell;
        from_side = current_side;
        if (Next_710027d7c8(mesh, from_cell, from_side, forward, flags, current_cell, current_side))
            continue;
        if (!open) {
            // Not every side was accepted: the lengths change places when the line never crossed a side.
            f32 a = first_line ? length : open_length;
            f32 b = first_line ? open_length : length;
            open_length = a;
            length = b;
            break;
        }
        const UnkEdge_l27d7c8* across = Edge_710027d7c8(current, &from_side);
        from_cell = across->neighbour;
        from_side = across->neighbour_side;
        if (!Next_710027d7c8(mesh, from_cell, from_side, !forward, flags, current_cell, current_side))
            break;
        forward = !forward;
        open = false;
        first_line = false;
    }
    *out_a = open_length;
    *out_b = length;
}
