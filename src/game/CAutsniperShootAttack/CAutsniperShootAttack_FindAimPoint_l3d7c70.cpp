// CAutsniperShootAttack's unit (tools/tu_map.py unit 576): aims the shot. The direction is the one from the
// attack's start (+0x58) to its target (+0x70) when it is within 0.2 of the owner's up axis, else that axis;
// the aim point lies 2500 along it, cut short where a segment query hits something, and the flag is set when
// the first query hits the target's body.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>
#include <string.h>

#include "base/RefCounted.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CAutsniperShootAttack.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU365.h"
#include "game/UnkTU55.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

// The groups a collider is in: a count and, right after it, room for the pointers. Copied by value.
struct UnkGroupList_l3d7c70 {
    u32 count;
    u8 storage[4 * sizeof(void*)];

    UnkGroupList_l3d7c70(const UnkGroupList_l3d7c70& other) {
        memcpy(storage, other.storage, other.count * sizeof(void*));
        count = other.count;
    }
    void** begin() { return reinterpret_cast<void**>(&count + 1); }
    void** end() { return begin() + count; }
    bool Contains(void* group) { return std::find(begin(), end(), group) != end(); }
};

struct UnkHitCollider_l3d7c70 {
    u8 pad_0x0[0x164];
    UnkGroupList_l3d7c70 groups;  // 0x164
};

struct UnkHitObject_l3d7c70 : base::RefCounted {
    UnkHitCollider_l3d7c70* collider;  // 0x10
};

// A reference to a counted object, released when the count drops to zero.
struct UnkHitRef_l3d7c70 {
    UnkHitObject_l3d7c70* ptr;

    UnkHitRef_l3d7c70() : ptr(nullptr) {}
    ~UnkHitRef_l3d7c70() {
        if (UnkHitObject_l3d7c70* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkHitVec_l3d7c70 : CVector3D {
    UnkHitVec_l3d7c70(f32 x_, f32 y_, f32 z_) : CVector3D{x_, y_, z_} {}
};

// A collision hit (0x48 bytes): the object hit and a second reference, an id, the point, two vectors and
// flags.
struct UnkHit_l3d7c70 {
    UnkHitRef_l3d7c70 object;
    UnkHitRef_l3d7c70 field_0x8;
    s32 id;
    UnkHitVec_l3d7c70 point;
    UnkHitVec_l3d7c70 field_0x20;
    UnkHitVec_l3d7c70 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkHit_l3d7c70()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkHit_l3d7c70) == 0x48, "UnkHit_l3d7c70 layout");

// The segment query's callback object: the closest hit so far and the segment's origin.
struct UnkSegmentQuery_l3d7c70 {
    void** vtable;
    UnkHit_l3d7c70 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkSegmentQuery_l3d7c70(CVector3D o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkSegmentQuery_l3d7c70() { vtable = g_unk_7101a20ed8 + 2; }
};

// The attack as fn_71003d7348, which calls this unit's function, declares it.
struct UnkAutsniperLaser_l3d7348;

// A point in the plane, copied component by component.
struct UnkLaserPoint_l3d7348 {
    f32 x;
    f32 y;

    UnkLaserPoint_l3d7348(const UnkLaserPoint_l3d7348& o) : x(o.x), y(o.y) {}
    // The projection of a point in space.
    explicit UnkLaserPoint_l3d7348(const Vector3& v) {
        fn_710007b430(reinterpret_cast<CVector2D*>(this), reinterpret_cast<const CVector3D*>(&v));
    }
    UnkLaserPoint_l3d7348& operator=(const UnkLaserPoint_l3d7348& o) {
        x = o.x;
        y = o.y;
        return *this;
    }
};

// The same point, made from its components too.
struct UnkPlanePoint_l3d7c70 {
    f32 x, y;

    UnkPlanePoint_l3d7c70(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkPlanePoint_l3d7c70(const UnkLaserPoint_l3d7348& o) : x(o.x), y(o.y) {}
    explicit UnkPlanePoint_l3d7c70(const CVector3D& v) { fn_710007b430(reinterpret_cast<CVector2D*>(this), &v); }
    UnkPlanePoint_l3d7c70(const UnkPlanePoint_l3d7c70& o) : x(o.x), y(o.y) {}
    operator const UnkLaserPoint_l3d7348&() const { return reinterpret_cast<const UnkLaserPoint_l3d7348&>(*this); }
};

// The point `distance` from `start` along `dir`, on the plane.
static inline UnkPlanePoint_l3d7c70 PointAlong_l3d7c70(const CVector3D& start, const UnkLaserPoint_l3d7348& dir,
                                                       f32 distance) {
    UnkPlanePoint_l3d7c70 from(start);
    f32 reach_x = dir.x * distance;
    f32 reach_y = dir.y * distance;
    return UnkPlanePoint_l3d7c70(reach_x + from.x, reach_y + from.y);
}

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkSegment_l3d7c70 {
    UnkPlanePoint_l3d7c70 start;
    UnkPlanePoint_l3d7c70 end;
    CVector2D delta;

    UnkSegment_l3d7c70(const UnkPlanePoint_l3d7c70& s, const UnkPlanePoint_l3d7c70& e) : start(s), end(e) {
        delta.x = end.x - start.x;
        delta.y = end.y - start.y;
    }
};

struct UnkSniperShootAttack_l3d7c70 {
    void** vtable;
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x48];
    CVector3D start;  // 0x58
    u8 pad_0x64[0xc];
    CVector3D target;  // 0x70
};
static_assert(__builtin_offsetof(UnkSniperShootAttack_l3d7c70, target) == 0x70, "layout");

static inline CVector3D UpAxis_l3d7c70(const base::math::Matrix44& m) {
    return CVector3D{m.m[1], m.m[5], m.m[9]};
}

static inline bool IsWithin_l3d7c70(f32 value, f32 center, f32 range) {
    return center - range <= value && center + range >= value;
}

// Whether each of `v`'s components lies within `range` of the other's.
static inline bool IsNear_l3d7c70(const CVector3D& v, const CVector3D& center, f32 range) {
    if (IsWithin_l3d7c70(v.x, center.x, range) && IsWithin_l3d7c70(v.y, center.y, range) &&
        IsWithin_l3d7c70(v.z, center.z, range))
        return true;
    return false;
}

UnkLaserPoint_l3d7348 fn_71003d7c70(UnkAutsniperLaser_l3d7348* attack, bool* hit_target,
                                    UnkLaserPoint_l3d7348* out_dir) {
    UnkSniperShootAttack_l3d7c70* self = reinterpret_cast<UnkSniperShootAttack_l3d7c70*>(attack);
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);

    base::math::Matrix44 bone;
    fn_71011735e8(static_cast<UnkEntity*>(self->owner->field_0x228), &g_unk_71016492a8, &bone, 0);
    CVector3D up = UpAxis_l3d7c70(bone);
    f32 inv = InvLengthEps(up);
    CVector3D dir;
    up.x = inv * up.x;
    up.y = inv * up.y;
    up.z = inv * up.z;
    dir = self->target - self->start;
    inv = InvLengthEps(dir);
    dir = CVector3D{inv * dir.x, inv * dir.y, inv * dir.z};
    if (IsNear_l3d7c70(dir, up, 0.2f))
        fn_710007b444(out_dir, reinterpret_cast<const UnkVec3*>(&dir));
    else
        fn_710007b444(out_dir, reinterpret_cast<const UnkVec3*>(&up));

    UnkLaserPoint_l3d7348 result = PointAlong_l3d7c70(self->start, *out_dir, 2500.0f);
    UnkSegment_l3d7c70 segment(UnkPlanePoint_l3d7c70(self->start), result);

    if (void* body = fn_71010d7a6c(fn_7100d7c990(self->owner)->field_0x200)) {
        UnkSegmentQuery_l3d7c70 query(self->start);
        bool hit = fn_7100d5c518(tree, 0x80429, reinterpret_cast<const UnkBox*>(&segment), &query, 2);
        UnkHitObject_l3d7c70* object = query.hit.object.ptr;
        if (object && object->collider) {
            UnkGroupList_l3d7c70 groups(object->collider->groups);
            if (hit && groups.count != 0 && groups.Contains(body))
                *hit_target = true;
        }
    }

    UnkSegmentQuery_l3d7c70 query(self->start);
    if (fn_7100d5c518(tree, 0x80409, reinterpret_cast<const UnkBox*>(&segment), &query, 2))
        result = UnkLaserPoint_l3d7348(reinterpret_cast<const Vector3&>(query.hit.point));
    return result;
}
