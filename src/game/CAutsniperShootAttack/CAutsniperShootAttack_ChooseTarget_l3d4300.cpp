// CAutsniperShootAttack unit: the position an autsniper moves to for its shot. The two outlines around its target
// are met with its own path and the meeting point nearer the target is taken, pushed out along the path's normal;
// a place that jumps from the last one while a meeting point is still near that keeps the last one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "game/CCharacterMovement.h"
#include "game/UnkActor.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkPoint2D_l35f248.h"
#include "game/UnkTU109.h"
#include "game/UnkTU55.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkAutsniperShootAttack_ovb0122;
struct UnkArcCache;
struct UnkPath_l35f248;

// Where path `a` meets `b` nearest to `pos`; writes the leg of `a` it lies on.
UnkPoint2D_l35f248 fn_710035f248(const UnkPath_l35f248* a, const UnkPath_l35f248* b, const CVector3D* pos,
                                 UnkSegment2D* edge);
bool fn_71006f3494(UnkArcCache* self, const Vector3* pos, UnkTileOutlines* outA, UnkTileOutlines* outB);

// The POLYCOLLECTION2D shape.
struct UnkOutlines_l3d4300 {
    u8 pad_0x0[0xa8];
    u8 polygons[0x8];  // 0xa8, a pool
    u32 count;         // 0xb0
    u8 pad_0xb4[0x6c];

    UnkOutlines_l3d4300() { fn_7100d62b04(reinterpret_cast<UnkPolygonCollectionShape_b42a3*>(this)); }
    ~UnkOutlines_l3d4300() { fn_7100d62bd8(this); }

    UnkTileOutlines* Get() { return reinterpret_cast<UnkTileOutlines*>(this); }
    const UnkPath_l35f248* First() {
        return reinterpret_cast<const UnkPath_l35f248*>(
            ResolveHandleToPoolSlot(reinterpret_cast<UnkPool_0x48*>(polygons), 0));
    }
};
static_assert(sizeof(UnkOutlines_l3d4300) == 0x120, "layout");

// An edge that starts empty, its length not yet known.
struct UnkEdge_l3d4300 : UnkSegment2D {
    UnkEdge_l3d4300() {
        start.x = 0.0f;
        start.y = 0.0f;
        end.x = 0.0f;
        end.y = 0.0f;
        field_0x10 = -1.0f;
    }
};

// A 2D point that starts at the origin.
struct UnkPoint_l3d4300 : CVector2D {
    UnkPoint_l3d4300() {
        x = 0.0f;
        y = 0.0f;
    }
};

// The manager's part used here.
struct UnkManager_l3d4300 {
    u8 pad_0x0[0x928];
    u8 arcs[0x8];  // 0x928, the outlines kept around the player
};

// The attack as read here.
struct UnkShootAttack_l3d4300 {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x6c];
    Vector3 last;  // 0x7c, the last place chosen
};
static_assert(__builtin_offsetof(UnkShootAttack_l3d4300, last) == 0x7c, "layout");

static inline Vector3 Position(const UnkActor* actor) {
    return Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

// The owner's AI component, as far as it is read here.
struct UnkAI_l3d4300 {
    u8 pad_0x0[0x68];
    u8 path[1];  // 0x68, an UnkPath_l35f248
};

// A position without its height.
struct UnkFlat_l3d4300 : CVector2D {
    explicit UnkFlat_l3d4300(const Vector3& v) { fn_710007b430(this, reinterpret_cast<const CVector3D*>(&v)); }
};

static inline void MoveTo(CVector2D& point, const Vector3& v) {
    fn_710007b444(&point, reinterpret_cast<const UnkVec3*>(&v));
}
static inline void MoveTo(CVector2D& point, const UnkPoint2D_l35f248& v) {
    point.x = v.x;
    point.y = v.y;
}

static inline UnkArcCache* Arcs() {
    if (!g_unk_71726af468) {
        UnkManager_71726af468* manager =
            static_cast<UnkManager_71726af468*>(AllocateObject(sizeof(UnkManager_71726af468), 0x3f));
        fn_7100da7e2c(manager);
        g_unk_71726af468 = manager;
    }
    return reinterpret_cast<UnkArcCache*>(reinterpret_cast<UnkManager_l3d4300*>(g_unk_71726af468)->arcs);
}

static inline bool IsWithin(f32 center, f32 value, f32 range) {
    return center - range <= value && center + range >= value;
}

inline bool IsWithin(const CVector2D& center, const CVector2D& value, f32 range) {
    return IsWithin(center.x, value.x, range) && IsWithin(center.y, value.y, range);
}

static inline bool IsWithin(const Vector3& center, Vector3 value, f32 range) {
    return IsWithin(center.x, value.x, range) && IsWithin(center.y, value.y, range) &&
           IsWithin(center.z, value.z, range);
}

static inline Vector3 Raised(const UnkVec2Result& v) {
    return Vector3(v.x, v.y, 0.0f);
}

static inline Vector3 Scaled(const Vector3& v, f32 s) {
    return Vector3(v.x * s, v.y * s, v.z * s);
}

static inline Vector3 Sum(const Vector3& a, const Vector3& b) {
    return Vector3(a.x + b.x, a.y + b.y, a.z + b.z);
}

// fn_710035f248 takes its position by value: the caller's copy lives in a slot of its own.
using UnkCrossingFn_l3d4300 = UnkPoint2D_l35f248 (*)(const UnkPath_l35f248*, const UnkPath_l35f248*, Vector3,
                                                     UnkSegment2D*);

Vector3 fn_71003d4300(UnkAutsniperShootAttack_ovb0122* attack, bool* wait, bool* fire) {
    UnkShootAttack_l3d4300* self = reinterpret_cast<UnkShootAttack_l3d4300*>(attack);
    UnkActor* target = fn_7100d7c990(self->owner);
    Vector3 place = Position(self->owner);
    if (!target)
        return place;

    UnkOutlines_l3d4300 right;
    UnkOutlines_l3d4300 left;
    Vector3 center = Position(target);
    if (!fn_71006f3494(Arcs(), &center, right.Get(), left.Get()))
        return place;

    UnkPoint_l3d4300 a;
    UnkPoint_l3d4300 b;
    UnkEdge_l3d4300 edge;
    const UnkPath_l35f248* path =
        reinterpret_cast<const UnkPath_l35f248*>(static_cast<UnkAI_l3d4300*>(self->owner->field_0x240)->path);
    UnkCrossingFn_l3d4300 find_crossing = reinterpret_cast<UnkCrossingFn_l3d4300>(fn_710035f248);
    bool found_a = false;
    if (right.count != 0) {
        MoveTo(a, find_crossing(path, right.First(), Position(target), &edge));
        found_a = !IsWithin(a, UnkFlat_l3d4300(Position(target)), 1.0f);
        if (!found_a)
            MoveTo(a, Position(self->owner));
    }
    bool found_b = false;
    if (left.count != 0) {
        MoveTo(b, find_crossing(path, left.First(), Position(target), &edge));
        found_b = !IsWithin(b, UnkFlat_l3d4300(Position(target)), 1.0f);
        if (!found_b)
            MoveTo(b, Position(self->owner));
    }

    if (found_a && found_b) {
        f32 distance_a = LengthSq(a - UnkFlat_l3d4300(Position(target)));
        f32 distance_b = LengthSq(b - UnkFlat_l3d4300(Position(target)));
        if (distance_a < distance_b)
            place = Vector3(a.x, a.y, 0.0f);
        else
            place = Vector3(b.x, b.y, 0.0f);
    } else if (found_a) {
        place = Vector3(a.x, a.y, 0.0f);
    } else if (found_b) {
        place = Vector3(b.x, b.y, 0.0f);
    } else {
        *fire = true;
    }

    Vector3 normal = Raised(fn_7100125e78(&edge));
    f32 distance = fn_7100977b20(self->owner->field_0x218);
    place = Sum(place, Scaled(normal, distance));

    if (IsWithin(self->last, place, 10.0f) || (!IsWithin(self->last, Vector3(a.x, a.y, 0.0f), 5.0f) &&
                                               !IsWithin(self->last, Vector3(b.x, b.y, 0.0f), 5.0f))) {
        self->last = place;
    } else {
        *wait = true;
        place = self->last;
    }
    return place;
}
