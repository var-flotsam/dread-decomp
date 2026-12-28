// behaviortree::CAutclastComputeAttackPositionAction's unit: fits `point` onto the navigation mesh beside
// side `index` of a polygon. It probes the mesh across the side, then measures how far the floor side it
// hit runs straight each way (up to 300); with less than 300 in all it fails, else it moves `point` so that
// 150 is left on the short side.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU55.h"
#include "game/malloc.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

#include <new>
#include "game/CCharClassAIComponent.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkSource_7100286798;

struct UnkAutclastAI_l3b381c {
    u8 pad_0x0[0x10];
    UnkSource_7100286798* field_0x10;
};

struct UnkAutclastOwner_l3b381c {
    u8 pad_0x0[0x240];
    UnkAutclastAI_l3b381c* ai;  // 0x240
};

struct UnkAutclastAction_l3b3e10;  // The caller's name for the action.
struct UnkAutclastAction_l3b381c {
    u8 pad_0x0[0x18];
    UnkAutclastOwner_l3b381c* owner;  // 0x18
};

struct UnkProbePoint_l3b381c {
    f32 x;
    f32 y;
    UnkProbePoint_l3b381c(f32 x_, f32 y_) : x(x_), y(y_) {}
};

// A probe from `start` to `end` (the mesh query's segment).
struct UnkProbeSegment_l3b381c {
    UnkProbePoint_l3b381c start;
    UnkProbePoint_l3b381c end;
    UnkProbePoint_l3b381c delta;
    UnkProbeSegment_l3b381c(const UnkProbePoint_l3b381c& s, const UnkProbePoint_l3b381c& e)
        : start(s), end(e), delta(e.x - s.x, e.y - s.y) {}
};

// What the query found: the cell and side hit and the point.
struct UnkProbeResult_l3b381c {
    u16 cell;
    u8 side;
    UnkProbePoint_l3b381c points[5];
    f32 distance;
    UnkProbeResult_l3b381c()
        : cell(0xffff), side(0xff),
          points{{0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}}, distance(0.0f) {}
};

// A floor side's segment. The original's segment has no sixth word (UnkSegment2D counts one).
struct UnkFloorSegment_l3b381c {
    CVector2D start;
    CVector2D end;
    f32 length;

    // UnkSegment2D's constructor sets these five words.
    UnkFloorSegment_l3b381c(const CVector2D& s, const CVector2D& e) { new (static_cast<void*>(this)) UnkSegment2D(s, e); }
    const UnkSegment2D* Base() const { return reinterpret_cast<const UnkSegment2D*>(this); }
};

// The vertex ids at either end of a floor side, copied as the two halfwords they are (UnkNavMeshSidePair
// has them in a union with a word).
struct UnkFloorEnds_l3b381c {
    u16 a;
    u16 b;
    UnkFloorEnds_l3b381c() {}
    UnkFloorEnds_l3b381c(const UnkFloorEnds_l3b381c&);
};

static inline UnkFloorEnds_l3b381c SideEnds_l3b381c(UnkNavMeshCell* cell, u8* side) {
    using EndsFn = UnkFloorEnds_l3b381c (*)(UnkNavMeshCell*, u8*);
    return reinterpret_cast<EndsFn>(fn_71002afe60)(cell, side);
}

static inline UnkNavMeshManager* NavMeshManager_l3b381c() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

static inline const CVector2D& Vertex_l3b381c(UnkNavMesh* mesh, u16 index) {
    return *reinterpret_cast<const CVector2D*>(CNavMesh_GetVertex(mesh, index));
}

// Side `i` of the polygon: from its vertex to the next one (the first after the last).
static inline UnkSegment2D PolygonSide_l3b381c(const UnkPolygon2D* polygon, u32 i) {
    const CVector3D* points = reinterpret_cast<const CVector3D*>(polygon->vertices);
    const CVector3D& from = points[i];
    const CVector3D& to = polygon->count - 1 != i ? points[i + 1] : points[0];
    return UnkSegment2D(reinterpret_cast<const CVector2D&>(from), reinterpret_cast<const CVector2D&>(to));
}

static inline CVector2D Direction_l3b381c(const UnkSegment2D& segment) {
    CVector2D along = segment.end - segment.start;
    f32 length = Length(along);
    if (length != 0.0f) {
        f32 inv = 1.0f / length;
        along.x *= inv;
        along.y *= inv;
    }
    return along;
}

static inline UnkVec2Result Normal_l3b381c(const UnkSegment2D& segment) {
    return fn_7100125e78(&segment);
}

static inline UnkVec2Result Normal_l3b381c(const UnkFloorSegment_l3b381c& segment) {
    return fn_7100125e78(segment.Base());
}

static inline void Assign_l3b381c(UnkFloorSegment_l3b381c& to, const UnkFloorSegment_l3b381c& from) {
    fn_7100125b44(reinterpret_cast<UnkSegment2D*>(&to), from.Base());
}

// Whether a floor side is close to horizontal or vertical, by its normal.
static inline bool RunsAlongAnAxis_l3b381c(const UnkVec2Result& normal) {
    return fabsf(normal.x) > 0.95f || fabsf(normal.y) > 0.95f;
}

static inline f32 Dot_l3b381c(const UnkVec2Result& a, const UnkVec2Result& b) {
    return a.x * b.x + a.y * b.y;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_71003b381c(UnkAutclastAction_l3b3e10* action, u32 index, const UnkPolygon2D* polygon, const CVector2D* point) {
    auto* self = reinterpret_cast<UnkAutclastAction_l3b381c*>(action);
    CVector2D* pos = const_cast<CVector2D*>(point);  // The caller declares it const, but it is moved here.
    UnkNavMesh* mesh = NavMeshManager_l3b381c()->navmesh;
    CVector2D along = Direction_l3b381c(PolygonSide_l3b381c(polygon, index));
    UnkVec2Result normal = Normal_l3b381c(PolygonSide_l3b381c(polygon, index));
    u32 flags = fn_7100413fd0(self->owner->ai->field_0x10);

    // Probe the mesh across the side, 100 each way from `pos`.
    UnkProbeResult_l3b381c hit;
    f32 nx = normal.x * 100.0f;
    f32 ny = normal.y * 100.0f;
    UnkProbeSegment_l3b381c probe(UnkProbePoint_l3b381c(nx + pos->x, ny + pos->y),
                                  UnkProbePoint_l3b381c(pos->x - nx, pos->y - ny));
    if (!fn_7100ebfa7c(NavMeshManager_l3b381c(), reinterpret_cast<const UnkSweep2D*>(&probe), reinterpret_cast<Result*>(&hit),
                       5.0f, 0, -1.0f))
        return false;
    u8 hitSide = hit.side;
    u16 hitCell = hit.cell;
    fn_710007b444(pos, reinterpret_cast<const UnkVec3*>(&hit.points[0]));

    // How far the floor runs straight on from `pos`: back towards the sides' starts, then forward.
    f32 back = 0.0f;
    f32 front = 0.0f;
    u8 side;
    u16 cell;
    for (u32 forward = 0; forward < 2; ++forward) {
        side = hitSide;
        cell = hitCell;
        UnkFloorEnds_l3b381c ends = SideEnds_l3b381c(fn_710027a33c(mesh, cell), &side);
        UnkFloorSegment_l3b381c edge(Vertex_l3b381c(mesh, ends.a), Vertex_l3b381c(mesh, ends.b));
        UnkVec2Result edgeNormal = Normal_l3b381c(edge);
        if (!RunsAlongAnAxis_l3b381c(edgeNormal))
            return false;
        f32 length = fabsf(Length((forward ? edge.end : edge.start) - *pos));
        while (length <= 300.0f) {
            {
                CVector2D widths = {1.0f, 1.0f};
                if (!fn_710027c460(mesh, cell, side, forward != 0, &widths, flags, &cell, &side))
                    break;
            }
            ends = SideEnds_l3b381c(fn_710027a33c(mesh, cell), &side);
            Assign_l3b381c(edge, UnkFloorSegment_l3b381c(Vertex_l3b381c(mesh, ends.a), Vertex_l3b381c(mesh, ends.b)));
            if (!(Dot_l3b381c(normal, Normal_l3b381c(edge)) > 0.99f))
                break;
            length += fn_7100125fbc(edge.Base());
        }
        if (forward)
            front = length;
        else
            back = length;
    }

    if (back + front < 300.0f)
        return false;
    if (back < 150.0f) {
        f32 shift = 150.0f - back;
        pos->x = along.x * shift + pos->x;
        pos->y = along.y * shift + pos->y;
    } else if (front < 150.0f) {
        f32 shift = 150.0f - front;
        pos->x = pos->x - along.x * shift;
        pos->y = pos->y - along.y * shift;
    }
    return true;
}
