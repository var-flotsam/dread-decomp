// UnkTU2689 (CPlayerMovement): whether a polygon contact touches a side of a box (center, half size),
// checked against the other contacts in a list first, then against the contact's edge corner.
// Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkPool_0x48.h"
#include "game/UnkTU109.h"
#include "game/UnkTU55.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkVec3;

struct UnkPolygonPoint_d88 {
    CVector2D xy;
    f32 z;
};

struct UnkPolygon_d88 {
    UnkPolygonPoint_d88* points;
    u32 count;
    u8 pad_0xc[0x2c - 0xc];
    bool closed;

    u32 EdgeCount() const { return count - (!closed && count != 0); }

    UnkSegment2D Edge(u32 i) const {
        return UnkSegment2D(points[i].xy, i == count - 1 ? points[0].xy : points[i + 1].xy);
    }

    // The edge after `i`, or a point segment at its end where an open outline stops.
    UnkSegment2D NextEdge(u32 i) const {
        if (!closed && i >= EdgeCount() - 1) {
            UnkSegment2D last = Edge(i);
            return UnkSegment2D(last.end, last.end);
        }
        return Edge(i == EdgeCount() - 1 ? 0 : i + 1);
    }

    // The edge before `i`, or a point segment at its start where an open outline starts.
    UnkSegment2D PrevEdge(u32 i) const {
        if (i == 0 && !closed) {
            UnkSegment2D first = Edge(0);
            return UnkSegment2D(first.start, first.start);
        }
        return Edge((i != 0 ? i : EdgeCount()) - 1);
    }
};

struct UnkCollection_d88 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 GetType();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual base::math::Vector3 GetOrigin();
    u8 pad_0x8[0xa0];
    UnkPool_0x48 field_0xa8;  // the polygons
};

struct UnkTransform_d88 {
    u8 pad_0x0[0x38];
    f32 m[12];
};

struct UnkComponent_d88 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x28];
    UnkTransform_d88* transform;
};

struct UnkOwnerShape_d88 {
    u8 pad_0x0[0x10];
    UnkComponent_d88* component;
    u8 pad_0x18[0x158 - 0x18];
    UnkCollection_d88* collection;
};

struct UnkOwnerRef_d88 {
    u8 pad_0x0[0x10];
    UnkOwnerShape_d88* shape;
};

struct UnkContact_d88 {
    UnkOwnerRef_d88* owner;
    u8 pad_0x8[0x8];
    u32 polygon;  // the low half is the edge index
    CVector3D pos;
    u8 pad_0x20[0xc];
    CVector3D normal;
    u8 pad_0x38[0x10];
};
static_assert(sizeof(UnkContact_d88) == 0x48, "UnkContact_d88 layout");

struct UnkContactList_d88 {
    UnkContact_d88* data;
    u64 count;
};

static inline bool NearlyEqual(f32 a, f32 b) {
    f32 d = a - b;
    return d + 0.001f >= 0.0f && d - 0.001f <= 0.0f;
}

static inline bool NearlyEqual(const CVector3D& a, const CVector3D& b) {
    return NearlyEqual(a.x, b.x) && NearlyEqual(a.y, b.y) && NearlyEqual(a.z, b.z);
}

static inline f32 Dot(const CVector2D& a, const CVector2D& b) {
    return a.x * b.x + a.y * b.y;
}

static inline bool InRange(f32 value, f32 max) {
    return value >= 0.0f && value <= max;
}

// Whether `point` lies on the box side that an axis-aligned `normal` faces.
static inline bool TouchesSide(const CVector2D& normal, const CVector2D& point, const CVector2D* center,
                               const CVector2D* half, f32 tolerance) {
    const f32 kAxis = 0.9999999f;
    if (normal.x >= kAxis)
        return __builtin_fabsf(point.x - (center->x - half->x)) < tolerance;
    if (normal.x <= -kAxis)
        return __builtin_fabsf(center->x + half->x - point.x) < tolerance;
    if (normal.y >= kAxis)
        return __builtin_fabsf(point.y - (center->y - half->y)) < tolerance;
    if (normal.y <= -kAxis)
        return __builtin_fabsf(center->y + half->y - point.y) < tolerance;
    return false;
}

bool fn_71010d8854(f32 tolerance, f32 maxDot, const CVector2D* center, const CVector2D* half,
                   const CVector2D* dir, const UnkContact_d88* self, const UnkContactList_d88* list,
                   CVector2D* out) {
    bool found = false;
    for (const UnkContact_d88* it = list->data; it != list->data + list->count; ++it) {
        if (it == self)
            continue;
        if (NearlyEqual(it->normal, self->normal) && NearlyEqual(it->pos, self->pos))
            return false;
        CVector2D pos;
        CVector2D normal;
        CVector2D otherNormal;
        fn_710007b430(&pos, &self->pos);
        fn_710007b430(&normal, &self->normal);
        fn_710007b430(&otherNormal, &it->normal);
        found = InRange(Dot(otherNormal, normal), maxDot) &&
                TouchesSide(otherNormal, pos, center, half, tolerance);
        if (out && found) {
            fn_710007b444(out, reinterpret_cast<const UnkVec3*>(&self->pos));
            found = true;
        }
    }
    if (found)
        return true;

    UnkOwnerShape_d88* shape = self->owner->shape;
    UnkCollection_d88* collection = shape->collection;
    UnkCollection_d88* polygons = collection->GetType() == 16 ? collection : nullptr;
    if (!polygons)
        return false;
    const UnkPolygon_d88* polygon = reinterpret_cast<const UnkPolygon_d88*>(
        ResolveHandleToPoolSlot(&polygons->field_0xa8, self->polygon));
    if (!polygon)
        return false;

    const u32 edge = static_cast<u16>(self->polygon);
    UnkSegment2D seg = polygon->Edge(edge);
    CVector2D delta = {seg.end.x - seg.start.x, seg.end.y - seg.start.y};
    UnkVec2Result segNormal = fn_7100125e78(&seg);

    // The corner the box side is near, and the edge that leaves it.
    CVector2D point;
    CVector2D sideNormal;
    CVector2D away;
    if (Dot(delta, *dir) >= 0.0f) {
        point = seg.end;
        UnkSegment2D next = polygon->NextEdge(edge);
        UnkVec2Result n = fn_7100125e78(&next);
        sideNormal.x = n.x;
        sideNormal.y = n.y;
        away.x = next.end.x - next.start.x;
        away.y = next.end.y - next.start.y;
    } else {
        point = seg.start;
        UnkSegment2D prev = polygon->PrevEdge(edge);
        UnkVec2Result n = fn_7100125e78(&prev);
        sideNormal.x = n.x;
        sideNormal.y = n.y;
        away.x = prev.start.x - prev.end.x;
        away.y = prev.start.y - prev.end.y;
    }

    if (UnkComponent_d88* component = shape->component) {
        if (fn_710009d50c(component->refl_GetDynamicClass(), fn_710085fc44()) && component->transform) {
            const UnkTransform_d88* transform = component->transform;
            base::math::Vector3 origin = collection->GetOrigin();
            CVector3D world = {transform->m[3] + origin.x, transform->m[7] + origin.y,
                               transform->m[11] + origin.z};
            CVector2D offset;
            fn_710007b430(&offset, &world);
            point.x = offset.x + point.x;
            point.y = offset.y + point.y;
        }
    }

    CVector2D normal = {segNormal.x, segNormal.y};
    if (!(Dot(away, normal) <= 0.0f))
        return false;
    if (!InRange(Dot(sideNormal, normal), maxDot))
        return false;
    bool touches = TouchesSide(sideNormal, point, center, half, tolerance);
    if (out && touches)
        *out = point;
    return touches;
}
