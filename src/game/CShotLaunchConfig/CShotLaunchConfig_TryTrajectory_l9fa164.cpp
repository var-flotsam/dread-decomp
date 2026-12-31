// CShotLaunchConfig's unit: follows the trajectory of a shot in time steps, testing each step against the
// collision tree, either as a line or, with `checks_radius`, as two strips beside it. Tells whether the shot lands:
// it reaches the target, or hits something while it falls fast enough (the player, with `must_hit_player`).
// `hit` gets what the trajectory ends at.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CollisionHit.h"
#include "game/UnkGameManager.h"
#include "game/UnkSegmentHit_ld5b268.h"
#include "game/UnkStaticZero_71726b5354.h"
#include "game/UnkTU108.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game/UnkTU54.h"
#include "game/UnkTileOutline.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CShotLaunchConfig.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkVec3_71003e6530;

// The hit a launch keeps (ShotLaunch::hit), cleared and set as a CollisionHit and assigned as the sweep's hit.
struct UnkLaunchHit_l9fa164;

// What a hit object stands for.
struct UnkHitEntity_l9fa164 {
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
    virtual u32 GetKinds();  // vf_0x58: a bit mask; 0x20 is the player
};

struct UnkOverlapQuery_l9fa164 {
    void** vtable;
    UnkHit_ld5b268 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkOverlapQuery_l9fa164(CVector3D at) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin = at;
        field_0x68 = 0;
    }
    ~UnkOverlapQuery_l9fa164() { vtable = g_unk_7101a20ed8 + 2; }
};
static_assert(sizeof(UnkOverlapQuery_l9fa164) == 0x70, "layout");

struct UnkPolygonShape_l9fa164 {
    u8 storage[0x120];

    UnkPolygonShape_l9fa164() { fn_7100d62b04(reinterpret_cast<UnkPolygonCollectionShape_b42a3*>(this)); }
    ~UnkPolygonShape_l9fa164() { fn_7100d62bd8(this); }
};

// A point projected on the plane.
struct UnkFlatPoint_l9fa164 : CVector2D {
    explicit UnkFlatPoint_l9fa164(const Vector3& v) {
        fn_710007b430(this, &reinterpret_cast<const CVector3D&>(v));
    }
};

static inline f32 Sign_l9fa164(f32 v) { return static_cast<f32>((v > 0.0f) - (v < 0.0f)); }

static inline f32 LengthSquared_l9fa164(const Vector3& v) { return v.x * v.x + v.y * v.y + v.z * v.z; }

static inline void Normalize_l9fa164(CVector2D& v) {
    f32 length = sqrtf(v.x * v.x + v.y * v.y);
    if (length != 0.0f) {
        const f32 y = v.y / length;
        const f32 x = v.x / length;
        v.x = x;
        v.y = y;
    }
}

// Appends a point of the plane (z 0).
static inline void AddPoint_l9fa164(UnkTileOutline& outline, const CVector2D& p) {
    UnkTilePoint point = {p.x, p.y, 0.0f};
    fn_7100118b94(&outline, reinterpret_cast<UnkVec3_71003e6530*>(&point));
}

// The point `distance` to the right or to the left of `p`, seen along `dir`.
inline CVector2D RightOf_l9fa164(const CVector2D& p, const CVector2D& dir, f32 distance) {
    const f32 x = distance * dir.y;
    const f32 y = distance * dir.x;
    return CVector2D{x + p.x, p.y - y};
}
inline CVector2D LeftOf_l9fa164(const CVector2D& p, const CVector2D& dir, f32 distance) {
    return CVector2D{p.x - distance * dir.y, distance * dir.x + p.y};
}

inline Vector3 operator-(const Vector3& a, const Vector3& b) {
    return Vector3(a.x - b.x, a.y - b.y, a.z - b.z);
}

bool fn_71009fa164(const CShotLaunchConfig* self, const Vector3* angles, f32 angle, f32 speed, f32 gravity,
                   const Vector3* origin, const Vector3* target, bool must_hit_player, bool checks_radius, f32 radius,
                   f32 max_rise, UnkLaunchHit_l9fa164* out_hit, bool) {
    CollisionHit* hit = reinterpret_cast<CollisionHit*>(out_hit);
    UnkHit_ld5b268* swept_hit = reinterpret_cast<UnkHit_ld5b268*>(out_hit);
    ResetRef(&hit->object);
    ResetRef(&hit->field_0x8);
    hit->field_0x3c = UnkGetStaticZero_71726b5354().value;

    UnkGameManagerSub_0x608* sub = g_unk_7101d47310->field_0x608;
    if (!sub)
        return false;
    UnkTree* tree = static_cast<UnkTree*>(sub->field_0x820);
    if (!tree)
        return false;

    const f32 kLongest = 10.0f;  // seconds
    f32 sine = sinf(angle);
    f32 cosine = cosf(angle);
    f32 advance = cosine * speed;
    f32 rise = sine * speed;
    Vector3 previous(*origin);
    Vector3 current(0.0f, 0.0f, 0.0f);
    const f32 step = self->fTrajectorySampleTimeInterval;
    for (f32 t = step; t < kLongest; t += fminf(step, kLongest - t)) {
        f32 along = advance * t;
        f32 up = rise * t;
        f32 fall = t * gravity;
        f32 height = up - t * fall * 0.5f;
        f32 across = along * Sign_l9fa164(angles->y);
        current.x = origin->x + across;
        current.y = height + origin->y;
        current.z = origin->z + 0.0f;

        const u32 mask = must_hit_player ? 0x21 : 1;
        bool found;
        if (checks_radius) {
            UnkFlatPoint_l9fa164 way(current - previous);
            Normalize_l9fa164(way);
            const CVector2D dir = way;
            const f32 width = radius + 5.0f;

            UnkPolygonShape_l9fa164 strips;
            UnkTileOutline right;
            AddPoint_l9fa164(right, UnkFlatPoint_l9fa164(previous));
            AddPoint_l9fa164(right, RightOf_l9fa164(UnkFlatPoint_l9fa164(previous), dir, width));
            AddPoint_l9fa164(right, RightOf_l9fa164(UnkFlatPoint_l9fa164(current), dir, width));
            AddPoint_l9fa164(right, UnkFlatPoint_l9fa164(current));
            fn_7100119f98(&right, true);
            fn_7100d62d40(reinterpret_cast<UnkTileOutlines*>(&strips), &right);

            UnkTileOutline left;
            AddPoint_l9fa164(left, UnkFlatPoint_l9fa164(previous));
            AddPoint_l9fa164(left, LeftOf_l9fa164(UnkFlatPoint_l9fa164(previous), dir, width));
            AddPoint_l9fa164(left, LeftOf_l9fa164(UnkFlatPoint_l9fa164(current), dir, width));
            AddPoint_l9fa164(left, UnkFlatPoint_l9fa164(current));
            fn_7100119f98(&left, true);
            fn_7100d62d40(reinterpret_cast<UnkTileOutlines*>(&strips), &left);

            UnkOverlapQuery_l9fa164 query(reinterpret_cast<const CVector3D&>(previous));
            found = QueryCollisionTreeForTransformedShapeOverlaps(tree, mask, reinterpret_cast<UnkShape*>(&strips),
                                                                  reinterpret_cast<const UnkMtx44*>(&g_unk_7101a1a680),
                                                                  &query, 0);
            if (found)
                *swept_hit = query.hit;
        } else {
            found = fn_7100d5b268(tree, mask, &reinterpret_cast<const CVector3D&>(previous),
                                  &reinterpret_cast<const CVector3D&>(current), swept_hit, true, true);
        }
        if (found) {
            if (!(rise - fall < max_rise))
                return false;
            UnkHitEntity_l9fa164* entity =
                hit->object ? reinterpret_cast<UnkHitEntity_l9fa164*>(hit->object->target) : nullptr;
            if (!must_hit_player)
                return true;
            return entity && (entity->GetKinds() & 0x20);
        }
        if (LengthSquared_l9fa164(current - *target) < 100.0f) {
            swept_hit->id = -1;
            swept_hit->point = UnkHitVec_ld5b268(current.x, current.y, current.z);
            swept_hit->field_0x20 = UnkHitVec_ld5b268(0.0f, 0.0f, 0.0f);
            swept_hit->normal = UnkHitVec_ld5b268(0.0f, 0.0f, 0.0f);
            swept_hit->field_0x38 = 0;
            swept_hit->flags = 8;
            return true;
        }
        previous = current;
    }
    return false;
}
