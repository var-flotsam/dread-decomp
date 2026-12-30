// CAreaFXComponent unit (unit 1263): puts a position at the owner's anchor point, pushes it back along the normal
// of whatever the owner's collision shape hits on the way, and moves the owner there.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/IsNear.h"
#include "base/math/Matrix44.h"
#include "base/RefCounted.h"
#include "game/CAbilityShinespark.h"
#include "game/CCharacterMovement.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkShape.h"
#include "game/UnkTU365.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// The id table seen with the anchor's id.
struct UnkAnchorIdTable_l7feb70 {
    u8 pad_0x0[0xd28];
    base::global::CStrId anchor;  // 0xd28
};

// A counted reference, released when the count drops to zero.
struct UnkHitRef_l7feb70 {
    base::RefCounted* ptr;

    UnkHitRef_l7feb70() : ptr(nullptr) {}
    ~UnkHitRef_l7feb70() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkHitVec_l7feb70 {
    f32 x, y, z;
    UnkHitVec_l7feb70() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct UnkHit_l7feb70 {
    UnkHitRef_l7feb70 object;
    UnkHitRef_l7feb70 field_0x8;
    s32 id;
    UnkHitVec_l7feb70 point;
    UnkHitVec_l7feb70 field_0x20;
    UnkHitVec_l7feb70 normal;
    f32 fraction;
    u32 flags;
    u32 field_0x40;

    UnkHit_l7feb70() : id(-1), fraction(0), flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkHit_l7feb70) == 0x48, "UnkHit_l7feb70 layout");

struct UnkSweepQuery_l7feb70 {
    void** vtable;
    UnkHit_l7feb70 hit;
    bool field_0x50;

    UnkSweepQuery_l7feb70() {
        vtable = g_unk_7101a23590 + 2;
        field_0x50 = false;
    }
    ~UnkSweepQuery_l7feb70() { vtable = g_unk_7101a20ed8 + 2; }
};

struct UnkCollider_l7feb70 {
    u8 pad_0x0[0x3cc];
    u32 mask;  // 0x3cc
};

struct UnkAreaFXAI_l7feb70 {
    u8 pad_0x0[0x16e6];
    bool moved;  // 0x16e6
};

struct UnkAreaFXAnchor_l7feb70 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
};

// The actor's position: the translation of its transform.
inline CVector3D Pos_l7feb70(const UnkActor* actor) {
    return CVector3D{actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

inline CVector3D Scaled_l7feb70(f32 s, const UnkHitVec_l7feb70& v) {
    return CVector3D{s * v.x, s * v.y, s * v.z};
}

inline CVector3D Add_l7feb70(const CVector3D& a, const UnkHitVec_l7feb70& b) {
    return CVector3D{a.x + b.x, a.y + b.y, a.z + b.z};
}

// Asks the model updater for the point of the id table's anchor.
inline bool GetAnchor_l7feb70(void* updater, CVector3D* out) {
    const UnkAnchorIdTable_l7feb70& ids = reinterpret_cast<const UnkAnchorIdTable_l7feb70&>(GameManagerIdTable());
    const u64 id = ids.anchor.data->Key();
    return fn_710117364c(updater, &id, reinterpret_cast<UnkGrappleAnswer_b50*>(out));
}

void fn_71007feb70(UnkAreaFXAnchor_l7feb70* self, CVector3D* pos) {
    void* updater = self->owner->field_0x228;
    UnkCollider_l7feb70* collider = static_cast<UnkCollider_l7feb70*>(self->owner->field_0x218);
    *pos = Pos_l7feb70(self->owner);
    if (!updater)
        return;

    const bool found = GetAnchor_l7feb70(updater, pos);
    if (!collider || !found)
        return;
    UnkShape* body = fn_7100976588(reinterpret_cast<UnkFlagged*>(collider));
    if (!body)
        return;
    UnkGameManagerSub_0x608* collision = g_unk_7101d47310->field_0x608;
    if (!collision)
        return;
    UnkTree* tree = static_cast<UnkTree*>(collision->field_0x820);
    if (!tree)
        return;
    UnkShape* shape = reinterpret_cast<UnkShape*>(body->field_0x158);
    if (!shape)
        return;

    u32 mask = collider->mask;
    CVector2D delta;
    {
        CVector3D offset = *pos - Pos_l7feb70(self->owner);
        fn_710007b430(&delta, &offset);
    }

    UnkSweepQuery_l7feb70 query;
    const base::math::Matrix44& xf =
        fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38));
    if (SweepShapeAgainstCollisionTree(tree, mask, shape, reinterpret_cast<const UnkMtx44*>(&xf),
                                       reinterpret_cast<const Vec2*>(&delta), &query, false)) {
        const f32 distance = fn_7100977b20(collider);
        *pos = Add_l7feb70(Scaled_l7feb70(distance, query.hit.normal), query.hit.point);
        pos->z = self->owner->field_0x64;
    }

    UnkActor* owner = self->owner;
    if (IsNear(owner->field_0x44, pos->x)) {
        const f32 y = owner->field_0x54;
        const f32 z = owner->field_0x64;
        if (IsNear(y, pos->y) && IsNear(z, pos->z))
            return;
    }
    if (UnkAreaFXAI_l7feb70* ai = static_cast<UnkAreaFXAI_l7feb70*>(owner->field_0x240))
        ai->moved = true;
    self->owner->vf_0xd0(reinterpret_cast<const base::math::Vector3*>(pos), true);
}
