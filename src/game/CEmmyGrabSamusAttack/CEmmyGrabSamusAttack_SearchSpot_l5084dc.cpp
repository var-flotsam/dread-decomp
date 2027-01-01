// build-flags: debug-info
// CEmmyGrabSamusAttack's unit (tools/tu_map.py unit 800): looks for a stretch of floor wide enough for two bodies side
// by side, below the spot's point: drops onto the navigation mesh, walks along its sides both ways to the nearest one
// that can be stood on, and places the two bodies there.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/RefCounted.h"
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CBreakableTileGroup.h"
#include "game/CCharacterMovement.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkGrabSpot.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkSweep2D.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU363.h"
#include "game/UnkTU365.h"
#include "game/UnkTU367.h"
#include "game/UnkTU372.h"
#include "game/UnkTU54.h"
#include "game/UnkTU811.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkNavQuery_ovb0014;
struct UnkComponent_7100286798;
struct UnkMove_b152;

f32 fn_71009e5114(UnkMove_b152* self);
bool fn_71005091d4(UnkNavQuery_ovb0014* query, UnkNavMeshCell* cell, const UnkNavMeshEdge* side);

// Whether a side can be stood on: what fn_71005091d4 asks with.
struct UnkNavQuery_l5093d4 {
    UnkComponent_7100286798* component;
    UnkNavMesh* mesh;
};

// Where a walk along the mesh ends: the cell and side, the point, and how far it got.
struct UnkNavPoint_l5093d4 {
    u16 cell;
    u8 side;
    CVector2D pos;
    f32 distance;
};

// Walks from a point of a side along the mesh while it can be stood on.
// The original's unit defines it, so the compiler knows it keeps no pointer to the cell; noescape says so here.
void fn_71005093d4(UnkNavPoint_l5093d4* out, UnkNavMesh* mesh, const u16* __attribute__((noescape)) cell, const u8* side,
                   f32 t, bool forward, const CVector2D* widths, UnkNavQuery_l5093d4 query);

namespace {

struct HitRef {
    base::RefCounted* ptr;

    HitRef() : ptr(nullptr) {}
    ~HitRef() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct SweepHit {
    HitRef object;
    HitRef field_0x8;
    s32 id;
    Vector3 point;
    Vector3 field_0x20;
    Vector3 normal;
    f32 fraction;  // 0x38
    u32 flags;
    u32 field_0x40;

    SweepHit()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), fraction(0.0f),
          flags(0), field_0x40(0) {}
};

struct SweepQuery {
    void** vtable;
    SweepHit hit;
    bool field_0x50;
    u32 field_0x54;
    Vector3 origin;
    u64 field_0x68;

    explicit SweepQuery(const Vector3& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~SweepQuery() { vtable = g_unk_7101a20ed8 + 2; }
};
static_assert(sizeof(SweepQuery) == 0x70, "SweepQuery layout");

// The body shape of a movement component.
struct BodyShape {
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
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual const Matrix44& GetMatrix();  // 0x70
    u8 pad_0x8[0x150];
    UnkShape* shape;  // 0x158
};

struct Movement {
    u8 pad_0x0[0x10c];
    Vector3 velocity;  // 0x10c
    u8 pad_0x118[0x3cc - 0x118];
    u32 mask;  // 0x3cc
};
static_assert(__builtin_offsetof(Movement, mask) == 0x3cc, "Movement layout");

struct Point2 {
    f32 x;
    f32 y;

    Point2(f32 x_, f32 y_) : x(x_), y(y_) {}
    Point2(const Point2& o) : x(o.x), y(o.y) {}
    explicit Point2(const Vector3& v) {
        fn_710007b430(reinterpret_cast<CVector2D*>(this), reinterpret_cast<const CVector3D*>(&v));
    }
    Point2 operator*(f32 s) const { return Point2(x * s, y * s); }
    Point2 operator+(const Point2& o) const { return Point2(x + o.x, y + o.y); }
    Point2 operator-(const Point2& o) const { return Point2(x - o.x, y - o.y); }
};

struct Sweep {
    Point2 start;
    Point2 end;
    Point2 delta;

    Sweep(const Point2& s, const Point2& e) : start(s), end(e), delta(e - s) {}
};

// What fn_7100ebfa7c finds: no cell (0xffff) and no side (0xff) until then.
struct MeshHit {
    u16 cell;
    u8 side;
    Vector3 point;
    Vector3 field_0x10;
    Vector3 field_0x1c;
    f32 fraction;
    f32 field_0x2c;

    MeshHit()
        : cell(0xffff), side(0xff), point(0.0f, 0.0f, 0.0f), field_0x10(0.0f, 0.0f, 0.0f), field_0x1c(0.0f, 0.0f, 0.0f),
          fraction(0.0f), field_0x2c(0.0f) {}
};
static_assert(sizeof(MeshHit) == 0x30, "MeshHit layout");

struct MeshCells {
    u8 pad_0x0[0x290];
    struct {
        u8 bytes[0x70];
    }* cells;  // 0x290
};

inline UnkNavMeshCell* CellAt(UnkNavMesh* mesh, u16 cell) {
    return reinterpret_cast<UnkNavMeshCell*>(&reinterpret_cast<MeshCells*>(mesh)->cells[cell]);
}

struct EdgeView {
    u8 pad_0x0[8];
    f32 length;  // 0x8
};

inline f32 LengthOf(const UnkNavMeshEdge* edge) {
    return reinterpret_cast<const EdgeView*>(edge)->length;
}

struct CellView {
    u8 pad_0x0[0x68];
    void* tile;  // 0x68
};

struct Body {
    Vector3 position;
    Vector3 direction;
};

struct Spot {
    bool found;
    Vector3 target;    // 0x4
    Vector3 position;  // 0x10
    Vector3 ground;    // 0x1c
    Vector3 edge;      // 0x28
    Body side_a;       // 0x34
    Body side_b;       // 0x4c
    u32 field_0x64;
    f32 field_0x68;
    f32 field_0x6c;
    Vector3 box_min;  // 0x70
    Vector3 box_max;  // 0x7c
    f32 front;        // 0x88
    f32 back;         // 0x8c
};
static_assert(sizeof(Spot) == 0x90, "Spot layout");

// Where a walk along the mesh first finds a side that can be stood on.
struct WalkResult {
    bool found = false;
    f32 fraction = 0.0f;
    Vector3 point = Vector3(0.0f, 0.0f, 0.0f);
    u16 cell;
    u8 side;
    f32 distance = 0.0f;
};

struct MeshPath : UnkNavPoint_l5093d4 {
    MeshPath(UnkNavMesh* mesh, const u16& cell, const u8& side, f32 fraction, bool forward, const CVector2D& widths,
             UnkNavQuery_l5093d4 query) {
        fn_71005093d4(this, mesh, &cell, &side, fraction, forward, &widths, query);
    }
    ~MeshPath() { fn_7100287954(reinterpret_cast<UnkMsg_b152*>(this)); }
};

inline Vector3 operator+(const Vector3& a, const Vector3& b) { return Vector3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline Vector3 operator-(const Vector3& a, const Vector3& b) { return Vector3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline Vector3 operator-(const Vector3& v) { return Vector3(-v.x, -v.y, -v.z); }
inline Vector3 operator*(const Vector3& v, f32 s) { return Vector3(v.x * s, v.y * s, v.z * s); }

inline UnkNavMeshManager* NavMeshManager() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

static inline f32 Rest_l5084dc(f32 v, f32 unit) { return v - (f32)(s32)(v / unit) * unit; }

inline bool Near(f32 a, f32 b, f32 tolerance) { return a - tolerance <= b && a + tolerance >= b; }

// The side's normal crossed with straight up.
inline f32 Upness(const UnkNavMeshEdge* side) { return side->field_0xc * 1.0f - side->field_0x10 * 0.0f; }

inline bool CanStand(UnkNavQuery_l5093d4* query, UnkNavMeshCell* cell, const UnkNavMeshEdge* side) {
    return fn_71005091d4(reinterpret_cast<UnkNavQuery_ovb0014*>(query), cell, side);
}

// The crossing flags for a tile kind: 5, 6 and 9 can be climbed.
inline u32 CrossingOfKind(u32 kind) {
    switch (kind) {
    case 5:
    case 6:
    case 9:
        return 4;
    default:
        return 0;
    }
}

// The flags the walk crosses from side to side with: what is on the other side of the edge decides.
inline u32 CrossingFlags(UnkNavMesh* mesh, const UnkNavMeshEdge* side) {
    u16 next = side->field_0x2;
    if (next != 0xffff && Upness(side) > 0.98f) {
        UnkNavMeshCell* other = &fn_710027a328(mesh, next);
        if (fn_71002b007c(other)) {
            if (UnkQueryObj* query = fn_71002b37d8(reinterpret_cast<CellView*>(other)->tile))
                return CrossingOfKind(fn_7100c9e960(query));
        }
    }
    return 4;
}

// Walks from side to side until one can be stood on, no further than `limit`.
// `rest` is what `fraction` leaves of the first side.
static inline bool FindSide(UnkNavMesh* mesh, u16 cell, const u8& side, f32 fraction, f32 rest, bool forward, f32 limit,
                            f32 width, u32 flags, UnkNavQuery_l5093d4 query, u16* found_cell, u8* found_side,
                            f32* found_distance) {
    if (cell == 0xffff || side == 0xff)
        return false;
    UnkNavMeshCell* at = CellAt(mesh, cell);
    const UnkNavMeshEdge* edge = fn_71002afbe4(at, &side);
    f32 distance = LengthOf(edge) * (forward ? rest : fraction);
    u8 current = side;
    bool found = CanStand(&query, at, edge);
    while (!found && distance < limit) {
        CVector2D widths = {width, width};
        if (fn_71002b005c(CellAt(mesh, cell)))
            widths = CVector2D{45.0f, 45.0f};
        u16 next_cell = 0xffff;
        u8 next_side = 0xff;
        if (!fn_710027c460(mesh, cell, current, forward, &widths, flags, next_cell, next_side))
            break;
        at = CellAt(mesh, next_cell);
        edge = fn_71002afbe4(at, &next_side);
        distance += LengthOf(edge);
        cell = next_cell;
        current = next_side;
        found = CanStand(&query, at, edge);
    }
    if (!found)
        return false;
    *found_cell = cell;
    *found_side = current;
    *found_distance = distance;
    return true;
}

// The same, noting the point where that side is entered.
inline void Walk(UnkNavMesh* mesh, u16 cell, const u8& side, f32 fraction, f32 rest, bool forward, f32 limit,
                 f32 width, u32 flags, UnkNavQuery_l5093d4 query, u16* at_cell, u8* at_side, UnkNavMeshSideSegment* segment,
                 WalkResult* result) {
    u16 found_cell;
    u8 found_side;
    f32 distance;
    if (FindSide(mesh, cell, side, fraction, rest, forward, limit, width, flags, query, &found_cell, &found_side,
                 &distance)) {
        *at_cell = found_cell;
        *at_side = found_side;
        result->fraction = forward ? 0.0f : 1.0f;
        result->cell = found_cell;
        result->side = found_side;
        result->distance = distance;
        fn_71002afea8(&fn_710027a328(mesh, *at_cell), at_side, segment);
        const CVector2D& point = forward ? segment->start : segment->end;
        result->point.x = point.x;
        result->point.y = point.y;
        result->point.z = 0.0f;
        result->found = true;
    }
}

}  // namespace

// CLEANUP(steering): noescape on fn_71005093d4's `cell`: the cell isn't read again after the call
// CLEANUP(steering): `while (!done)` of one round: the last store of at_cell sits only on the path that gives up
// CLEANUP(steering): empty barrier, the first of two after the walks: the block there stays one block
// CLEANUP(steering): empty barrier, the second of two after the walks: which later stores are paired
// CLEANUP(steering): empty barrier at the round's end: which later stores are paired
void fn_71005084dc(UnkActor* owner, UnkGrabSpot* grab_spot, UnkGrabSide* first_side, UnkGrabSide* second_side,
                   f32 first_height, f32 second_height, f32 before, f32 after, f32 gap, bool flag, f32 range,
                   const f32* extra) {
    Spot* spot = reinterpret_cast<Spot*>(grab_spot);
    Body* first = reinterpret_cast<Body*>(first_side);
    Body* second = reinterpret_cast<Body*>(second_side);
    UnkActor* target = fn_7100d7c990(owner);
    Movement* movement = reinterpret_cast<Movement*>(target->field_0x200);
    UnkActor* player = reinterpret_cast<UnkActor*>(fn_7100defcd4(g_unk_7101d47310));
    UnkMove_b152* body = static_cast<UnkMove_b152*>(player->field_0x208);
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    spot->position = spot->target;
    if (flag) {
        // Moves the point on along the target's velocity until its body touches something.
        Point2 delta = (Point2(movement->velocity) + Point2(0.0f, fn_71009e5114(body) * -0.5f)) * 0.2f;
        f32 length = sqrtf(delta.x * delta.x + delta.y * delta.y);
        if (length > 1.1920929e-07f) {
            f32 inverse = 1.0f / length;
            SweepQuery query(Vector3(target->field_0x44, target->field_0x54, target->field_0x64));
            f32 x = inverse * delta.x;
            f32 y = inverse * delta.y;
            BodyShape* shape = reinterpret_cast<BodyShape*>(fn_7100976588(reinterpret_cast<UnkFlagged*>(movement)));
            const Matrix44& at = shape->GetMatrix();
            Vector3 place(at.m[3], at.m[7], at.m[11]);
            place.x -= x * 5.0f;
            place.y -= y * 5.0f;
            UnkMatrix44_7100078c9c from = BuildTranslationMatrixFromVec3(place);
            if (SweepShapeAgainstCollisionTree(tree, movement->mask, shape->shape,
                                               reinterpret_cast<const UnkMtx44*>(&from),
                                               reinterpret_cast<const Vec2*>(&delta), &query, false)) {
                spot->position =
                    Vector3(query.hit.fraction * delta.x, query.hit.fraction * delta.y, spot->position.z) + spot->position;
            }
        }
    }

    UnkNavMesh* mesh = NavMeshManager()->navmesh;
    f32 width = 60.0f;
    {
        const Point2 point(spot->position);
        u16 index = CNavMesh_FindCellIndexAtPoint(mesh, reinterpret_cast<const CVector2D*>(&point), 1);
        if (index != 0xffff) {
            UnkNavMeshCell* cell = &fn_710027a328(mesh, index);
            if (fn_71002b005c(cell) || fn_71002b007c(cell))
                width = 42.0f;
        }
    }

    Point2 start(spot->position.x, spot->position.y);
    Sweep down(start, Point2(start.x, start.y - 10000.0f));
    MeshHit hit;
    if (!fn_7100ebfa7c(NavMeshManager(), reinterpret_cast<const UnkSweep2D*>(&down), reinterpret_cast<Result*>(&hit), width,
                       0, -1.0f))
        return;

    spot->ground = hit.point;
    UnkNavMeshCell* cell = &fn_710027a328(mesh, hit.cell);
    const UnkNavMeshEdge* edge;
    {
        u8 side = hit.side;
        edge = fn_71002afbe4(cell, &side);
    }
    UnkNavMeshSideSegment segment;
    segment.start.x = 0.0f;
    segment.start.y = 0.0f;
    segment.end.x = 0.0f;
    segment.end.y = 0.0f;
    segment.field_0x10 = -1.0f;
    {
        u8 side = hit.side;
        fn_71002afea8(cell, &side, &segment);
    }
    u16 at_cell;
    u8 at_side;
    f32 fraction;
    {
        const Point2 ground(spot->ground);
        const Point2 from(ground.x - segment.start.x, ground.y - segment.start.y);
        fraction = (from.x * edge->field_0xc + from.y * edge->field_0x10) / LengthOf(edge);
        at_cell = hit.cell;
        at_side = hit.side;
    }
    spot->edge = spot->ground;

    f32 facing = owner->field_0x44 - target->field_0x44 >= 0.0f ? -1.0f : 1.0f;
    Vector3 direction(facing, 0.0f, 0.0f);
    if (extra)
        direction = Vector3(*extra, 0.0f, 0.0f);
    spot->side_a.direction = -direction;
    spot->side_b.direction = direction;
    f32 along;
    {
        const Point2 flat(direction);
        along = flat.x * edge->field_0xc + flat.y * edge->field_0x10;
    }
    bool forward = along >= 0.0f;
    ReflectedObject* object = static_cast<ReflectedObject*>(owner->field_0x240);
    if (!object || !fn_710009d50c(object->refl_GetDynamicClass(), fn_710053b934()))
        return;
    if (extra && !Near(*extra, facing, 0.001f))
        forward = !forward;

    UnkComponent_7100286798* component = reinterpret_cast<UnkComponent_7100286798*>(object);
    UnkNavQuery_l5093d4 can_stand = {component, mesh};
    f32 widest = first_height > second_height ? first_height : second_height;
    if (!CanStand(&can_stand, cell, edge)) {
        u32 flags = CrossingFlags(mesh, edge);
        WalkResult ahead;
        WalkResult behind;
        const f32 rest = 1.0f - fraction;
        bool done = false;
        while (!done) {
            for (s32 way = 0; way < 2; ++way) {
                const u16 hit_cell = hit.cell;
                const u8 hit_side = hit.side;
                Walk(mesh, hit_cell, hit_side, fraction, rest, way == 0 ? forward : !forward, range, widest, flags,
                     UnkNavQuery_l5093d4{component, mesh}, &at_cell, &at_side, &segment, &(way == 0 ? ahead : behind));
            }
            // Keeps the block after the second walk one block.
            asm("");
            // With the one at the round's end, decides which later stores are paired.
            asm("");
            const bool use_behind = !ahead.found || (behind.found && behind.distance < ahead.distance);
            if (use_behind) {
                if (!ahead.found && !behind.found)
                    break;
                ahead = behind;
            }
            at_side = ahead.side;
            at_cell = ahead.cell;
            spot->edge = ahead.point;
            fraction = ahead.fraction;
            // Decides, with the one above, which later stores are paired.
            asm("");
            done = true;
        }
        if (!ahead.found)
            return;
    }

    f32 needed = before + after;
    MeshPath ahead(mesh, at_cell, at_side, fraction, along >= 0.0f, CVector2D{widest, widest},
                   UnkNavQuery_l5093d4{component, mesh});
    MeshPath behind(mesh, at_cell, at_side, fraction, !(along >= 0.0f), CVector2D{widest, widest},
                    UnkNavQuery_l5093d4{component, mesh});
    first->position = Vector3(spot->edge.x + 0.0f, spot->edge.y + first_height, spot->edge.z + 0.0f);
    if (ahead.distance + behind.distance + 0.001f >= needed) {
        if (ahead.distance < before) {
            const f32 short_of = before - ahead.distance;
            first->position = first->position - direction * short_of;
        } else if (behind.distance < after) {
            first->position = direction * (after - behind.distance) + first->position;
        }
        second->position = Vector3(spot->edge.x + 0.0f, spot->edge.y + second_height, spot->edge.z + 0.0f);
        const f32 behind_by = direction.x * gap;
        second->position.x = first->position.x - behind_by;
        f32 sign = (f32)((direction.x > 0.0f) - (direction.x < 0.0f));
        const f32 side_a_off = (spot->side_a.position.x - spot->edge.x) * sign;
        f32 front = ahead.distance - side_a_off - 50.0f;
        const f32 side_b_off = (spot->side_b.position.x - spot->edge.x) * sign;
        f32 back = behind.distance + side_b_off - 100.0f;
        f32 over = Rest_l5084dc(back, 100.0f);
        f32 under = 100.0f - over;
        f32 step = over;
        f32 way = -sign;
        if (under < over && under <= front) {
            step = under;
            way = sign;
        }
        f32 shift = step * way;
        spot->side_b.position.x += shift;
        spot->side_a.position.x += shift;
        spot->back = back + shift * sign;
        spot->front = front - shift * sign;
        const f32 box_x = spot->side_a.position.x;
        Vector3 low(box_x + sign * 50.0f, spot->edge.y, 0.0f);
        Vector3 high(box_x - sign * 350.0f, spot->edge.y + 300.0f, 0.0f);
        if (high.x < low.x) {
            const f32 x = low.x;
            low.x = high.x;
            high.x = x;
        }
        spot->box_min = low;
        spot->box_max = high;
        spot->found = true;
    }
}
