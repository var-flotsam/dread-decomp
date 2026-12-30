// build-flags: debug-info
// Unit 2702 (hint CAIComponent): picks where an AI component heads: one of the two limits of its path (widened by the
// owner's height and `margin`), by the way `mode` asks for, or an end of the route it is linked to. Returns false
// when no point fits.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <float.h>
#include <math.h>

#include <functional>

#include "base/CountedRef.h"
#include "base/ErasedValueVector.h"
#include "base/FixedVector.h"
#include "base/UnkEmptyDtorElem.h"
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "game/CEnemyMovement.h"
#include "game/UnkAIPathSearch.h"
#include "game/UnkActor.h"
#include "game/UnkElem.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU361.h"
#include "game/malloc.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CRntVector;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;

struct UnkPatrolAI_l388fac;
struct UnkPath_b0151;
void fn_710035ded8(UnkPath_b0151* self, UnkSegment2D* seg, UnkElem* elem);
base::reflection::ReflectedObject* fn_7100385cd8(void* object);

// A route's geometry: a tree of parts that ends in points.
struct UnkRouteShape_l0fcd04 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual const CVector3D* GetPoint();  // vf_0x18
    virtual void vf_0x20();
    virtual u32 GetCount();                          // vf_0x28
    virtual UnkRouteShape_l0fcd04* GetChild(u32 i);  // vf_0x30
};

struct UnkRouteHolder_l0fcd04 {
    u8 pad_0x0[0x30];
    UnkRouteShape_l0fcd04 shape;  // 0x30
};

struct UnkRouteLink_l0fcd04 {
    u8 pad_0x0[0x10];
    UnkActor* actor;  // 0x10
};

struct UnkMovement_l0fcd04 {
    void** vtable;
    u8 pad_0x8[0x50];
    CVector3D dir;  // 0x58
    u8 pad_0x64[0x971 - 0x64];
    u8 field_0x971;  // 0x971
    u8 pad_0x972[0xa0c - 0x972];
    u8 field_0xa0c;  // 0xa0c

    Vector3 GetFacing() { return reinterpret_cast<Vector3 (*)(UnkMovement_l0fcd04*)>(vtable[0x370 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkMovement_l0fcd04, field_0xa0c) == 0xa0c, "layout");

struct UnkOwner_l0fcd04 {
    u8 pad_0x0[0x38];
    Matrix44 transform;  // 0x38
    u8 pad_0x78[0x218 - 0x78];
    UnkMovement_l0fcd04* movement;  // 0x218
    u8 pad_0x220[0x37c - 0x220];
    f32 height;  // 0x37c

    Vector3 GetPosition() const { return Vector3(transform.m[3], transform.m[7], transform.m[11]); }
};
static_assert(__builtin_offsetof(UnkOwner_l0fcd04, height) == 0x37c, "layout");

struct UnkSettings_l0fcd04 {
    u8 pad_0x0[0xec];
    s32 origin_mode;  // 0xec
};

struct UnkPathPoint_l0fcd04 {
    f32 x, y, z;
};

struct UnkAI_l0fcd04 {
    u8 pad_0x0[0x30];
    UnkOwner_l0fcd04* owner;  // 0x30
    u8 pad_0x38[0x30];
    UnkPathPoint_l0fcd04* points;  // 0x68
    u32 count;                     // 0x70
    u8 pad_0x74[0x20];
    u8 closed;  // 0x94
    u8 pad_0x95[0x1358 - 0x95];
    ErasedValueVector route_values;  // 0x1358
    s32 route_state;                 // 0x1380
    base::CountedRef route;          // 0x1388
    u8 pad_0x1390[0x1610 - 0x1390];
    UnkSettings_l0fcd04* settings;  // 0x1610

    // The path's points that start no edge: the last one, unless the path is closed.
    u32 Open() const {
        bool open = closed == 0;
        return (count != 0) & open;
    }
};
static_assert(__builtin_offsetof(UnkAI_l0fcd04, route) == 0x1388, "layout");
static_assert(__builtin_offsetof(UnkAI_l0fcd04, settings) == 0x1610, "layout");

// A path to run the side search on: an open polygon, its bounds, its edges' lengths and elements.
struct UnkRoutePath_l0fcd04 {
    CRntVector<UnkPathPoint_l0fcd04> points{7};
    f32 field_0x28 = 0.0f;
    bool closed = false;
    bool field_0x2d = true;
    CVector2D min = {FLT_MAX, FLT_MAX};
    CVector2D max = {-FLT_MAX, -FLT_MAX};
    u32 field_0x40 = 0;
    CRntVector<f32> lengths{0xf};           // 0x48
    CRntVector<UnkElem> elems{0xf};         // 0x70
    base::FixedVector<u16, 0x800> passed;  // 0x98
    void* navmesh = nullptr;                // 0x10a0

    ~UnkRoutePath_l0fcd04() {
        passed.Clear();
        elems.Free();
        lengths.Free();
        points.Free();
    }
};
static_assert(__builtin_offsetof(UnkRoutePath_l0fcd04, navmesh) == 0x10a0, "layout");

struct UnkLayerKey_l0fcd04 {
    u32 value;

    UnkLayerKey_l0fcd04() { fn_71002874bc(this); }
    ~UnkLayerKey_l0fcd04() { fn_71002874dc(this); }
};

// The side search's result as this function holds it: 0x14 bytes.
struct UnkSearchOut_l0fcd04 {
    CVector2D a;
    CVector2D b;
    f32 distance;

    UnkSearchOut_l0fcd04() : a{0.0f, 0.0f}, b{0.0f, 0.0f}, distance(-1.0f) {}
};

// ---- vectors ----

// The way from `from` to `to`.
inline Vector3 Way_l0fcd04(const Vector3& to, const Vector3& from) {
    return Vector3(to.x - from.x, to.y - from.y, to.z - from.z);
}
static inline Vector3 Scaled(const Vector3& v, f32 s) { return Vector3(v.x * s, v.y * s, v.z * s); }
static inline f32 Dot(const Vector3& a, const Vector3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

static inline void AddTo(Vector3& v, const Vector3& d) {
    v.x += d.x;
    v.y += d.y;
    v.z += d.z;
}

static inline void SubtractFrom(Vector3& v, const Vector3& d) {
    v.x -= d.x;
    v.y -= d.y;
    v.z -= d.z;
}

static inline f32 InverseLength(const Vector3& v) { return 1.0f / (sqrtf(Dot(v, v)) + 0.0001f); }

inline f32 DistanceSq_l0fcd04(const Vector3& a, const Vector3& b) {
    Vector3 d = Way_l0fcd04(a, b);
    return Dot(d, d);
}

static inline bool IsNear(f32 a, f32 b) { return a - 0.001f <= b && a + 0.001f >= b; }
static inline bool IsZero(const Vector3& v) { return IsNear(v.x, 0.0f) && IsNear(v.y, 0.0f) && IsNear(v.z, 0.0f); }

static inline CVector3D Position(const Matrix44& m) {
    CVector3D v;
    v.x = m.m[3];
    v.y = m.m[7];
    v.z = m.m[11];
    return v;
}

static inline Vector3 AxisY(const Matrix44& m) { return Vector3(m.m[1], m.m[5], m.m[9]); }

static inline CVector3D AxisZ(const Matrix44& m) {
    CVector3D v;
    v.x = m.m[2];
    v.y = m.m[6];
    v.z = m.m[10];
    return v;
}

// The direction a segment runs in, zero when it has no length.
static inline Vector3 Direction(const UnkSegment2D& seg) {
    f32 x = seg.end.x - seg.start.x;
    f32 y = seg.end.y - seg.start.y;
    f32 length = sqrtf(x * x + y * y);
    if (length != 0.0f) {
        f32 inverse = 1.0f / length;
        x *= inverse;
        y *= inverse;
    }
    return Vector3(x, y, 0.0f);
}

// ---- the path and the route ----

static inline const CVector2D& Pt(const UnkPathPoint_l0fcd04* p) { return *reinterpret_cast<const CVector2D*>(p); }

static inline UnkOwner_l0fcd04* Target(UnkOwner_l0fcd04* owner) {
    return reinterpret_cast<UnkOwner_l0fcd04*>(fn_7100d7c990(reinterpret_cast<UnkActor*>(owner)));
}

// The geometry of the actor the route refers to, when there is one.
static inline UnkRouteShape_l0fcd04* Shape(UnkAI_l0fcd04* self) {
    if (self->route_state == 1) {
        {
            UnkRefPtr found = fn_710023b580(&self->route_values);
            fn_7100234f78(&self->route, reinterpret_cast<const base::CountedRef*>(&found));
        }
        self->route_state = 2;
    }
    auto* link = reinterpret_cast<UnkRouteLink_l0fcd04*>(self->route.ptr);
    if (!link || !link->actor)
        return nullptr;
    auto* holder = reinterpret_cast<UnkRouteHolder_l0fcd04*>(fn_7100385cd8(link->actor));
    return holder ? &holder->shape : nullptr;
}

static inline const Vector3& PointOf(UnkRouteShape_l0fcd04* shape) {
    return *reinterpret_cast<const Vector3*>(shape->GetPoint());
}

bool fn_71010fcd04(UnkPatrolAI_l388fac* ai, s32* mode, const u32* kind, Vector3* out, f32 margin) {
    auto* self = reinterpret_cast<UnkAI_l0fcd04*>(ai);
    Vector3 a(0.0f, 0.0f, 0.0f);
    Vector3 b(0.0f, 0.0f, 0.0f);
    if (!fn_71010fc864(reinterpret_cast<UnkBigFistAI3_ovb0050*>(self),
                       reinterpret_cast<UnkBigFistKind_ovb0050*>(const_cast<u32*>(kind)),
                       reinterpret_cast<UnkBigFistLimit_ovb0050*>(&a), reinterpret_cast<UnkBigFistLimit_ovb0050*>(&b)))
        return false;

    Vector3 position = self->owner->GetPosition();
    if (self->settings && self->settings->origin_mode == 1) {
        f32 height = self->owner->height;
        AddTo(a, Scaled(AxisY(fn_710002614c(&self->owner->transform)), height));
        height = self->owner->height;
        AddTo(b, Scaled(AxisY(fn_710002614c(&self->owner->transform)), height));
    }

    if (self->count != self->Open() && margin > 0.0f) {
        UnkSegment2D first(Pt(self->points), Pt(self->count == 1 ? self->points : self->points + 1));
        u32 count = self->count;
        u32 open = self->Open();
        const UnkPathPoint_l0fcd04* points = self->points;
        u32 edges = count - open;
        UnkSegment2D last(Pt(&points[edges - 1]), Pt(self->Open() ? &points[edges] : &points[0]));
        Vector3 start = Direction(first);
        Vector3 end = Direction(last);
        AddTo(a, Scaled(start, margin));
        SubtractFrom(b, Scaled(end, margin));
    }

    switch (*mode) {
    case 0:
        if (UnkOwner_l0fcd04* target = Target(self->owner))
            position = target->GetPosition();
    case 1:
        // The limit farther from there.
        *out = DistanceSq_l0fcd04(position, a) > DistanceSq_l0fcd04(position, b) ? a : b;
        return true;
    case 2: {
        // The limit the owner faces.
        if (self->settings->origin_mode == 2) {
            UnkMovement_l0fcd04* movement = self->owner->movement;
            if (fn_71010cc3a4(movement) != 1)
                return false;
            if ((movement->field_0xa0c != 0) != (movement->field_0x971 != 0))
                *out = b;
            else
                *out = a;
            return true;
        }
        Vector3 to_a = Way_l0fcd04(a, position);
        Vector3 to_b = Way_l0fcd04(b, position);
        Vector3 facing = self->owner->movement->GetFacing();
        f32 dot_a = Dot(to_a, facing);
        f32 dot_b = Dot(to_b, facing);
        if (dot_a > 0.001f || dot_b > 0.001f) {
            *out = dot_a > dot_b ? a : b;
            return true;
        }
        return false;
    }
    case 3: {
        // The limit away from the target.
        Vector3 from = position;
        if (UnkOwner_l0fcd04* target = Target(self->owner))
            from = target->GetPosition();
        Vector3 way = Way_l0fcd04(position, from);
        Vector3 to_a = Way_l0fcd04(a, position);
        Vector3 to_b = Way_l0fcd04(b, position);
        f32 dot_a = Dot(way, to_a);
        f32 dot_b = Dot(way, to_b);
        if (!IsZero(to_a) && !IsZero(to_b)) {
            if (!(dot_a > -0.001f || dot_b > -0.001f))
                return false;
            if (dot_a > 0.001f && dot_b > 0.001f) {
                // The original compares the way with itself here, where `to_b` belongs.
                f32 scale = InverseLength(way);
                f32 scale_a = InverseLength(to_a);
                Vector3 unit = Scaled(way, scale);
                Vector3 unit_a = Scaled(to_a, scale_a);
                Vector3 unit_b = Scaled(way, InverseLength(way));
                dot_a = Dot(unit, unit_a);
                dot_b = Dot(unit, unit_b);
            }
            *out = dot_a > dot_b ? a : b;
        } else if (IsZero(to_a)) {
            *out = dot_b > -0.001f ? b : a;
        } else if (IsZero(to_b)) {
            *out = dot_a > -0.001f ? a : b;
        } else {
            return false;
        }
        return true;
    }
    case 4: {
        // The end of the route's first part away from the target, by the way along it from the owner.
        UnkRouteShape_l0fcd04* shape = Shape(self);
        UnkOwner_l0fcd04* target = Target(self->owner);
        UnkMovement_l0fcd04* movement = self->owner->movement;
        if (!shape || !shape->GetCount())
            return false;
        u32 count = shape->GetChild(0)->GetCount();
        bool reachable = target && count;
        if (!movement || !reachable)
            return false;

        UnkRouteShape_l0fcd04* part = shape->GetChild(0);
        UnkRoutePath_l0fcd04 path;
        UnkSegment2D seg;
        seg.start.x = 0.0f;
        seg.start.y = 0.0f;
        seg.end.x = 0.0f;
        seg.end.y = 0.0f;
        seg.field_0x10 = -1.0f;
        UnkLayerKey_l0fcd04 key;
        for (u32 i = 0; i < part->GetCount() - 1; ++i) {
            UnkRouteShape_l0fcd04* first = part->GetChild(i);
            UnkRouteShape_l0fcd04* second = part->GetChild(i + 1);
            CVector2D from;
            fn_710007b430(&from, first->GetPoint());
            CVector2D to;
            fn_710007b430(&to, second->GetPoint());
            UnkSegment2D edge(from, to);
            fn_7100125b44(&seg, &edge);
            fn_710035ded8(reinterpret_cast<UnkPath_b0151*>(&path), &seg, reinterpret_cast<UnkElem*>(&key));
        }

        CVector2D point = {0.0f, 0.0f};
        bool forward;
        bool blocked;
        s32 edge_from = -1;
        s32 edge_to = -1;
        f32 distance = -1.0f;
        UnkSearchOut_l0fcd04 found;
        bool reached;
        {
            CVector2D from;
            CVector3D origin = Position(self->owner->transform);
            fn_710007b430(&from, &origin);
            CVector2D to;
            CVector3D goal = Position(target->transform);
            fn_710007b430(&to, &goal);
            CVector2D dir;
            fn_710007b430(&dir, &movement->dir);
            const Matrix44& m = fn_710002614c(&self->owner->transform);
            CVector2D facing;
            CVector3D axis = AxisZ(m);
            fn_710007b430(&facing, &axis);
            reached = fn_710035e8d8(reinterpret_cast<UnkAIPathFollower*>(&path), &from, &to, &dir, &facing, false,
                                    &point, reinterpret_cast<u32*>(&forward), 0.0f, &blocked,
                                    reinterpret_cast<f32*>(&edge_from), reinterpret_cast<f32*>(&edge_to),
                                    reinterpret_cast<u32*>(&distance), reinterpret_cast<UnkAIPathSearchOut*>(&found),
                                    std::function<void()>());
        }
        if (!reached)
            return false;
        if (forward)
            *out = PointOf(part->GetChild(0));
        else
            *out = PointOf(part->GetChild(part->GetCount() - 1));
        return true;
    }
    case 5: {
        // The limit toward the target.
        Vector3 from = position;
        if (UnkOwner_l0fcd04* target = Target(self->owner))
            from = target->GetPosition();
        Vector3 way = Way_l0fcd04(position, from);
        Vector3 to_a = Way_l0fcd04(a, position);
        Vector3 to_b = Way_l0fcd04(b, position);
        f32 dot_a = Dot(way, to_a);
        f32 dot_b = Dot(way, to_b);
        if (!IsZero(to_a) && !IsZero(to_b)) {
            if (!(dot_a > -0.001f || dot_b > -0.001f))
                return false;
            if (dot_a > 0.001f && dot_b > 0.001f) {
                // The original compares the way with itself here, where `to_b` belongs.
                f32 scale = InverseLength(way);
                f32 scale_a = InverseLength(to_a);
                Vector3 unit = Scaled(way, scale);
                Vector3 unit_a = Scaled(to_a, scale_a);
                Vector3 unit_b = Scaled(way, InverseLength(way));
                dot_a = Dot(unit, unit_a);
                dot_b = Dot(unit, unit_b);
            }
            *out = dot_a > dot_b ? b : a;
        } else if (IsZero(to_a)) {
            *out = a;
        } else if (IsZero(to_b)) {
            *out = dot_a > -0.001f ? b : a;
        } else {
            return false;
        }
        return true;
    }
    case 6: {
        // The end of that part toward the target.
        UnkRouteShape_l0fcd04* shape = Shape(self);
        UnkOwner_l0fcd04* target = Target(self->owner);
        UnkMovement_l0fcd04* movement = self->owner->movement;
        if (!shape || !shape->GetCount())
            return false;
        u32 count = shape->GetChild(0)->GetCount();
        bool reachable = target && count;
        if (!movement || !reachable)
            return false;

        UnkRouteShape_l0fcd04* part = shape->GetChild(0);
        UnkRoutePath_l0fcd04 path;
        UnkSegment2D seg;
        seg.start.x = 0.0f;
        seg.start.y = 0.0f;
        seg.end.x = 0.0f;
        seg.end.y = 0.0f;
        seg.field_0x10 = -1.0f;
        UnkLayerKey_l0fcd04 key;
        for (u32 i = 0; i < part->GetCount() - 1; ++i) {
            UnkRouteShape_l0fcd04* first = part->GetChild(i);
            UnkRouteShape_l0fcd04* second = part->GetChild(i + 1);
            CVector2D from;
            fn_710007b430(&from, first->GetPoint());
            CVector2D to;
            fn_710007b430(&to, second->GetPoint());
            UnkSegment2D edge(from, to);
            fn_7100125b44(&seg, &edge);
            fn_710035ded8(reinterpret_cast<UnkPath_b0151*>(&path), &seg, reinterpret_cast<UnkElem*>(&key));
        }

        CVector2D point = {0.0f, 0.0f};
        bool forward;
        bool blocked;
        s32 edge_from = -1;
        s32 edge_to = -1;
        f32 distance = -1.0f;
        UnkSearchOut_l0fcd04 found;
        bool reached;
        {
            CVector2D from;
            CVector3D origin = Position(self->owner->transform);
            fn_710007b430(&from, &origin);
            CVector2D to;
            CVector3D goal = Position(target->transform);
            fn_710007b430(&to, &goal);
            CVector2D dir;
            fn_710007b430(&dir, &movement->dir);
            const Matrix44& m = fn_710002614c(&self->owner->transform);
            CVector2D facing;
            CVector3D axis = AxisZ(m);
            fn_710007b430(&facing, &axis);
            reached = fn_710035e8d8(reinterpret_cast<UnkAIPathFollower*>(&path), &from, &to, &dir, &facing, false,
                                    &point, reinterpret_cast<u32*>(&forward), 0.0f, &blocked,
                                    reinterpret_cast<f32*>(&edge_from), reinterpret_cast<f32*>(&edge_to),
                                    reinterpret_cast<u32*>(&distance), reinterpret_cast<UnkAIPathSearchOut*>(&found),
                                    std::function<void()>());
        }
        if (!reached)
            return false;
        if (forward)
            *out = PointOf(part->GetChild(part->GetCount() - 1));
        else
            *out = PointOf(part->GetChild(0));
        return true;
    }
    }
    return false;
}
