// CCharacterMovement's unit: from a hit on a navmesh cell side, walks side to side round the cell corners while the
// sides face down, returns where that floor ends and how far it is, and reports which way the first side that is not
// floor slopes.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshHit.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkNavMeshPoint_b0252.h"
#include "game/UnkTU363.h"
#include "game/UnkTU39.h"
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

    void SetPoint(const CVector2D& at) {
        point.x = at.x;
        point.y = at.y;
    }
};

// An edge record as the walk reads it (UnkNavMeshEdge).
struct UnkNavFloorEdge_l97a1fc {
    u8 pad_0x0[0x8];
    f32 length;    // 0x8
    f32 normal_x;  // 0xc
    f32 normal_y;  // 0x10

    // Whether the side faces down enough to be floor.
    bool IsFloor() const { return normal_y * -0.0f - normal_x <= -0.5f; }
    f32 Slope() const { return normal_y + normal_x * 0.0f; }
};

struct UnkNavCellSlot_l97a1fc {
    u8 data[0x70];
};

struct UnkNavMeshView_l97a1fc {
    u8 pad_0x0[0x290];
    UnkNavCellSlot_l97a1fc* cells;  // 0x290

    UnkNavMeshCell* Cell(u16 id) { return reinterpret_cast<UnkNavMeshCell*>(&cells[id]); }
};

static inline UnkNavMeshManager* NavManager() {
    if (!g_unk_71726a4510) {
        UnkNavMeshManager* m = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(m);
        g_unk_71726a4510 = m;
    }
    return g_unk_71726a4510;
}

static inline const UnkNavFloorEdge_l97a1fc* EdgeOf(UnkNavMeshCell* cell, const u8* side) {
    return reinterpret_cast<const UnkNavFloorEdge_l97a1fc*>(fn_71002afbe4(cell, side));
}

static inline void Reset(UnkNavMeshSideSegment* segment) {
    segment->start.x = 0.0f;
    segment->start.y = 0.0f;
    segment->end.x = 0.0f;
    segment->end.y = 0.0f;
    segment->field_0x10 = -1.0f;
}

static inline bool IsSide(u16 cell, u8 side) {
    return cell != 0xffff && side != 0xff;
}

static inline CVector2D Add(const CVector2D& a, const CVector2D& b) { return {a.x + b.x, a.y + b.y}; }
static inline CVector2D Sub(const CVector2D& a, const CVector2D& b) { return {a.x - b.x, a.y - b.y}; }
static inline CVector2D Scale(const CVector2D& a, f32 t) { return {a.x * t, a.y * t}; }

// Reports whether the side slopes up the way the walk goes, when the caller asks.
static inline void ReportSlope(bool* out, const UnkNavFloorEdge_l97a1fc* edge, bool forward) {
    if (!out)
        return;
    if (forward)
        *out = edge->Slope() > 0.0f;
    else
        *out = edge->Slope() < 0.0f;
}

// Walks from `t` of the way along the side to the end of the floor, and reports whether the side that ends it slopes up
// the way the walk goes.
static inline UnkNavWalk_l97a1fc WalkFloor(UnkNavMesh* mesh, const u16& start_cell, const u8& start_side, f32 t,
                                           bool forward, const CVector2D& widths, bool* slopes_forward) {
    UnkNavWalk_l97a1fc walk;
    if (!IsSide(start_cell, start_side))
        return walk;
    UnkNavMeshSideSegment segment;
    u16 next_cell;
    u8 next_side;
    auto* view = reinterpret_cast<UnkNavMeshView_l97a1fc*>(mesh);
    UnkNavMeshCell* cell = view->Cell(start_cell);
    const UnkNavFloorEdge_l97a1fc* edge = EdgeOf(cell, &start_side);
    Reset(&segment);
    fn_71002afea8(cell, &start_side, &segment);
    walk.length = 0.0f;
    walk.point = Add(segment.start, Scale(Sub(segment.end, segment.start), t));
    walk.cell = start_cell;
    walk.side = start_side;
    if (!edge->IsFloor()) {
        ReportSlope(slopes_forward, edge, forward);
        return walk;
    }
    walk.length = edge->length * (forward ? 1.0f - t : t);
    walk.SetPoint(forward ? segment.end : segment.start);
    UnkNavMeshSideSegment next_segment;
    const CVector2D& next_end = forward ? next_segment.end : next_segment.start;
    next_cell = 0xffff;
    next_side = 0xff;
    while (fn_710027c460(mesh, walk.cell, walk.side, forward, &widths, 0, &next_cell, &next_side)) {
        cell = view->Cell(next_cell);
        edge = EdgeOf(cell, &next_side);
        if (!edge->IsFloor()) {
            ReportSlope(slopes_forward, edge, forward);
            return walk;
        }
        Reset(&next_segment);
        fn_71002afea8(cell, &next_side, &next_segment);
        walk.length = edge->length + walk.length;
        walk.SetPoint(next_end);
        walk.cell = next_cell;
        walk.side = next_side;
        next_cell = 0xffff;
        next_side = 0xff;
    }
    return walk;
}

void fn_710097a1fc(UnkNavProbe_l979f18* probe, bool facing_away, UnkNavResult_l979f18* out, bool* found) {
    UnkNavMesh* mesh = NavManager()->navmesh;
    UnkNavMeshHit* hit = probe->hit;
    const f32 t = fn_7100287748(reinterpret_cast<UnkNavMeshPoint_b0252*>(hit), *probe->mesh);
    const UnkNavWalk_l97a1fc walk =
        WalkFloor(mesh, hit->cell, hit->side, t, facing_away, CVector2D{45.0f, 90.0f}, found);
    const u16 cell = walk.cell;
    out->side = walk.side;
    out->cell = cell;
    out->point.x = walk.point.x;
    out->point.y = walk.point.y;
    out->value = walk.length;
}
