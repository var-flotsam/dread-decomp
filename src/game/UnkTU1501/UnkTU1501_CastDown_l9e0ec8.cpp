// Unit 1501 (near CSamusMovement): casts the movement's collision shape downwards from 5 units above `pos`
// and returns where it lands, whether it hit, and the hit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "game/CAbilityShinespark.h"
#include "game/CCharacterMovement.h"
#include "game/UnkCollisionHitAssign.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU365.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "types.h"

using base::math::CVector2D;

struct UnkCastHit_l9e0ec8;

// The hit query the sweep fills.
struct UnkCastQuery_l9e0ec8 {
    void** vtable;
    UnkCollisionHit_7101a20ed8 hit;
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
    auto* out = reinterpret_cast<UnkCollisionHit_7101a20ed8*>(out_info);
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
        if (out)
            AssignCollisionHit(out, &query.hit);
    }
    if (out_hit)
        *out_hit = hit;
    return result;
}
