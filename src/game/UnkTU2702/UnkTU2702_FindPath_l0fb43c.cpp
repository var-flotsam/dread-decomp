// Unit 2702 (hint CAIComponent): finds the path along the navigation mesh for a path request: probes the mesh
// below the owner, searches it both ways from the side found and adds each side walked to the path. Returns
// whether there was a side to walk. Names and layouts are placeholders.
#include <math.h>

#include <new>

#include "base/FixedVector.h"
#include "base/UnkDestructors.h"
#include "base/UnkIdKindKey.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "game/UnkGameManager.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU365.h"
#include "game/UnkTU367.h"
#include "game/UnkTU55.h"
#include "game/logic/collision/CCircleShape2D.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkPath_b0151;
struct UnkElem;
struct Result;
void fn_710035ded8(UnkPath_b0151* self, UnkSegment2D* seg, UnkElem* elem);
void fn_710035e2c0(UnkPath_b0151* self, UnkSegment2D* seg, UnkElem* elem);

struct UnkPathPair_l0fb43c {
    u64 first;
    u64 second;
};

struct UnkPathRequest_l0fab58 {
    base::global::CStrId name;
    f32 field_0x8;
    f32 forward_limit;   // 0xc
    f32 backward_limit;  // 0x10
    bool field_0x14;
    u32 layer;                 // 0x18
    base::math::Matrix44 xform;  // 0x1c, with its angles and scale
    u8 pad_0x5c[0x1c];
    f32 speed;                   // 0x78
    CVector2D widths;            // 0x7c
    u32 sides;                   // 0x84
    f32 field_0x88;
    f32 field_0x8c;
    f32 field_0x90;
    bool field_0x94;
    bool field_0x95;
    f32 field_0x98;
    u8 field_0x9c;
    void* link;   // 0xa0
    void* group;  // 0xa8
    u8 field_0xb0;
    u32 field_0xb4;
    UnkPathPair_l0fb43c field_0xb8;
    u32 field_0xc8;
    u32 field_0xcc;
};
static_assert(__builtin_offsetof(UnkPathRequest_l0fab58, widths) == 0x7c, "layout");
static_assert(__builtin_offsetof(UnkPathRequest_l0fab58, link) == 0xa0, "layout");
static_assert(__builtin_offsetof(UnkPathRequest_l0fab58, field_0xcc) == 0xcc, "layout");

// A list of the mesh's cells.
using UnkCellList_l0fb43c = base::FixedVector<u16, 0x800>;

// Adds the cells of `other` at the end of `list`.
static inline void AppendCells(UnkCellList_l0fb43c& list, UnkCellList_l0fb43c& other) {
    if (u32 added = other.count) {
        const u16* from = other.items();
        u16* to = list.items();
        u32 n = list.count;
        for (u32 i = 0; i < added; ++i)
            to[n++] = from[i];
        list.count = n;
    }
}

// The path: a polygon of the points walked, the sides they are on, and the cells passed.
struct UnkPathState_l0fab58 {
    void* vertices;
    u32 count;  // 0x8
    u8 pad_0xc[0x20];
    u8 closed;  // 0x2c
    u8 pad_0x2d[0x6b];
    UnkCellList_l0fb43c passed;  // 0x98
    UnkNavMesh* navmesh;         // 0x10a0

    // The points that start no edge: the last one, unless the path is closed.
    u32 Open() const {
        bool open = closed == 0;
        return (count != 0) & open;
    }
    bool HasNoEdge() const { return count == Open(); }
};
static_assert(__builtin_offsetof(UnkPathState_l0fab58, navmesh) == 0x10a0, "layout");

// What fn_7100ebff90 answers for one direction.
enum UnkPathEnd_l0fb43c : u32 {
    kPathCloses = 5,  // came back to where it started
    kPathNone = 15,
};

// A walk along the mesh's sides from one of them, in one direction.
struct UnkPathSearch_l0fb43c {
    u16 cell;
    u8 side;
    const CVector2D* from;  // 0x8
    const CVector3D* up;    // 0x10
    bool forward;           // 0x18
    bool field_0x19;
    f32 limit;           // 0x1c
    u32 layer;           // 0x20
    CVector2D* point;    // 0x28, where it ended
    f32 field_0x30;
    void* link;                  // 0x38
    CVector2D widths;            // 0x40
    f32 field_0x48;
    bool field_0x4c;
    f32 field_0x50;
    f32 field_0x54;
    u8 field_0x58;
    u32 field_0x5c;
    UnkPathPair_l0fb43c field_0x60;
    u8 field_0x70;
    u32 mask;   // 0x74
    u32 sides;  // 0x78
    void* group;  // 0x80
    u32 field_0x88;
    u32 field_0x8c;
    u16* end_cell;                // 0x90
    u8* end_side;                 // 0x98
    UnkCellList_l0fb43c* passed;  // 0xa0

    UnkPathSearch_l0fb43c(u16 cell_, u8 side_, const CVector2D& from_, const CVector3D& up_, bool forward_, f32 limit_,
                          u32 layer_, CVector2D* point_)
        : cell(cell_), side(side_), from(&from_), up(&up_), forward(forward_), field_0x19(false), limit(limit_),
          layer(layer_), point(point_), field_0x30(-1.0f), link(nullptr), widths{0.0f, 0.0f}, field_0x48(0.0f), field_0x4c(false),
          field_0x50(0.0f), field_0x54(-1.0f), field_0x58(1), field_0x5c(0), field_0x60(), field_0x70(1), mask(0),
          sides(0), group(nullptr), field_0x88(0), field_0x8c(0), end_cell(nullptr), end_side(nullptr),
          passed(nullptr) {}

    void SetLink(void* link_, UnkCellList_l0fb43c* passed_) {
        passed = passed_;
        link = link_;
    }
};
static_assert(sizeof(UnkPathSearch_l0fb43c) == 0xa8, "UnkPathSearch_l0fb43c layout");
u32 fn_7100ebff90(UnkNavMeshManager* self, const UnkPathSearch_l0fb43c* search);

// ---- The probe that finds the side to start from ----

struct UnkProbeSegment_l0fb43c {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkProbeSegment_l0fb43c(const CVector2D& s, const CVector2D& e) : start{s.x, s.y}, end{e.x, e.y}, delta(e - s) {}

    void Set(const CVector2D& s, const CVector2D& e) {
        end = {e.x, e.y};
        start = {s.x, s.y};
        delta = e - s;
    }
};

struct UnkProbeResult_l0fb43c {
    u16 cell;
    u8 side;
    CVector2D points[5];
    f32 distance;

    UnkProbeResult_l0fb43c()
        : cell(0xffff), side(0xff),
          points{{0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 0.0f}}, distance(0.0f) {}
};

static inline UnkNavMeshManager* NavMeshManager() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

static inline bool Probe(UnkNavMeshManager* manager, const UnkProbeSegment_l0fb43c& segment,
                         UnkProbeResult_l0fb43c& result, f32 radius, u32 layer) {
    return fn_7100ebfa7c(manager, reinterpret_cast<const UnkSweep2D*>(&segment), reinterpret_cast<Result*>(&result),
                         radius, layer, -1.0f);
}

// ---- The sweep that finds the ground when the probe does not ----

// A reference to a counted object, released when the count drops to zero.
struct UnkHitRef_l0fb43c {
    base::RefCounted* ptr;

    UnkHitRef_l0fb43c() : ptr(nullptr) {}
    ~UnkHitRef_l0fb43c() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkCollisionHit_l0fb43c {
    UnkHitRef_l0fb43c object;
    UnkHitRef_l0fb43c field_0x8;
    s32 id;
    CVector3D point;  // 0x14
    CVector3D field_0x20;
    CVector3D normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkCollisionHit_l0fb43c()
        : id(-1), point{0.0f, 0.0f, 0.0f}, field_0x20{0.0f, 0.0f, 0.0f}, normal{0.0f, 0.0f, 0.0f}, field_0x38(0),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkCollisionHit_l0fb43c) == 0x48, "UnkCollisionHit_l0fb43c layout");

// The query's callback object: the closest hit so far and the sweep's origin.
struct UnkHitQuery_l0fb43c {
    void** vtable;
    UnkCollisionHit_l0fb43c hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;  // 0x58
    u64 field_0x68;

    explicit UnkHitQuery_l0fb43c(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkHitQuery_l0fb43c() { vtable = g_unk_7101a20ed8 + 2; }
};

// A transform that only translates.
struct UnkTranslation_l0fb43c {
    f32 m[16];

    explicit UnkTranslation_l0fb43c(const CVector3D& t) {
        for (int i = 0; i < 16; ++i)
            m[i] = 0.0f;
        m[15] = 1.0f;
        m[10] = 1.0f;
        m[5] = 1.0f;
        m[0] = 1.0f;
        f32 x = t.x, y = t.y, z = t.z;
        m[3] = x;
        m[7] = y;
        m[11] = z;
    }
};

// A circle collision shape built and destroyed in place.
struct UnkCircleShape_l0fb43c {
    u8 data[0xb0];

    UnkCircleShape_l0fb43c() { fn_7100d61664(this); }
    ~UnkCircleShape_l0fb43c() { fn_7100d61750(reinterpret_cast<UnkLavaDropsShape_A2_b71*>(this)); }
    void SetRadius(f32 radius) { fn_7100d618f8(reinterpret_cast<UnkSphereShape_ovb0135*>(this), radius); }
};

// ---- The sides walked, added to the path ----

// A side's two ends, without its length yet.
struct UnkPathSegment_l0fb43c : UnkNavMeshSideSegment {
    UnkPathSegment_l0fb43c() {
        start = {0.0f, 0.0f};
        end = {0.0f, 0.0f};
        field_0x10 = -1.0f;
    }
    UnkPathSegment_l0fb43c(const CVector2D& s, const CVector2D& e) {
        new (reinterpret_cast<UnkSegment2D*>(this)) UnkSegment2D(s, e);
    }

    // Whether both ends are the same point.
    bool IsPoint() const { return Near(start.x, end.x) && Near(start.y, end.y); }
    static bool Near(f32 a, f32 b) { return a - 0.001f <= b && a + 0.001f >= b; }
};
static_assert(sizeof(UnkPathSegment_l0fb43c) == 0x14, "UnkPathSegment_l0fb43c layout");

// Copies the vector word by word, as base::math::Vector3's assignment does.
static inline void Copy(CVector2D& to, const CVector2D& from) {
    reinterpret_cast<a_u32&>(to.x) = reinterpret_cast<const a_u32&>(from.x);
    reinterpret_cast<a_u32&>(to.y) = reinterpret_cast<const a_u32&>(from.y);
}

static inline void AppendSide(UnkNavMesh* mesh, UnkPathState_l0fab58* path, u16 cell, u8 side) {
    UnkPathSegment_l0fb43c segment;
    if (fn_71002afea8(fn_710027a328(mesh, cell), &side, &segment)) {
        UnkIdKindKey key(cell, side);
        fn_710035ded8(reinterpret_cast<UnkPath_b0151*>(path), reinterpret_cast<UnkSegment2D*>(&segment),
                      reinterpret_cast<UnkElem*>(&key));
    }
}

// The last side of a path that closes.
static inline void CloseWithSide(UnkNavMesh* mesh, UnkPathState_l0fab58* path, u16 cell, u8 side) {
    UnkPathSegment_l0fb43c segment;
    if (fn_71002afea8(fn_710027a328(mesh, cell), &side, &segment)) {
        UnkIdKindKey key(cell, side);
        fn_710035e2c0(reinterpret_cast<UnkPath_b0151*>(path), reinterpret_cast<UnkSegment2D*>(&segment),
                      reinterpret_cast<UnkElem*>(&key));
    }
}

// The first side of a path, from `point` on.
static inline void AppendFrom(UnkNavMesh* mesh, UnkPathState_l0fab58* path, u16 cell, u8 side, const CVector2D& point) {
    UnkPathSegment_l0fb43c segment;
    if (fn_71002afea8(fn_710027a328(mesh, cell), &side, &segment)) {
        Copy(segment.start, point);
        segment.field_0x10 = -1.0f;
        if (!segment.IsPoint()) {
            UnkIdKindKey key(cell, side);
            fn_710035ded8(reinterpret_cast<UnkPath_b0151*>(path), reinterpret_cast<UnkSegment2D*>(&segment),
                          reinterpret_cast<UnkElem*>(&key));
        }
    }
}

// The last side of a path, up to `point`.
static inline void AppendTo(UnkNavMesh* mesh, UnkPathState_l0fab58* path, u16 cell, u8 side, const CVector2D& point) {
    UnkPathSegment_l0fb43c segment;
    if (fn_71002afea8(fn_710027a328(mesh, cell), &side, &segment)) {
        Copy(segment.end, point);
        segment.field_0x10 = -1.0f;
        if (!segment.IsPoint() || path->HasNoEdge()) {
            UnkIdKindKey key(cell, side);
            fn_710035ded8(reinterpret_cast<UnkPath_b0151*>(path), reinterpret_cast<UnkSegment2D*>(&segment),
                          reinterpret_cast<UnkElem*>(&key));
        }
    }
}

// A 3D vector's x and y, as a temporary.
struct UnkPathPoint_l0fb43c : CVector2D {
    explicit UnkPathPoint_l0fb43c(const CVector3D& v) { fn_710007b430(this, &v); }
};

static inline CVector3D Position(const base::math::Matrix44& m) { return CVector3D{m.m[3], m.m[7], m.m[11]}; }

static inline CVector3D Up(const base::math::Matrix44& m) { return CVector3D{m.m[1], m.m[5], m.m[9]}; }

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_71010fb43c(UnkPathRequest_l0fab58* request, UnkPathState_l0fab58* path, u32* forward_end, u32* backward_end,
                   bool* in_air) {
    *forward_end = kPathNone;
    *backward_end = kPathNone;
    UnkNavMeshManager* manager = NavMeshManager();
    UnkNavMesh* mesh = manager->navmesh;
    if (!mesh)
        return false;
    path->navmesh = mesh;

    UnkPathPoint_l0fb43c pos(Position(request->xform));
    UnkPathPoint_l0fb43c down(-Up(fn_710002614c(&request->xform)));
    Normalize(down);

    UnkProbeSegment_l0fb43c segment(pos, down * (request->speed + 10.0f) + pos);
    const CVector2D& widths = request->widths;
    f32 radius = widths.x * 0.5f;
    UnkProbeResult_l0fb43c result;
    if (!Probe(manager, segment, result, radius, request->layer)) {
        if (radius > 0.0f) {
            UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
            UnkCircleShape_l0fb43c shape;
            shape.SetRadius(radius);
            CVector2D from = pos - down * radius;
            CVector2D to = pos + down * (request->speed + 10.0f);
            CVector2D delta = to - from;
            UnkTranslation_l0fb43c xf(CVector3D{pos.x, pos.y, 0.0f});
            UnkHitQuery_l0fb43c query(CVector3D{pos.x, pos.y, 0.0f});
            if (SweepShapeAgainstCollisionTree(tree, 0x80409, reinterpret_cast<UnkShape*>(&shape),
                                               reinterpret_cast<const UnkMtx44*>(&xf),
                                               reinterpret_cast<const Vec2*>(&delta), &query, false)) {
                CVector3D to_ground = query.hit.point - CVector3D{pos.x, pos.y, 0.0f};
                fn_710007b444(&down, reinterpret_cast<const UnkVec3*>(&to_ground));
                Normalize(down);
            } else {
                *in_air = true;
            }
        }
        segment.Set(pos, down * 5000.0f + pos);
        if (!Probe(manager, segment, result, radius, request->layer))
            return false;
    }

    u32 mask = fn_71002b009c(fn_710027a328(mesh, result.cell)) & request->sides;
    CVector2D forward_point;
    Copy(forward_point, pos);
    CVector2D backward_point;
    Copy(backward_point, pos);
    u16 forward_cell = result.cell;
    u16 backward_cell = result.cell;
    u8 forward_side = result.side;
    u8 backward_side = result.side;
    UnkCellList_l0fb43c passed;
    CVector3D up = Up(fn_710002614c(&request->xform));

    UnkPathSearch_l0fb43c forward(result.cell, result.side,
                                  UnkPathPoint_l0fb43c(reinterpret_cast<const CVector3D&>(result.points[0])), up, true,
                                  request->forward_limit, request->layer, &forward_point);
    forward.end_cell = &forward_cell;
    forward.end_side = &forward_side;
    forward.field_0x30 = request->field_0x8;
    forward.SetLink(request->link, &passed);
    Copy(forward.widths, request->widths);
    forward.field_0x48 = request->field_0x88;
    forward.field_0x4c = request->field_0x94;
    forward.field_0x50 = request->field_0x90;
    forward.field_0x54 = request->field_0x98;
    forward.field_0x58 = request->field_0xb0;
    forward.field_0x5c = request->field_0xb4;
    forward.field_0x70 = request->field_0x9c;
    forward.mask = mask;
    forward.sides = request->sides;
    forward.group = request->group;
    forward.field_0x19 = request->field_0x14;
    forward.field_0x60 = request->field_0xb8;
    forward.field_0x88 = request->field_0xc8;
    forward.field_0x8c = request->field_0xcc;
    *forward_end = fn_7100ebff90(manager, &forward);

    UnkPathSearch_l0fb43c backward(result.cell, result.side,
                                   UnkPathPoint_l0fb43c(reinterpret_cast<const CVector3D&>(result.points[0])), up,
                                   false, request->backward_limit, request->layer, &backward_point);
    if (*forward_end != kPathCloses) {
        backward.end_cell = &backward_cell;
        backward.end_side = &backward_side;
        backward.field_0x30 = request->field_0x8;
        backward.SetLink(request->link, &passed);
        Copy(backward.widths, request->widths);
        backward.field_0x48 = request->field_0x8c;
        backward.field_0x4c = request->field_0x95;
        backward.field_0x50 = request->field_0x90;
        backward.field_0x54 = request->field_0x98;
        backward.field_0x58 = request->field_0xb0;
        backward.field_0x5c = request->field_0xb4;
        backward.field_0x70 = request->field_0x9c;
        backward.mask = mask;
        backward.sides = request->sides;
        backward.group = request->group;
        backward.field_0x19 = request->field_0x14;
        backward.field_0x60 = request->field_0xb8;
        backward.field_0x88 = request->field_0xc8;
        backward.field_0x8c = request->field_0xcc;
        *backward_end = fn_7100ebff90(manager, &backward);
    }

    if (*forward_end == kPathCloses) {
        // All the way round: every side from the one after the start back to it.
        u16 cell = 0xffff;
        u8 side = 0xff;
        fn_710027c460(mesh, forward_cell, forward_side, true, &widths, request->layer, &cell, &side);
        while (cell != forward_cell || side != forward_side) {
            AppendSide(mesh, path, cell, side);
            fn_710027c460(mesh, cell, side, true, &widths, request->layer, &cell, &side);
        }
        CloseWithSide(mesh, path, cell, side);
    } else if (*forward_end == kPathNone || *backward_end == kPathNone) {
        UnkPathSegment_l0fb43c point(pos, pos);
        UnkIdKindKey key(result.cell, result.side);
        fn_710035ded8(reinterpret_cast<UnkPath_b0151*>(path), reinterpret_cast<UnkSegment2D*>(&point),
                      reinterpret_cast<UnkElem*>(&key));
        return true;
    } else if (forward_cell == backward_cell && forward_side == backward_side) {
        UnkPathSegment_l0fb43c whole(backward_point, forward_point);
        UnkIdKindKey key(forward_cell, forward_side);
        fn_710035ded8(reinterpret_cast<UnkPath_b0151*>(path), reinterpret_cast<UnkSegment2D*>(&whole),
                      reinterpret_cast<UnkElem*>(&key));
    } else {
        // From the backward end to the forward one.
        u16 cell = backward_cell;
        u8 side = backward_side;
        u16 next_cell = 0xffff;
        u8 next_side = 0xff;
        AppendFrom(mesh, path, cell, side, *backward.point);
        fn_710027c460(mesh, cell, side, true, &widths, request->layer, &next_cell, &next_side);
        cell = next_cell;
        side = next_side;
        while (cell != forward_cell || side != forward_side) {
            next_cell = 0xffff;
            next_side = 0xff;
            AppendSide(mesh, path, cell, side);
            fn_710027c460(mesh, cell, side, true, &widths, request->layer, &next_cell, &next_side);
            cell = next_cell;
            side = next_side;
        }
        AppendTo(mesh, path, cell, side, *forward.point);
    }
    AppendCells(path->passed, passed);
    return true;
}
