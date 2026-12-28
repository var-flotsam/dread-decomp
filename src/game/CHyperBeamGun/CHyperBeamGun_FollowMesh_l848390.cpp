// CHyperBeamGun's unit: the path of the beam between two hits, along the sides of the navigation mesh: finds
// the side under each hit, picks the way round that the target lets it take and walks to the second one.
// Returns the path's length, -1 when there is none.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkNavMeshPoint_b0252.h"
#include "game/UnkTU362.h"
#include "game/UnkTU363.h"
#include "game/malloc.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkBeamHit_l847740;
struct UnkCachedSegment2D;
struct UnkHyperBeamEntry_ovb0127;
struct UnkShape;
using UnkHyperBeamEntries_ovb0127 = base::global::CRntVector<UnkHyperBeamEntry_ovb0127>;

// Constructs a hit from a cell, a side and a point.
void fn_71002875d8(UnkNavMeshHit* self, u16 cell, u8 side, const CVector2D* at);

f32 fn_7100287748(UnkNavMeshPoint_b0252* self, UnkNavMesh* mesh);

struct UnkBeamLeg_l848f74;
using UnkBeamLegs_l848f74 = base::global::CRntVector<UnkBeamLeg_l848f74>;

struct UnkBeamTarget_l848f74 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual bool vf_0x50(const CVector2D& point);  // whether the beam may pass the point
};

// The side the walk ends at and the point on it.
struct UnkBeamGoal_l848f74 {
    u16 cell;
    u8 side;
    u8 pad_0x3;
    CVector2D point;
};

// The walk's state, all by reference.
struct UnkBeamWalk_l848f74 {
    const bool* reversed;
    UnkBeamLegs_l848f74* legs;
    f32* length;
    const UnkBeamGoal_l848f74* goal;
    CVector2D* last;
    UnkBeamTarget_l848f74* target;
    s32* budget;
};

// One step of the walk (CHyperBeamGun_Walk_l848f74.cpp).
bool fn_7100848f74(UnkBeamWalk_l848f74* walk, const UnkNavMeshCell* cell, const u8* side);

// Which way a walk goes round the mesh: towards the start of each side or towards its end.
enum UnkBeamDirection_l848390 : u8 { kTowardsStart_l848390, kTowardsEnd_l848390 };

// Where a beam hit is.
struct UnkBeamContact_l848390 {
    CVector3D position;
    u8 pad_0xc[0xc];
    CVector3D normal;  // 0x18
};

// A hit of the beam's query, as far as it is read here.
struct UnkBeamHit_l848390 {
    u8 pad_0x0[0x14];
    UnkBeamContact_l848390 contact;  // 0x14
};

struct UnkBeamPoint_l848390 {
    f32 x;
    f32 y;
    UnkBeamPoint_l848390(f32 x_, f32 y_) : x(x_), y(y_) {}
};

// The sweep that looks for the mesh under a hit: from one unit in front of the surface to one behind it.
struct UnkBeamSweep_l848390 {
    UnkBeamPoint_l848390 start;
    UnkBeamPoint_l848390 end;
    UnkBeamPoint_l848390 delta;

    explicit UnkBeamSweep_l848390(const UnkBeamContact_l848390& hit)
        : start(hit.position.x + hit.normal.x, hit.position.y + hit.normal.y),
          end(hit.position.x - hit.normal.x, hit.position.y - hit.normal.y),
          delta(end.x - start.x, end.y - start.y) {}
};

// fn_7100ebfa7c's result: no cell (0xffff), no side (0xff), points cleared.
struct UnkBeamSweepResult_l848390 {
    u16 cell;
    u8 side;
    UnkBeamPoint_l848390 points[5];
    f32 distance;
    UnkBeamSweepResult_l848390()
        : cell(0xffff), side(0xff),
          points{{0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}}, distance(0.0f) {}
};

// A segment and its length, measured on demand: UnkSegment2D without its last word, which the constructor leaves
// alone.
struct UnkBeamSegment_l848390 {
    CVector2D start;
    CVector2D end;
    f32 length;

    UnkBeamSegment_l848390(const CVector2D& s, const CVector2D& e) { new (this) UnkSegment2D(s, e); }

    f32 SquaredLength() { return fn_7100126238(reinterpret_cast<UnkCachedSegment2D*>(this)); }
};

struct UnkBeamProjected_l848390 : CVector2D {
    explicit UnkBeamProjected_l848390(const CVector3D& v) { fn_710007b430(this, &v); }
};

// A point on a side of a cell of the mesh.
struct UnkBeamMeshPoint_l848390 {
    u16 cell;
    u8 side;
    CVector2D point;

    UnkBeamMeshPoint_l848390(u16 cell_, u8 side_, const CVector2D& at) {
        fn_71002875d8(reinterpret_cast<UnkNavMeshHit*>(this), cell_, side_, &at);
    }
    ~UnkBeamMeshPoint_l848390() { fn_710028760c(reinterpret_cast<UnkElem_7100286624*>(this)); }

    bool IsValid() const { return cell != 0xffff && side != 0xff; }
};

// Where a walk along the mesh has got to, and how far it is from where it began.
struct UnkBeamMeshCursor_l848390 {
    u16 cell;
    u8 side;
    CVector2D point;
    f32 distance;

    UnkBeamMeshCursor_l848390() { fn_71002878dc(reinterpret_cast<UnkMsg_b152*>(this)); }
    ~UnkBeamMeshCursor_l848390() { fn_7100287954(reinterpret_cast<UnkMsg_b152*>(this)); }
};

struct UnkBeamMeshEdge_l848390 {
    u8 index;
    u8 pad_0x1[0x7];
    f32 length;  // 0x8
};

// A cell as the mesh's array holds it.
struct UnkBeamMeshCell_l848390 {
    u8 pad_0x0[0x70];
};

struct UnkBeamMesh_l848390 {
    u8 pad_0x0[0x290];
    UnkBeamMeshCell_l848390* cells;  // 0x290
};

static inline UnkNavMeshManager* NavMeshManager_l848390() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

static inline UnkNavMeshCell* MeshCell_l848390(UnkNavMesh* mesh, u16 cell) {
    return reinterpret_cast<UnkNavMeshCell*>(&reinterpret_cast<UnkBeamMesh_l848390*>(mesh)->cells[cell]);
}

static inline const CVector2D& SideStart_l848390(const UnkNavMeshSideSegment& side) {
    return side.start;
}
static inline const CVector2D& SideEnd_l848390(const UnkNavMeshSideSegment& side) {
    return side.end;
}

// Side `side` of the cell, as the segment between its two points; false when there is none.
static inline bool CellSide_l848390(UnkNavMeshCell* cell, u8 side, UnkNavMeshSideSegment* out) {
    return fn_71002afea8(cell, &side, out);
}

static inline const UnkBeamMeshEdge_l848390* CellEdge_l848390(UnkNavMeshCell* cell, const u8* side) {
    return reinterpret_cast<const UnkBeamMeshEdge_l848390*>(fn_71002afbe4(cell, side));
}

// Walks the sides of the mesh from a point on one (`fraction` along it), in either direction, for as long as
// `walk` wants to go on and there is a next side.
static inline UnkBeamMeshCursor_l848390 WalkMesh_l848390(UnkNavMesh* mesh, const UnkBeamMeshPoint_l848390& from,
                                                         f32 fraction, UnkBeamDirection_l848390 direction,
                                                         const CVector2D& widths, u32 flags, UnkBeamWalk_l848f74 walk) {
    UnkBeamMeshCursor_l848390 at;
    if (from.IsValid()) {
        UnkNavMeshCell* cell = MeshCell_l848390(mesh, from.cell);
        const UnkBeamMeshEdge_l848390* edge = CellEdge_l848390(cell, &from.side);
        UnkNavMeshSideSegment segment = {};
        segment.field_0x10 = -1.0f;
        fn_71002afea8(cell, &from.side, &segment);
        const f32 y = segment.start.y;
        at.distance = 0.0f;
        const f32 width = segment.end.x - segment.start.x;
        at.point.x = width * fraction + segment.start.x;
        const f32 end_y = segment.end.y;
        at.point.y = y + fraction * (end_y - segment.start.y);
        at.cell = from.cell;
        at.side = from.side;
        if (fn_7100848f74(&walk, cell, &edge->index)) {
            const f32 length = edge->length;
            at.distance = (direction ? 1.0f - fraction : fraction) * length;
            const CVector2D& point = direction ? segment.end : segment.start;
            at.point.x = point.x;
            u16 current_cell = from.cell;
            u8 current_side = from.side;
            at.point.y = point.y;
            for (;;) {
                u16 next_cell = 0xffff;
                u8 next_side = 0xff;
                UnkNavMeshSideSegment next;
                if (!fn_710027c460(mesh, current_cell, current_side, direction != kTowardsStart_l848390, &widths,
                                   flags, &next_cell, &next_side))
                    break;
                const CVector2D& corner = direction ? next.end : next.start;
                cell = MeshCell_l848390(mesh, next_cell);
                edge = CellEdge_l848390(cell, &next_side);
                if (!fn_7100848f74(&walk, cell, &edge->index))
                    break;
                next = UnkNavMeshSideSegment{};
                next.field_0x10 = -1.0f;
                fn_71002afea8(cell, &next_side, &next);
                at.distance = edge->length + at.distance;
                at.point.x = corner.x;
                at.point.y = corner.y;
                current_side = next_side;
                current_cell = next_cell;
                at.cell = current_cell;
                at.side = current_side;
            }
        }
    }
    return at;
}

f32 fn_7100848390(UnkShape* shape, const UnkBeamHit_l847740* from, const UnkBeamHit_l847740* to,
                  UnkHyperBeamEntries_ovb0127* path) {
    UnkBeamTarget_l848f74* target = reinterpret_cast<UnkBeamTarget_l848f74*>(shape);
    UnkBeamLegs_l848f74* legs = reinterpret_cast<UnkBeamLegs_l848f74*>(path);
    f32 length = -1.0f;
    UnkNavMesh* mesh = NavMeshManager_l848390()->navmesh;
    if (!mesh)
        return -1.0f;

    const UnkBeamContact_l848390& to_contact = reinterpret_cast<const UnkBeamHit_l848390*>(to)->contact;
    const UnkBeamContact_l848390& from_contact = reinterpret_cast<const UnkBeamHit_l848390*>(from)->contact;
    UnkBeamSweep_l848390 from_sweep(from_contact);
    UnkBeamSweepResult_l848390 from_result;
    UnkBeamSweep_l848390 to_sweep(to_contact);
    UnkBeamSweepResult_l848390 to_result;
    if (fn_7100ebfa7c(NavMeshManager_l848390(), reinterpret_cast<const UnkSweep2D*>(&from_sweep),
                      reinterpret_cast<Result*>(&from_result), 0.0f, 0, -1.0f) &&
        fn_7100ebfa7c(NavMeshManager_l848390(), reinterpret_cast<const UnkSweep2D*>(&to_sweep),
                      reinterpret_cast<Result*>(&to_result), 0.0f, 0, -1.0f)) {
        UnkBeamMeshPoint_l848390 start(from_result.cell, from_result.side, UnkBeamProjected_l848390(from_contact.position));
        UnkBeamMeshPoint_l848390 goal(to_result.cell, to_result.side, UnkBeamProjected_l848390(to_contact.position));

        UnkNavMeshCell* cell = fn_710027a33c(mesh, from_result.cell);
        UnkNavMeshSideSegment segment = {};
        segment.field_0x10 = -1.0f;
        UnkBeamDirection_l848390 direction = kTowardsEnd_l848390;
        if (CellSide_l848390(cell, from_result.side, &segment) && !target->vf_0x50(segment.end))
            direction = kTowardsStart_l848390;

        length = UnkBeamSegment_l848390(start.point, direction == kTowardsStart_l848390 ? SideStart_l848390(segment)
                                                                                        : SideEnd_l848390(segment))
                     .SquaredLength();
        s32 budget = 100;
        UnkBeamProjected_l848390 last(from_contact.position);
        WalkMesh_l848390(mesh, start, fn_7100287748(reinterpret_cast<UnkNavMeshPoint_b0252*>(&start), mesh), direction, CVector2D{45.0f, 45.0f}, 0,
                         UnkBeamWalk_l848f74{reinterpret_cast<const bool*>(&direction), legs, &length,
                                             reinterpret_cast<const UnkBeamGoal_l848f74*>(&goal), &last, target,
                                             &budget});
    }
    return length;
}
