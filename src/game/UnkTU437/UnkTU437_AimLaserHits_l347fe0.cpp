// UnkTU437 (the CAimComponent unit): finds what the aim laser points at: the target the thin ray hits first when
// asked for it, or else the last one the beam (as wide as the aim frame) sweeps over that is inside the beam or
// hit by one of its edges. Records the target, its name and centre and where the aim meets it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"
#include "base/UnkCountedArray.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkScaleTolerance.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityMultiLockon.h"
#include "game/CGunComponent.h"
#include "game/UnkAssignedSlot.h"
#include "game/UnkGameManager.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkSegmentShape.h"
#include "game/UnkTU2509.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2517.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU365.h"
#include "game/UnkTU437.h"
#include "game/UnkTU54.h"
#include "game/UnkTU55.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "game/logic/collision/CCollider.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "game/logic/collision/UnkShapeQuery_d56604.h"
#include "reflected/CCharClassIgnoreAimLaserTrack.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::CClass;

extern void* g_unk_7101a23df8[];
extern void* g_unk_7101a23e20[];

struct UnkAimTurn_ovb0198g;
struct UnkAimTarget_ovb0198f;
struct UnkLayered_58e24;
struct UnkBox_58e24;
bool fn_710033fe10(UnkAimTarget_ovb0198f* target);
bool fn_7100d58e24(UnkLayered_58e24* obj, const UnkBox_58e24* box, void* arg, u32 flags);

struct UnkAimEntity_l347fe0 {
    u8 pad_0x0[0x240];
    void* field_0x240;
};

struct UnkAimBody_l347fe0 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x28];
    UnkAimEntity_l347fe0* entity;  // 0x30
};

// The collider a hit is on.
struct UnkAimCollider_l347fe0 {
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
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void UpdateBounds();  // vf_0x98
    u8 pad_0x8[0x8];
    UnkAimBody_l347fe0* body;  // 0x10
    u8 pad_0x18[0x8];
    base::global::CStrId name;  // 0x20
    u8 pad_0x28[0x18];
    CVector2D min;  // 0x40
    CVector2D max;
    u8 pad_0x50[0x10];
    bool dirty;  // 0x60
    u8 pad_0x61[0xf7];
    UnkShape_7100d56604* shape;  // 0x158

    Vector3 GetCenter() {
        if (dirty)
            UpdateBounds();
        return Vector3((min.x + max.x) * 0.5f, (min.y + max.y) * 0.5f, 0.0f);
    }
};
static_assert(__builtin_offsetof(UnkAimCollider_l347fe0, shape) == 0x158, "layout");

struct UnkColliderHandle_l347fe0 : base::RefCounted {
    UnkAimCollider_l347fe0* target;  // 0x10
};

// A counted reference; assignment goes through the shared out-of-line slot assignment.
template <class T>
struct UnkAimRef_l347fe0 {
    T* ptr;

    UnkAimRef_l347fe0() : ptr(nullptr) {}
    UnkAimRef_l347fe0(const UnkAimRef_l347fe0& other) : ptr(nullptr) { Set(other.ptr); }
    ~UnkAimRef_l347fe0() {
        if (T* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
    UnkAimRef_l347fe0& operator=(const UnkAimRef_l347fe0& other) {
        fn_71002a5d1c(reinterpret_cast<UnkAssignedSlot*>(this), reinterpret_cast<const UnkAssignedSlot*>(&other));
        return *this;
    }
    void Set(T* p) {
        if (ptr != p) {
            if (p)
                ++p->ref_count;
            if (T* old = ptr) {
                if (--old->ref_count == 0)
                    old->Delete();
            }
            ptr = p;
        }
    }
    void Reset() {
        if (T* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
            ptr = nullptr;
        }
    }
};

// A collision hit (game/CollisionHit.h) that owns its references.
struct UnkAimHit_l347fe0 {
    UnkAimRef_l347fe0<UnkColliderHandle_l347fe0> object;
    UnkAimRef_l347fe0<base::RefCounted> field_0x8;
    s32 id;
    Vector3 point;
    Vector3 field_0x20;
    Vector3 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkAimHit_l347fe0()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
    UnkAimHit_l347fe0(const UnkAimHit_l347fe0& o)
        : object(o.object), field_0x8(o.field_0x8), id(o.id), point(o.point), field_0x20(o.field_0x20),
          normal(o.normal), field_0x38(o.field_0x38), flags(o.flags), field_0x40(o.field_0x40) {}
    UnkAimHit_l347fe0& operator=(const UnkAimHit_l347fe0& o) {
        object = o.object;
        field_0x8 = o.field_0x8;
        id = o.id;
        point = o.point;
        field_0x20 = o.field_0x20;
        normal = o.normal;
        field_0x38 = o.field_0x38;
        flags = o.flags;
        field_0x40 = o.field_0x40;
        return *this;
    }
};
static_assert(sizeof(UnkAimHit_l347fe0) == 0x48, "hit layout");

// The collider that was hit, null once it is gone.
static inline UnkAimCollider_l347fe0* ColliderOf(const UnkAimHit_l347fe0& hit) {
    return hit.object.ptr ? hit.object.ptr->target : nullptr;
}

// The track classes whose owners the laser passes.
using UnkAimIgnored_l347fe0 = base::UnkCountedArray<const CClass*, 1>;

// What a query starts from and which hits it leaves out.
struct UnkAimQueryFrom_l347fe0 {
    Vector3 origin;
    const UnkAimIgnored_l347fe0* ignored;

    UnkAimQueryFrom_l347fe0() {}
    UnkAimQueryFrom_l347fe0(Vector3 origin_, const UnkAimIgnored_l347fe0* ignored_)
        : origin(origin_), ignored(ignored_) {}
};

// The callback object of a segment query: the closest hit.
struct UnkAimQuery_l347fe0 {
    void** vtable;
    UnkAimHit_l347fe0 hit;
    bool found;                    // 0x50
    UnkAimQueryFrom_l347fe0 from;  // 0x58

    explicit UnkAimQuery_l347fe0(Vector3 origin, const UnkAimIgnored_l347fe0* ignored = nullptr) {
        vtable = g_unk_7101a20fa8 + 2;
        found = false;
        from = UnkAimQueryFrom_l347fe0(origin, ignored);
    }
    ~UnkAimQuery_l347fe0() { vtable = g_unk_7101a20ed8 + 2; }
};

// The same, leaving out the owners of the ignored classes.
struct UnkAimFilteredQuery_l347fe0 : UnkAimQuery_l347fe0 {
    bool field_0x70;
    UnkAimQueryFrom_l347fe0 filter_from;  // 0x78

    UnkAimFilteredQuery_l347fe0(Vector3 origin, const UnkAimIgnored_l347fe0* ignored)
        : UnkAimQuery_l347fe0(origin, ignored) {
        vtable = g_unk_7101a23df8 + 2;
        field_0x70 = false;
        filter_from = UnkAimQueryFrom_l347fe0(origin, ignored);
    }
};
static_assert(sizeof(UnkAimFilteredQuery_l347fe0) == 0x90, "query layout");

// The hits of one sweep.
struct UnkAimHits_l347fe0 {
    void** vtable;
    base::UnkCountedArray<UnkAimHit_l347fe0, 64> hits;  // 0x8

    UnkAimHits_l347fe0() {
        vtable = g_unk_7101a23c58 + 2;
        hits.count = 0;
    }
    ~UnkAimHits_l347fe0() {
        vtable = g_unk_7101a23c58 + 2;
        for (u64 i = 0; i < hits.count; i++)
            hits.begin()[i].~UnkAimHit_l347fe0();
    }
};

struct UnkAimFilteredHits_l347fe0 : UnkAimHits_l347fe0 {
    UnkAimQueryFrom_l347fe0 from;  // 0x1210

    UnkAimFilteredHits_l347fe0(Vector3 origin, const UnkAimIgnored_l347fe0* ignored) {
        vtable = g_unk_7101a23e20 + 2;
        from = UnkAimQueryFrom_l347fe0(origin, ignored);
    }
};
static_assert(__builtin_offsetof(UnkAimFilteredHits_l347fe0, from) == 0x1210, "layout");

// The callback object of a query of one shape.
struct UnkAimShapeHit_l347fe0 {
    s32 id;
    Vector3 point;
    Vector3 field_0x10;
    Vector3 normal;
    u32 field_0x28;
    u32 flags;

    UnkAimShapeHit_l347fe0()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x10(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x28(0),
          flags(0) {}
};

struct UnkAimShapeQuery_l347fe0 {
    void** vtable;
    UnkAimShapeHit_l347fe0 hit;
    bool found;  // 0x38
    UnkAimQueryFrom_l347fe0 from;

    explicit UnkAimShapeQuery_l347fe0(Vector3 origin) {
        vtable = g_unk_7101a23080 + 2;
        found = false;
        from = UnkAimQueryFrom_l347fe0(origin, nullptr);
    }
};

// The segment the queries test: its two ends and the vector between them.
struct UnkAimSegment_l347fe0 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkAimSegment_l347fe0(const CVector2D& s, const CVector2D& e) {
        start.x = s.x;
        start.y = s.y;
        end.x = e.x;
        end.y = e.y;
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
};

// A segment with its length still to be computed.
struct UnkAimBeam_l347fe0 : UnkSegment2D {
    UnkAimBeam_l347fe0() {
        start.x = 0.0f;
        start.y = 0.0f;
        end.x = 0.0f;
        end.y = 0.0f;
        field_0x10 = -1.0f;
    }
    void SetStart(const CVector2D& p) {
        start.x = p.x;
        start.y = p.y;
        field_0x10 = -1.0f;
    }
    void SetEnd(const CVector2D& p) {
        end.x = p.x;
        end.y = p.y;
        field_0x10 = -1.0f;
    }
};

// A point projected onto the plane.
struct UnkAimPoint_l347fe0 : CVector2D {
    explicit UnkAimPoint_l347fe0(const Vector3& v) { fn_710007b430(this, reinterpret_cast<const CVector3D*>(&v)); }
};

struct UnkAimOwner_l347fe0 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x2a8 - 0x94];
    UnkComponent_710035131c* gun;  // 0x2a8
};
static_assert(__builtin_offsetof(UnkAimOwner_l347fe0, gun) == 0x2a8, "layout");

struct UnkAimTunable_l347fe0 {
    u8 pad_0x0[0x5c];
    f32 length;  // 0x5c
};

struct UnkAimSelf_l347fe0 {
    u8 pad_0x0[0x30];
    UnkAimOwner_l347fe0* owner;  // 0x30
    u8 pad_0x38[0x278];
    UnkAimTunable_l347fe0* tunable;  // 0x2b0
    u8 pad_0x2b8[0x2bc];
    f32 width;  // 0x574
};
static_assert(__builtin_offsetof(UnkAimSelf_l347fe0, width) == 0x574, "layout");

// The aim frame (fn_7100347bd8 builds its geometry).
struct UnkAimFrame_l347fe0 {
    u8 pad_0x0[0x18];
    Vector3 direction;
    Vector3 point;               // 0x24: where the aim meets the target
    Vector3 center;              // 0x30: the target's centre
    u8 pad_0x3c[0x4];
    base::global::CStrId name;   // 0x40: the target's collider
    UnkAimRef_l347fe0<base::RefCounted> target;  // 0x48
    Vector3 origin;              // 0x50
    Vector3 left;                // 0x5c
    Vector3 right;               // 0x68
    Vector3 left_near;           // 0x74
    Vector3 right_near;          // 0x80
};
static_assert(__builtin_offsetof(UnkAimFrame_l347fe0, right_near) == 0x80, "layout");

inline Vector3 operator*(f32 s, const Vector3& v) {
    return Vector3(s * v.x, s * v.y, s * v.z);
}

// A line through a point.
struct UnkAimLine_l347fe0 {
    Vector3 origin;
    Vector3 direction;

    UnkAimLine_l347fe0(const Vector3& o, const Vector3& d) : origin(o), direction(d) {}
};

// The point of the line closest to `p`.
static inline Vector3 ClosestOnLine(const UnkAimLine_l347fe0& line, const Vector3& p) {
    f32 along = Dot(p - line.origin, line.direction) / LengthSq(line.direction);
    return line.origin + line.direction * along;
}

// Whether two points coincide, within a tolerance.
inline bool SamePoint_l347fe0(const CVector2D& a, const CVector2D& b) {
    return a.x - g_unk_7101647774 <= b.x && a.x + g_unk_7101647774 >= b.x && a.y - g_unk_7101647774 <= b.y &&
           a.y + g_unk_7101647774 >= b.y;
}

// The entity of a CCollisionComponent, or null for any other body.
static inline UnkAimEntity_l347fe0* EntityOf(UnkAimBody_l347fe0* body) {
    if (body && fn_710009d50c(body->refl_GetDynamicClass(), fn_710085fc44()))
        return body->entity;
    return nullptr;
}

static inline bool CanAimAt(UnkAimCollider_l347fe0* collider) {
    return fn_710033fe10(reinterpret_cast<UnkAimTarget_ovb0198f*>(collider));
}

static inline void Ignore(UnkAimIgnored_l347fe0* ignored, const CClass* track_class) {
    u32 index = ignored->count;
    ignored->begin()[index] = track_class;
    ignored->count = index + 1;
}

// The collision layers that stop the laser, with and without the walls.
static inline u32 WallMask() { return 0x81489; }
static inline u32 WaveMask() { return 0x1080; }

// Whether the shot goes through walls: with the wave beam, or without a gun.
static inline bool PassesWalls(UnkAimOwner_l347fe0* owner) {
    UnkComponent_710035131c* gun = owner->gun;
    if (!gun)
        return true;
    auto* beam = static_cast<base::reflection::ReflectedObject*>(fn_710083cd30(gun));
    return beam && fn_710009d50c(beam->refl_GetDynamicClass(), fn_7100866e88());
}

static inline void SetTarget(UnkAimFrame_l347fe0* out, UnkAimEntity_l347fe0* entity) {
    out->target.Set(reinterpret_cast<base::RefCounted*>(fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(entity))));
}

enum UnkEdgeTest_l347fe0 { kEdgeMissed, kEdgeHit };

// Whether the segment (an edge of the beam) meets the collider of `hit` on `entity`; the hit is then the edge's.
static inline UnkEdgeTest_l347fe0 TestEdge(const UnkAimSegment_l347fe0& edge, UnkAimEntity_l347fe0* entity,
                            UnkAimQuery_l347fe0* query, UnkAimHit_l347fe0* hit) {
    if (!fn_7100d58e24(reinterpret_cast<UnkLayered_58e24*>(ColliderOf(*hit)),
                       reinterpret_cast<const UnkBox_58e24*>(&edge), query, 2))
        return kEdgeMissed;
    if (EntityOf(ColliderOf(query->hit)->body) != entity)
        return kEdgeMissed;
    *hit = query->hit;
    return kEdgeHit;
}

static inline bool Sweep(UnkTree* tree, u32 mask, UnkSegmentShape* shape, const UnkMatrix44_7100078c9c& at,
                         const CVector2D& delta, UnkAimHits_l347fe0* hits) {
    return SweepShapeAgainstCollisionTree(tree, mask, reinterpret_cast<UnkShape*>(shape),
                                          reinterpret_cast<const UnkMtx44*>(&at), reinterpret_cast<const Vec2*>(&delta),
                                          hits, false);
}

// The query takes the transform as fn_7100d56604 declares it.
static inline const UnkMtx34* AsMtx34_l347fe0(const base::math::Matrix44& m) {
    return reinterpret_cast<const UnkMtx34*>(&m);
}

static inline UnkShapeTester_A5_b68* Tester() {
    UnkShapeTester_A5_b68* tester = g_unk_71726a47a0;
    if (!tester) {
        tester = static_cast<UnkShapeTester_A5_b68*>(AllocateObject(8, 0x3f));
        fn_7100d5134c(tester);
        g_unk_71726a47a0 = tester;
    }
    return tester;
}

// NON_MATCHING(minor): one load on entry (the owner's transform flags) stands two register copies later
void fn_7100347fe0(UnkAimTurn_ovb0198g* turn, f32* frame, bool flag, f32 angle) {
    auto* self = reinterpret_cast<UnkAimSelf_l347fe0*>(turn);
    auto* out = reinterpret_cast<UnkAimFrame_l347fe0*>(frame);
    Vector3 direction = self->owner->xform.GetAngle().y < 0.0f ? RotateVec3AboutZ(Vector3(-1.0f, 0.0f, 0.0f), -angle)
                                                               : RotateVec3AboutZ(Vector3(1.0f, 0.0f, 0.0f), angle);
    Vector3 side = Cross(Vector3(0.0f, 0.0f, -1.0f), direction);
    out->point = Vector3(0.0f, 0.0f, 0.0f);
    out->target.Reset();

    UnkAimIgnored_l347fe0 ignored;
    ignored.count = 0;
    Ignore(&ignored, CCharClassIgnoreAimLaserTrack::refl_GetClass());

    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    if (!tree)
        return;
    u32 mask = PassesWalls(self->owner) ? WaveMask() : WallMask();

    bool found = false;
    if (flag) {
        UnkAimFilteredQuery_l347fe0 query(out->origin, &ignored);
        UnkAimSegment_l347fe0 segment(UnkAimPoint_l347fe0{out->origin},
                                      UnkAimPoint_l347fe0{self->tunable->length * out->direction + out->origin});
        if (!SamePoint_l347fe0(segment.start, segment.end) &&
            fn_7100d5c518(tree, mask, reinterpret_cast<const UnkBox*>(&segment), &query, 2)) {
            UnkAimCollider_l347fe0* collider = ColliderOf(query.hit);
            if (CanAimAt(collider)) {
                if (UnkAimEntity_l347fe0* entity = EntityOf(collider ? collider->body : nullptr)) {
                    out->point = query.hit.point;
                    out->name = collider->name;
                    out->center = collider->GetCenter();
                    SetTarget(out, entity);
                    found = true;
                }
            }
        }
    }
    if (found)
        return;

    UnkAimPoint_l347fe0 reach(self->tunable->length * out->direction);
    if (!PassesWalls(self->owner)) {
        // The beam stops a little past the wall it hits.
        UnkAimSegment_l347fe0 segment(UnkAimPoint_l347fe0{out->origin}, UnkAimPoint_l347fe0{out->origin} + reach);
        UnkAimQuery_l347fe0 query(out->origin);
        if (!SamePoint_l347fe0(segment.start, segment.end) &&
            fn_7100d5c518(tree, mask, reinterpret_cast<const UnkBox*>(&segment), &query, 2)) {
            UnkAimEntity_l347fe0* entity = EntityOf(ColliderOf(query.hit)->body);
            if (!entity || !entity->field_0x240) {
                Vector3 to_wall = query.hit.point - out->origin + out->direction * 5.0f;
                fn_710007b444(&reach, reinterpret_cast<const UnkVec3*>(&to_wall));
            }
        }
    }

    UnkAimFilteredHits_l347fe0 visitor(out->origin, &ignored);
    UnkAimBeam_l347fe0 beam;
    UnkSegmentShape shape;
    beam.SetStart(UnkAimPoint_l347fe0{out->origin - side * self->width});
    beam.SetEnd(UnkAimPoint_l347fe0{out->origin + side * self->width});
    fn_7100d693ac(&shape, &beam);
    if (Sweep(tree, mask, &shape, BuildTranslationMatrixFromVec3(Vector3(0.0f, 0.0f, 0.0f)), reach, &visitor)) {
        for (UnkAimHit_l347fe0* it = visitor.hits.begin(); it != visitor.hits.end(); ++it) {
            UnkAimHit_l347fe0 hit(*it);
            if (!CanAimAt(ColliderOf(hit)))
                continue;
            UnkAimEntity_l347fe0* entity = EntityOf(ColliderOf(hit)->body);
            if (!entity || !fn_7100d7bea0(reinterpret_cast<UnkActor*>(entity), 0))
                continue;

            UnkAimPoint_l347fe0 to_hit(hit.point - out->origin);
            Normalize(to_hit);
            UnkAimPoint_l347fe0 to_left(out->left_near - out->origin);
            Normalize(to_left);
            const CVector2D left_normal{-to_left.y, to_left.x};
            UnkAimPoint_l347fe0 to_right(out->right_near - out->origin);
            Normalize(to_right);
            const CVector2D right_normal{to_right.y, -to_right.x};
            f32 past_left = Dot(left_normal, to_hit);
            f32 past_right = Dot(right_normal, to_hit);
            if (!(past_left <= 0.0f) || !(past_right <= 0.0f)) {
                if (past_left > 0.0f) {
                    UnkEdgeTest_l347fe0 on_edge;
                    {
                        UnkAimQuery_l347fe0 query(out->origin);
                        UnkAimSegment_l347fe0 edge(UnkAimPoint_l347fe0{out->origin}, UnkAimPoint_l347fe0{out->left_near});
                        on_edge = TestEdge(edge, entity, &query, &hit);
                    }
                    if (on_edge == kEdgeMissed)
                        continue;
                } else {
                    UnkEdgeTest_l347fe0 on_edge;
                    {
                        UnkAimQuery_l347fe0 query(out->origin);
                        UnkAimSegment_l347fe0 edge(UnkAimPoint_l347fe0{out->origin}, UnkAimPoint_l347fe0{out->right_near});
                        on_edge = TestEdge(edge, entity, &query, &hit);
                    }
                    if (on_edge == kEdgeMissed)
                        continue;
                }
            }

            out->name = ColliderOf(hit)->name;
            UnkAimCollider_l347fe0* collider = hit.object.ptr ? hit.object.ptr->target : nullptr;
            out->center = collider->GetCenter();
            SetTarget(out, entity);

            // Casts from the far side of the aim line to the centre, and aims at most 10 past where that enters.
            collider = hit.object.ptr ? hit.object.ptr->target : nullptr;
            Vector3 center = collider->GetCenter();
            Vector3 aim = ClosestOnLine(UnkAimLine_l347fe0(out->origin, out->direction), center);
            Vector3 mirrored = center + (aim - center) * 2.0f;
            UnkAimSegment_l347fe0 segment(CVector2D{mirrored.x, mirrored.y}, CVector2D{center.x, center.y});
            UnkAimShapeQuery_l347fe0 query(center);
            UnkShapeTester_A5_b68* tester = Tester();
            collider = hit.object.ptr ? hit.object.ptr->target : nullptr;
            UnkFlags_d56604 result = fn_7100d56604(
                reinterpret_cast<UnkWorld*>(tester), reinterpret_cast<const UnkQueryBox*>(&segment), collider->shape,
                AsMtx34_l347fe0(fn_7100d36a2c(reinterpret_cast<UnkShape*>(collider))), &query, 2);
            if (query.found) {
                Vector3 entry = query.hit.point;
                Vector3 inward = center - entry;
                f32 length = Length(inward);
                aim = entry + inward * ((length < 10.0f ? length : 10.0f) / length);
            }
            out->point = aim;
        }
    }
    fn_7100d69400(&shape);
}
