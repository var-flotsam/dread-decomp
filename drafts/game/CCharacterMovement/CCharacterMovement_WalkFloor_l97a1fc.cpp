// CCharacterMovement's unit: from a hit on a navmesh cell side, walks side to side round the cell
// corners while the sides face down, returns where that floor ends and how far it is, and reports
// which way the first side that is not floor slopes. Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshHit.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkNavMeshPoint_b0252.h"
#include "game/UnkTU363.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

using base::math::CVector2D;

f32 fn_7100287748(UnkNavMeshPoint_b0252* self, UnkNavMesh* mesh);

// A result: the hit's cell, side and point, and the value of the list it came from.
struct UnkNavResult_l979f18 {
    u16 cell;
    u8 side;
    CVector2D point;  // 0x4
    f32 value;        // 0xc
};

// What the probe reads: the hit, the limit and the mesh.
struct UnkNavProbe_l979f18 {
    UnkNavMeshHit* hit;
    f32* limit;
    UnkNavMesh** mesh;
};

// The position walked to and the length walked to reach it.
struct UnkNavWalk_l97a1fc {
    u16 cell;
    u8 side;
    CVector2D point;  // 0x4
    f32 length;       // 0xc
    UnkNavWalk_l97a1fc() { fn_71002878dc(reinterpret_cast<UnkMsg_b152*>(this)); }
    ~UnkNavWalk_l97a1fc() { fn_7100287954(reinterpret_cast<UnkMsg_b152*>(this)); }
};

struct UnkNavSideInfo_l97a1fc {
    u8 pad_0x0[0x8];
    f32 length;  // 0x8
    f32 nx;      // 0xc, the side's normal
    f32 ny;      // 0x10
};

struct UnkNavCellEntry_l97a1fc {
    UnkNavMeshCell cell;
    u8 pad_0x68[0x8];
};
static_assert(sizeof(UnkNavCellEntry_l97a1fc) == 0x70, "UnkNavCellEntry_l97a1fc layout");

struct UnkNavCells_l97a1fc {
    u8 pad_0x0[0x290];
    UnkNavCellEntry_l97a1fc* cells;  // 0x290
};

inline UnkNavMeshCell* CellAt(UnkNavMesh* mesh, u16 id) {
    return &reinterpret_cast<UnkNavCells_l97a1fc*>(mesh)->cells[id].cell;
}

inline const UnkNavSideInfo_l97a1fc* SideInfo(UnkNavMeshCell* cell, const u8* side) {
    return reinterpret_cast<const UnkNavSideInfo_l97a1fc*>(fn_71002afbe4(cell, side));
}

// Whether the side's normal points down enough for it to be floor.
inline bool IsFloor(const UnkNavSideInfo_l97a1fc* info) {
    return info->ny * -0.0f - info->nx <= -0.5f;
}

inline void ReportSlope(const UnkNavSideInfo_l97a1fc* info, bool forward, bool* slopes_forward) {
    if (slopes_forward) {
        const f32 slope = info->ny + info->nx * 0.0f;
        if (forward)
            *slopes_forward = slope > 0.0f;
        else
            *slopes_forward = slope < 0.0f;
    }
}

// From the hit's side: reports its slope when it is not floor, else walks on from it.
static inline void WalkFromSide(UnkNavWalk_l97a1fc& walk, UnkNavMesh* mesh, const UnkNavMeshHit* hit, const u8* side,
                                f32 t, bool forward, const CVector2D& widths, bool* slopes_forward) {
    UnkNavMeshCell* cell = CellAt(mesh, hit->cell);
    const UnkNavSideInfo_l97a1fc* info = SideInfo(cell, side);
    UnkNavMeshSideSegment segment;
    u16 next_cell;
    u8 next_side;
    UnkNavMeshSideSegment next_segment;
    segment.field_0x10 = -1.0f;
    segment.start = CVector2D{0.0f, 0.0f};
    segment.end = CVector2D{0.0f, 0.0f};
    fn_71002afea8(cell, side, &segment);
    walk.length = 0.0f;
    walk.point.x = segment.start.x + t * (segment.end.x - segment.start.x);
    walk.point.y = segment.start.y + t * (segment.end.y - segment.start.y);
    walk.cell = hit->cell;
    walk.side = *side;
    if (!IsFloor(info)) {
        ReportSlope(info, forward, slopes_forward);
        return;
    }
    const f32 left = forward ? 1.0f - t : t;
    walk.point = forward ? segment.end : segment.start;
    const CVector2D& next_end = forward ? next_segment.end : next_segment.start;
    next_cell = 0xffff;
    next_side = 0xff;
    walk.length = left * info->length;
    while (fn_710027c460(mesh, walk.cell, walk.side, forward, &widths, 0, &next_cell, &next_side)) {
        UnkNavMeshCell* to = CellAt(mesh, next_cell);
        const UnkNavSideInfo_l97a1fc* next = SideInfo(to, &next_side);
        if (!IsFloor(next)) {
            ReportSlope(next, forward, slopes_forward);
            break;
        }
        next_segment.field_0x10 = -1.0f;
        next_segment.start = CVector2D{0.0f, 0.0f};
        next_segment.end = CVector2D{0.0f, 0.0f};
        fn_71002afea8(to, &next_side, &next_segment);
        walk.length = next->length + walk.length;
        walk.point = next_end;
        walk.cell = next_cell;
        walk.side = next_side;
        next_side = 0xff;
        next_cell = 0xffff;
    }
}

static inline void WalkFloor(UnkNavMesh* mesh, const UnkNavMeshHit* hit, f32 t, bool forward, const CVector2D& widths,
                             UnkNavResult_l979f18* out, bool* slopes_forward) {
    UnkNavWalk_l97a1fc walk;
    const u8* side = &hit->side;
    const u8 first_side = *side;
    if (hit->cell != 0xffff && first_side != 0xff)
        WalkFromSide(walk, mesh, hit, side, t, forward, widths, slopes_forward);
    const u16 cell = walk.cell;
    const u8 end_side = walk.side;
    out->side = end_side;
    out->cell = cell;
    out->point.x = walk.point.x;
    out->point.y = walk.point.y;
    out->value = walk.length;
}

void fn_710097a1fc(UnkNavProbe_l979f18* probe, bool forward, UnkNavResult_l979f18* out, bool* slopes_forward) {
    if (!g_unk_71726a4510) {
        UnkNavMeshManager* manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    UnkNavMeshHit* hit = probe->hit;
    UnkNavMesh* mesh = g_unk_71726a4510->navmesh;
    const f32 t = fn_7100287748(reinterpret_cast<UnkNavMeshPoint_b0252*>(hit), *probe->mesh);
    WalkFloor(mesh, hit, t, forward, CVector2D{45.0f, 90.0f}, out, slopes_forward);
}
