// UnkTU367: whether a navigation cell is about one morph ball (100 units) across: its bounds when no side can be
// walked round, else the way between the walls seen from its centre, along an axis or a diagonal.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkSweep2D.h"
#include "game/UnkTU2568.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkNavMeshBounds_b0252 {
    f32 min_x, min_y, max_x, max_y;
    UnkNavMeshBounds_b0252() {}
    UnkNavMeshBounds_b0252(const UnkNavMeshBounds_b0252& o)
        : min_x(o.min_x), min_y(o.min_y), max_x(o.max_x), max_y(o.max_y) {}
};

struct UnkNavMeshCellBounds_b0252;
UnkNavMeshBounds_b0252 fn_71002aff5c(UnkNavMeshCellBounds_b0252* self);
struct UnkNavMesh_l27d180;
bool fn_710027d180(UnkNavMesh_l27d180* self, const u16* cell, const u8* side, bool forward, u32 flags);

// The cell with its whole count.
struct UnkCellSides_l2b00b4 {
    u16 id;
    u8 pad_0x2[0x6];
    u16* vertices;  // 0x8
    u32 count;      // 0x10

    u8 SideCount() const { return count; }
    u16 VertexId(u32 i) const { return count > i ? vertices[i] : 0xffff; }
};

// What the manager's probe fills (Result of its unit): the cell and side hit, the point and the side's normal.
struct UnkProbeHit_l2b00b4 {
    u16 cell;
    u8 side;
    CVector3D point;       // 0x4
    CVector3D field_0x10;
    CVector3D normal;      // 0x1c
    f32 field_0x28;
    f32 field_0x2c;

    UnkProbeHit_l2b00b4()
        : cell(0xffff), side(0xff), point{0.0f, 0.0f, 0.0f}, field_0x10{0.0f, 0.0f, 0.0f}, normal{0.0f, 0.0f, 0.0f},
          field_0x28(0.0f), field_0x2c(0.0f) {}
};
static_assert(sizeof(UnkProbeHit_l2b00b4) == 0x30, "UnkProbeHit_l2b00b4 layout");

// A probe's sweep: from a point along a direction.
struct UnkProbeRay_l2b00b4 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkProbeRay_l2b00b4(const CVector2D& from, f32 dir_x, f32 dir_y, f32 length) {
        const f32 to_x = dir_x * length + from.x;
        const f32 to_y = dir_y * length + from.y;
        start.x = from.x;
        start.y = from.y;
        end.x = to_x;
        end.y = to_y;
        const f32 dx = end.x - from.x;
        const f32 dy = end.y - from.y;
        delta.x = dx;
        delta.y = dy;
    }
};

static inline UnkNavMeshEdge* FindEdge_71002b00b4(UnkNavMeshCell* cell, const u8* index) {
    UnkNavMeshEdge* it = cell->edges;
    UnkNavMeshEdge* end = it + cell->edge_count;
    for (; it != end; ++it) {
        UnkNavMeshEdge& edge = *it;
        if (edge.index == *index)
            return &edge;
    }
    return &g_unk_71726a4ae8;
}

static inline UnkNavMeshManager* GetManager_71002b00b4() {
    if (!g_unk_71726a4510) {
        UnkNavMeshManager* manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return g_unk_71726a4510;
}

static inline bool IsNear_71002b00b4(f32 value, f32 target, f32 tolerance) {
    return value - tolerance <= target && value + tolerance >= target;
}

static inline bool Probe_71002b00b4(UnkNavMeshManager* manager, const UnkCellSides_l2b00b4* cell,
                                    const UnkProbeRay_l2b00b4& ray, UnkProbeHit_l2b00b4& hit, u32 flags) {
    return fn_7100ebfd4c(manager, reinterpret_cast<const UnkSweep2D*>(&ray), cell->id, reinterpret_cast<Result*>(&hit),
                         flags, 0.0f, -1.0f);
}

static inline f32 DistanceSq_71002b00b4(const CVector3D& a, const CVector3D& b) {
    const f32* from = &a.x;
    const f32* to = &b.x;
    f32 delta[3];
    for (u32 i = 0; i < 3; ++i)
        delta[i] = from[i] - to[i];
    return delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2];
}

// Keeps each test of the result where it stands in the original; what does it there is not known.
#define KEEP_TEST_71002b00b4() asm volatile(""); asm volatile(""); asm volatile("")

// CLEANUP(steering): barrier: keeps the tests of `narrow` between the probes
bool fn_71002b00b4(UnkNavMeshCell* cell, UnkNavMesh* mesh, u32 flags) {
    if (!mesh)
        return false;

    bool closed = true;
    for (u8 side = 0; side < cell->field_0x10; ++side) {
        if (!fn_71002afcd8(cell, FindEdge_71002b00b4(cell, &side), flags))
            continue;
        if (!fn_710027d180(reinterpret_cast<UnkNavMesh_l27d180*>(mesh), cell->Id(), &side, true, flags) ||
            !fn_710027d180(reinterpret_cast<UnkNavMesh_l27d180*>(mesh), cell->Id(), &side, false, flags)) {
            closed = false;
            break;
        }
    }

    u32 narrow = 0;
    if (closed) {
        const UnkNavMeshBounds_b0252 bounds = fn_71002aff5c(reinterpret_cast<UnkNavMeshCellBounds_b0252*>(cell));
        if (IsNear_71002b00b4(bounds.max_x - bounds.min_x, 100.0f, 5.0f) &&
            IsNear_71002b00b4(bounds.max_y - bounds.min_y, 100.0f, 5.0f))
            narrow = 1;
    }

    if (!narrow) {
        const UnkCellSides_l2b00b4* sides = reinterpret_cast<const UnkCellSides_l2b00b4*>(cell);
        CVector2D center = {0.0f, 0.0f};
        u32 count;
        for (u64 i = 0; i < (count = sides->SideCount()); ++i) {
            const CVector2D* vertex = reinterpret_cast<const CVector2D*>(CNavMesh_GetVertex(mesh, sides->VertexId(i)));
            center.x += vertex->x;
            center.y += vertex->y;
        }
        center.x /= count;
        center.y /= count;

        UnkNavMeshManager* manager = GetManager_71002b00b4();
        const UnkProbeRay_l2b00b4 ray(center, 1.0f, 0.0f, 106.0f);
        UnkProbeHit_l2b00b4 hit;
        if (Probe_71002b00b4(manager, sides, ray, hit, flags)) {
            const UnkProbeRay_l2b00b4 back_ray(center, -1.0f, 0.0f, 106.0f);
            UnkProbeHit_l2b00b4 back_hit;
            if (Probe_71002b00b4(manager, sides, back_ray, back_hit, flags))
                narrow = __builtin_fabsf(hit.point.x - back_hit.point.x) < 105.0f;
        }

        KEEP_TEST_71002b00b4();
        if (!(narrow & 1)) {
            const UnkProbeRay_l2b00b4 ray(center, 0.0f, 1.0f, 106.0f);
            UnkProbeHit_l2b00b4 hit;
            if (Probe_71002b00b4(manager, sides, ray, hit, flags)) {
                const UnkProbeRay_l2b00b4 back_ray(center, 0.0f, -1.0f, 106.0f);
                UnkProbeHit_l2b00b4 back_hit;
                if (Probe_71002b00b4(manager, sides, back_ray, back_hit, flags))
                    narrow = __builtin_fabsf(hit.point.y - back_hit.point.y) < 105.0f ? 1 : narrow;
            }
        }

        KEEP_TEST_71002b00b4();
        if (!(narrow & 1)) {
            const UnkProbeRay_l2b00b4 ray(center, 0.70710677f, 0.70710677f, 147.42136f);
            UnkProbeHit_l2b00b4 hit;
            if (Probe_71002b00b4(manager, sides, ray, hit, flags)) {
                CVector2D normal;
                fn_710007b430(&normal, &hit.normal);
                if (normal.x * -0.70710677f + normal.y * -0.70710677f > 0.72f) {
                    const UnkProbeRay_l2b00b4 back_ray(center, -0.70710677f, -0.70710677f, 147.42136f);
                    UnkProbeHit_l2b00b4 back_hit;
                    if (Probe_71002b00b4(manager, sides, back_ray, back_hit, flags)) {
                        CVector2D back_normal;
                        fn_710007b430(&back_normal, &back_hit.normal);
                        if (back_normal.x * 0.70710677f + back_normal.y * 0.70710677f > 0.72f)
                            narrow = DistanceSq_71002b00b4(hit.point, back_hit.point) < 21439.213f ? 1 : narrow;
                    }
                }
            }
        }

        KEEP_TEST_71002b00b4();
        if (!(narrow & 1)) {
            const UnkProbeRay_l2b00b4 ray(center, 0.70710677f, -0.70710677f, 147.42136f);
            UnkProbeHit_l2b00b4 hit;
            if (Probe_71002b00b4(manager, sides, ray, hit, flags)) {
                CVector2D normal;
                fn_710007b430(&normal, &hit.normal);
                if (normal.x * -0.70710677f + normal.y * 0.70710677f > 0.72f) {
                    const UnkProbeRay_l2b00b4 back_ray(center, -0.70710677f, 0.70710677f, 147.42136f);
                    UnkProbeHit_l2b00b4 back_hit;
                    if (Probe_71002b00b4(manager, sides, back_ray, back_hit, flags)) {
                        CVector2D back_normal;
                        fn_710007b430(&back_normal, &back_hit.normal);
                        if (back_normal.x * 0.70710677f + back_normal.y * -0.70710677f > 0.72f)
                            narrow = DistanceSq_71002b00b4(hit.point, back_hit.point) < 21439.213f ? 1 : narrow;
                    }
                }
            }
        }
    }
    return narrow != 0;
}
