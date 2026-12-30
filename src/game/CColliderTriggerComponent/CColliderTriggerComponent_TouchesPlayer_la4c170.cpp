// CColliderTriggerComponent's unit (tools/tu_map.py unit 1564): whether the trigger's shape (+0x58) touches the
// player's shape named `name` (the player's own shape for the empty id); the contact point goes to `point`.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/global/CStrId.h"
#include "game/CCharacterMovement.h"
#include "game/UnkBvhBox.h"
#include "game/UnkCollider.h"
#include "game/UnkColliderBounds.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManager.h"
#include "game/UnkObject_7101a22c60.h"
#include "game/UnkShapeTestResult.h"
#include "game/UnkTU2509.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU365.h"
#include "game/logic/collision/CCollider.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "types.h"

static inline bool Overlaps(const UnkBvhBox& a, const UnkCollider& b) {
    if (!(b.maxX >= a.minX))
        return false;
    f32 top = b.maxY;
    f32 left = b.minX;
    f32 bottom = b.minY;
    return (bottom <= a.maxY) & ((top >= a.minY) & (left <= a.maxX));
}

static inline bool IsHit(const UnkColliderResult& result) {
    return reinterpret_cast<const UnkShapeTestResult&>(result).hit;
}

struct UnkTriggerPlayerBody_la4c170 {
    void** vtable;

    UnkCollider* vf_0x3a8() {
        return reinterpret_cast<UnkCollider* (*)(UnkTriggerPlayerBody_la4c170*)>(vtable[0x3a8 / 8])(this);
    }
};

struct UnkTriggerPlayer_la4c170 {
    u8 pad_0x0[0x200];
    UnkTriggerPlayerBody_la4c170* body;  // 0x200
    u8 pad_0x208[0x98];
    UnkCollisionContainer* collision;  // 0x2a0
};

struct UnkColliderTrigger_la4c170 {
    u8 pad_0x0[0x58];
    UnkCollider* collider;  // 0x58
};

bool fn_7100a5f3a8(UnkColliderTrigger_la4c170* self);

static inline UnkShapeTester_A5_b68* Tester() {
    if (!g_unk_71726a47a0) {
        UnkShapeTester_A5_b68* t = static_cast<UnkShapeTester_A5_b68*>(AllocateObject(8, 0x3f));
        fn_7100d5134c(t);
        g_unk_71726a47a0 = t;
    }
    return g_unk_71726a47a0;
}

static inline base::math::Matrix44 Transform(UnkCollider* shape) {
    return fn_7100d36a2c(reinterpret_cast<UnkShape*>(shape));
}

// The shape test with both transforms given as matrices.
static inline UnkColliderResult TestShapes(UnkShapeTester_A5_b68* tester, void* owner,
                                           const base::math::Matrix44& transform, void* other,
                                           const base::math::Matrix44& other_transform,
                                           UnkObject_7101a22c60* contact) {
    return fn_7100d51368(tester, owner, const_cast<base::math::Matrix44*>(&transform), other, other_transform,
                         reinterpret_cast<UnkShapeFilter_ovb0107*>(contact), 0);
}

bool fn_7100a4c170(UnkColliderTrigger_la4c170* self, const base::global::CStrId* name,
                   f32* point) {
    UnkTriggerPlayer_la4c170* player =
        reinterpret_cast<UnkTriggerPlayer_la4c170*>(fn_7100dec788(g_unk_7101d47310));
    if (!player)
        return false;
    UnkCollider* other;
    if (!(*name == g_empty_str_id)) {
        other = reinterpret_cast<UnkCollider*>(fn_71008640a4(player->collision, name));
    } else {
        UnkTriggerPlayerBody_la4c170* body = player->body;
        if (fn_7100a5f3a8(self))
            other = body->vf_0x3a8();
        else
            other = reinterpret_cast<UnkCollider*>(fn_7100976588(reinterpret_cast<UnkFlagged*>(body)));
    }
    if (other) {
        const UnkCollider& own = UnkColliderWithBounds(self->collider);
        UnkBvhBox a = {own.minX, own.minY, own.maxX, own.maxY};
        if (Overlaps(a, UnkColliderWithBounds(other))) {
            UnkObject_7101a22c60 contact;
            UnkShapeTester_A5_b68* tester = Tester();
            UnkColliderResult result = TestShapes(tester, self->collider->owner, Transform(self->collider),
                                                  other->owner, Transform(other), &contact);
            if (IsHit(result)) {
                if (point) {
                    point[0] = contact.field_0xc.x;
                    point[1] = contact.field_0xc.y;
                    point[2] = contact.field_0xc.z;
                }
                return true;
            }
        }
    }
    return false;
}
