// The player's movement (unit 2689, CPlayerMovement by its neighbours): whether a contact's corner lies on a side of
// the box around the player, looked for among the move's other contacts first and then on the polygon edge that
// follows the contact's own in the move's direction.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/UnkTU109.h"
#include "game/UnkTU55.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::reflection::ReflectedObject;

template <class R, u32 Offset, class T, class... Args>
static inline R CallVirtual(T* self, Args... args) {
    return reinterpret_cast<R (*)(T*, Args...)>((*reinterpret_cast<void***>(self))[Offset / 8])(self, args...);
}

struct UnkOrigin_l0d8854 {
    f32 x;
    f32 y;
    f32 z;

    UnkOrigin_l0d8854(const UnkOrigin_l0d8854& other) : x(other.x), y(other.y), z(other.z) {}
};

struct UnkCollection_l0d8854 {
    void** vtable;
    u8 pad_0x8[0xa0];
    u8 polygons[8];  // 0xa8, a UnkPool_0x48

    s32 GetKind() { return CallVirtual<s32, 0x18>(this); }
    UnkOrigin_l0d8854 GetOrigin() { return CallVirtual<UnkOrigin_l0d8854, 0x68>(this); }
};

struct UnkActor_l0d8854 {
    u8 pad_0x0[0x38];
    f32 transform[4][4];  // 0x38

    CVector3D Position() const { return CVector3D{transform[0][3], transform[1][3], transform[2][3]}; }
};

// Where a collision's origin is once the actor's position is added.
static inline CVector3D ToWorld(const UnkActor_l0d8854* actor, const UnkOrigin_l0d8854& origin) {
    return actor->Position() + CVector3D{origin.x, origin.y, origin.z};
}

struct UnkComponent_l0d8854 {
    u8 pad_0x0[0x30];
    UnkActor_l0d8854* actor;  // 0x30
};

struct UnkCollider_l0d8854 {
    u8 pad_0x0[0x10];
    ReflectedObject* component;  // 0x10
    u8 pad_0x18[0x140];
    UnkCollection_l0d8854* collection;  // 0x158
};

struct UnkContactOwner_l0d8854 {
    u8 pad_0x0[0x10];
    UnkCollider_l0d8854* collider;  // 0x10
};

struct UnkContact_l0d8854 {
    UnkContactOwner_l0d8854* owner;
    u8 pad_0x8[0x8];
    u32 polygon;      // 0x10: the polygon's handle, the edge in the low half
    CVector3D point;  // 0x14
    u8 pad_0x20[0xc];
    CVector3D normal;  // 0x2c
    u8 pad_0x38[0x10];
};
static_assert(sizeof(UnkContact_l0d8854) == 0x48, "layout");
static_assert(__builtin_offsetof(UnkContact_l0d8854, normal) == 0x2c, "layout");

struct UnkContactSpan_l0d8854 {
    const UnkContact_l0d8854* data;
    u64 count;

    const UnkContact_l0d8854* begin() const { return data; }
    const UnkContact_l0d8854* end() const { return data + count; }
};

static inline bool IsNear(f32 value, f32 to, f32 tolerance) {
    return value - tolerance <= to && value + tolerance >= to;
}

static inline bool AreNear_l0d8854(const CVector3D& a, const CVector3D& b) {
    const CVector3D d = a - b;
    return IsNear(d.x, 0.0f, 0.001f) && IsNear(d.y, 0.0f, 0.001f) && IsNear(d.z, 0.0f, 0.001f);
}

static inline bool IsWithin(f32 value, f32 max) {
    return value >= 0.0f && value <= max;
}

static inline u32 EdgeCount(const UnkPolygon2D* polygon) {
    return polygon->count - (!polygon->closed & (polygon->count != 0));
}

inline UnkSegment2D EdgeAt_l0d8854(const UnkPolygon2D* polygon, u32 i) {
    const UnkPolygonVertex* v = polygon->vertices;
    return UnkSegment2D(v[i].pos, (i == polygon->count - 1 ? v[0] : v[i + 1]).pos);
}

// The edge after edge i; for the last edge of an open polygon, a zero-length one at its end.
static inline UnkSegment2D NextEdge(const UnkPolygon2D* polygon, u32 i) {
    if (polygon->closed || i < EdgeCount(polygon) - 1)
        return EdgeAt_l0d8854(polygon, i == EdgeCount(polygon) - 1 ? 0 : i + 1);
    const UnkSegment2D last = EdgeAt_l0d8854(polygon, i);
    return UnkSegment2D(last.end, last.end);
}

// The edge before edge i; for the first edge of an open polygon, a zero-length one at its start.
static inline UnkSegment2D PrevEdge(const UnkPolygon2D* polygon, u32 i) {
    if ((i != 0) | (polygon->closed != 0))
        return EdgeAt_l0d8854(polygon, (i != 0 ? i : EdgeCount(polygon)) - 1);
    const UnkSegment2D first = EdgeAt_l0d8854(polygon, 0);
    return UnkSegment2D(first.start, first.start);
}

// Whether `point` lies on the side of the box that faces the axis-aligned `normal`.
inline bool TouchesSide_l0d8854(const CVector2D& normal, const CVector2D& point, const CVector2D& center,
                                const CVector2D& half_size, f32 tolerance) {
    if (normal.x >= 0.9999999f)
        return fabsf(point.x - (center.x - half_size.x)) < tolerance;
    if (normal.x <= -0.9999999f)
        return fabsf(center.x + half_size.x - point.x) < tolerance;
    if (normal.y >= 0.9999999f)
        return fabsf(point.y - (center.y - half_size.y)) < tolerance;
    if (normal.y <= -0.9999999f)
        return fabsf(center.y + half_size.y - point.y) < tolerance;
    return false;
}

// A point or direction projected onto the plane.
struct UnkPlanar_l0d8854 : CVector2D {
    explicit UnkPlanar_l0d8854(const CVector3D& v) { fn_710007b430(this, &v); }
};

// Whether the contact's point lies on the side of the box that faces another contact's normal, which must not lean
// further from the contact's own than max_dot allows.
static inline bool IsOnSide(const UnkContact_l0d8854* contact, const UnkContact_l0d8854* other, const CVector2D& center,
                            const CVector2D& half_size, f32 tolerance, f32 max_dot) {
    CVector2D point;
    fn_710007b430(&point, &contact->point);
    CVector2D normal;
    fn_710007b430(&normal, &contact->normal);
    CVector2D other_normal;
    fn_710007b430(&other_normal, &other->normal);
    return IsWithin(Dot(other_normal, normal), max_dot) &&
           TouchesSide_l0d8854(other_normal, point, center, half_size, tolerance);
}

// A point in the plane, copied one coordinate at a time.
struct UnkPoint_l0d8854 : CVector2D {
    UnkPoint_l0d8854() {}
    UnkPoint_l0d8854(const CVector2D& v) {
        x = v.x;
        y = v.y;
    }
    UnkPoint_l0d8854(const UnkPoint_l0d8854& other) {
        x = other.x;
        y = other.y;
    }
    UnkPoint_l0d8854& operator=(const UnkPoint_l0d8854& other) {
        x = other.x;
        y = other.y;
        return *this;
    }
};

// Where a corner of the collider's polygon is in the world; `offset` gets what was added, when there is an actor.
static inline UnkPoint_l0d8854 ToWorld(const UnkCollider_l0d8854* collider, UnkCollection_l0d8854* collection,
                                       CVector2D corner, CVector2D& offset) {
    ReflectedObject* component = collider->component;
    if (component && fn_710009d50c(component->refl_GetDynamicClass(), fn_710085fc44())) {
        if (UnkActor_l0d8854* actor = reinterpret_cast<UnkComponent_l0d8854*>(component)->actor) {
            CVector3D world;
            const UnkOrigin_l0d8854 origin = collection->GetOrigin();
            world = ToWorld(actor, origin);
            fn_710007b430(&offset, &world);
            return offset + corner;
        }
    }
    return corner;
}

bool fn_71010d8854(const CVector2D* center, const CVector2D* half_size, const CVector2D* move, const void* hit,
                   const void* hits, void* out_corner, f32 tolerance, f32 max_dot) {
    auto* contact = static_cast<const UnkContact_l0d8854*>(hit);
    auto* contacts = static_cast<const UnkContactSpan_l0d8854*>(hits);
    auto* out = static_cast<CVector2D*>(out_corner);
    bool touches = false;
    for (const UnkContact_l0d8854* other = contacts->begin(); other != contacts->end(); ++other) {
        if (contact == other)
            continue;
        if (AreNear_l0d8854(other->normal, contact->normal) && !AreNear_l0d8854(other->point, contact->point))
            return false;
        touches = IsOnSide(contact, other, *center, *half_size, tolerance, max_dot);
        if (out && touches) {
            fn_710007b444(out, reinterpret_cast<const UnkVec3*>(&contact->point));
            touches = true;
        }
    }
    if (touches)
        return true;

    UnkCollider_l0d8854* collider = contact->owner->collider;
    UnkCollection_l0d8854* collection = collider->collection;
    UnkCollection_l0d8854* polygons = collection->GetKind() == 0x10 ? collection : nullptr;
    if (!polygons)
        return false;
    const UnkPolygon2D* polygon = reinterpret_cast<const UnkPolygon2D*>(
        ResolveHandleToPoolSlot(reinterpret_cast<UnkPool_0x48*>(polygons->polygons), contact->polygon));
    if (!polygon)
        return false;

    const u32 edge_index = static_cast<u16>(contact->polygon);
    const UnkSegment2D edge = EdgeAt_l0d8854(polygon, edge_index);
    const CVector2D along = edge.end - edge.start;
    const UnkVec2Result normal = fn_7100125e78(&edge);

    // The corner ahead, and the edge that leaves it.
    UnkPoint_l0d8854 corner;
    CVector2D side;
    CVector2D side_normal;
    if (Dot(along, *move) >= 0.0f) {
        corner = edge.end;
        const UnkSegment2D next = NextEdge(polygon, edge_index);
        const UnkVec2Result next_normal = fn_7100125e78(&next);
        side_normal.x = next_normal.x;
        side_normal.y = next_normal.y;
        side = next.end - next.start;
    } else {
        corner = edge.start;
        const UnkSegment2D previous = PrevEdge(polygon, edge_index);
        const UnkVec2Result previous_normal = fn_7100125e78(&previous);
        side_normal.x = previous_normal.x;
        side_normal.y = previous_normal.y;
        side = previous.start - previous.end;
    }

    CVector2D offset;
    corner = ToWorld(collider, collection, corner, offset);

    if (!(side.x * normal.x + side.y * normal.y <= 0.0f))
        return false;
    if (!IsWithin(side_normal.x * normal.x + side_normal.y * normal.y, max_dot))
        return false;
    touches = TouchesSide_l0d8854(side_normal, corner, *center, *half_size, tolerance);
    if (out && touches) {
        *static_cast<UnkPoint_l0d8854*>(out) = corner;
        touches = true;
    }
    return touches;
}
