// Unit 1501 (near CSamusMovement): casts the movement's collision shape downwards from 5 units above `pos`
// and returns where it lands, whether it hit, and the hit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "game/CAbilityShinespark.h"
#include "game/CCharacterMovement.h"
#include "game/UnkAssignedSlot.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU365.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "types.h"

using base::math::CVector2D;

// A reference to a counted object, released when the count drops to zero; assigned out of line.
struct UnkCastRef_l9e0ec8 {
    base::RefCounted* ptr;

    UnkCastRef_l9e0ec8() : ptr(nullptr) {}
    ~UnkCastRef_l9e0ec8() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
    UnkCastRef_l9e0ec8& operator=(const UnkCastRef_l9e0ec8& other) {
        fn_71002a5d1c(reinterpret_cast<UnkAssignedSlot*>(this), reinterpret_cast<const UnkAssignedSlot*>(&other));
        return *this;
    }
};

struct UnkCastVec_l9e0ec8 {
    f32 x, y, z;

    UnkCastVec_l9e0ec8(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkCastVec_l9e0ec8& operator=(const UnkCastVec_l9e0ec8& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

// A collision hit (0x48 bytes); `fraction` is how far along the sweep it lies.
struct UnkCastHit_l9e0ec8 {
    UnkCastRef_l9e0ec8 object;
    UnkCastRef_l9e0ec8 field_0x8;
    s32 id;
    UnkCastVec_l9e0ec8 point;
    UnkCastVec_l9e0ec8 field_0x20;
    UnkCastVec_l9e0ec8 normal;
    f32 fraction;  // 0x38
    u32 flags;
    u32 field_0x40;

    UnkCastHit_l9e0ec8()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), fraction(0),
          flags(0), field_0x40(0) {}
    UnkCastHit_l9e0ec8& operator=(const UnkCastHit_l9e0ec8& o) {
        if (this == &o)
            return *this;
        object = o.object;
        field_0x8 = o.field_0x8;
        id = o.id;
        point = o.point;
        field_0x20 = o.field_0x20;
        normal = o.normal;
        fraction = o.fraction;
        flags = o.flags;
        field_0x40 = o.field_0x40;
        return *this;
    }
};
static_assert(sizeof(UnkCastHit_l9e0ec8) == 0x48, "UnkCastHit_l9e0ec8 layout");

// The hit query the sweep fills.
struct UnkCastQuery_l9e0ec8 {
    void** vtable;
    UnkCastHit_l9e0ec8 hit;
    bool field_0x50;

    UnkCastQuery_l9e0ec8() {
        vtable = g_unk_7101a23590 + 2;
        field_0x50 = false;
    }
    ~UnkCastQuery_l9e0ec8() { vtable = g_unk_7101a20ed8 + 2; }
};

// The movement's collider: its world matrix comes from virtual slot 0x70.
struct UnkCastCollider_l9e0ec8;
struct UnkCastColliderVt_l9e0ec8 {
    void* pad_0x0[0x70 / 8];
    const base::math::Matrix44* (*vf_0x70)(UnkCastCollider_l9e0ec8* self);
};
struct UnkCastCollider_l9e0ec8 {
    UnkCastColliderVt_l9e0ec8* vt;
    u8 pad_0x8[0x150];
    UnkShape* shape;  // 0x158
};

struct UnkCastMover_l9e0ec8;
struct UnkCastMoverVt_l9e0ec8 {
    void* pad_0x0[0x288 / 8];
    void (*vf_0x288)(UnkCastMover_l9e0ec8* self);
};
struct UnkCastMover_l9e0ec8 {
    UnkCastMoverVt_l9e0ec8* vt;
    u8 pad_0x8[0x3c8];
    u32 mask;  // 0x3d0
};

static inline UnkCastCollider_l9e0ec8* GetCollider(UnkCastMover_l9e0ec8* self) {
    return reinterpret_cast<UnkCastCollider_l9e0ec8*>(fn_7100976588(reinterpret_cast<UnkFlagged*>(self)));
}

static inline base::math::Vector3 Raised(const base::math::Vector3& pos) {
    return pos + base::math::Vector3(0.0f, 5.0f, 0.0f);
}

base::math::Vector3 fn_71009e0ec8(UnkCastMover_l9e0ec8* self, const base::math::Vector3* pos, f32 distance,
                                  bool* out_hit, UnkCastHit_l9e0ec8* out_info) {
    base::math::Vector3 result = *pos;
    UnkGameManagerSub_0x608* collision = g_unk_7101d47310->field_0x608;
    if (!collision)
        return result;
    UnkTree* tree = static_cast<UnkTree*>(collision->field_0x820);

    UnkCastCollider_l9e0ec8* collider = GetCollider(self);
    if (!collider) {
        self->vt->vf_0x288(self);
        collider = GetCollider(self);
    }

    base::math::Matrix44 xf;
    base::math::CopyMatrix(&xf, *collider->vt->vf_0x70(collider));
    base::math::Vector3 origin = Raised(*pos);
    xf.m[3] = origin.x;
    xf.m[7] = origin.y;
    xf.m[11] = origin.z;
    CVector2D sweep = {0.0f, -distance};

    UnkCastQuery_l9e0ec8 query;
    bool hit = false;
    if (SweepShapeAgainstCollisionTree(tree, self->mask, collider->shape, reinterpret_cast<const UnkMtx44*>(&xf),
                                       reinterpret_cast<const Vec2*>(&sweep), &query, false)) {
        result = Raised(*pos) + base::math::Vector3(sweep.x, sweep.y, 0.0f) * query.hit.fraction;
        hit = true;
        if (out_info)
            *out_info = query.hit;
    }
    if (out_hit)
        *out_hit = hit;
    return result;
}
