// The CSamusFloorSlideMovementState::CParams unit: whether the floor slide runs into a wall ahead (2, with the
// distance to it stored, or 0). Sweeps the slide's capsule ahead, unless the movement has no target or the owner is
// turning.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CBreakableTileGroup.h"
#include "game/CMovementComponent.h"
#include "game/CSamusFloorSlideMovementState/CParams.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManager.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkSegmentHit_ld5b268.h"
#include "game/UnkTU365.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "game/logic/collision/CCapsuleShape2D.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkFloorSlide_l994150;

bool fn_7100301be4(char* abilities, char* tile, char* hit);

// A capsule's dimensions.
struct UnkCapsuleDims_l995690 {
    f32 center_x;
    f32 center_y;
    f32 half_height;
    f32 radius;
};

// A capsule collision shape (0xc0 bytes); slot 16 recomputes it after its dimensions change.
struct UnkSlideCapsule_l995690 {
    void** vtable;
    u8 pad_0x8[0xa8 - 0x8];
    UnkCapsuleDims_l995690 dims;  // 0xa8
    u8 pad_0xb8[0x8];

    UnkSlideCapsule_l995690() { fn_7100d5ff7c(this); }
    ~UnkSlideCapsule_l995690() { fn_7100d6006c(this); }
    void Update() { reinterpret_cast<void (*)(UnkSlideCapsule_l995690*)>(vtable[16])(this); }
    UnkShape* Shape() { return reinterpret_cast<UnkShape*>(this); }
};

// The closest hit of a sweep.
struct UnkSlideQuery_l995690 {
    void** vtable;
    UnkHit_ld5b268 hit;  // 0x8
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;  // 0x58
    u64 field_0x68;

    explicit UnkSlideQuery_l995690(CVector3D from) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin = from;
        field_0x68 = 0;
    }
    ~UnkSlideQuery_l995690() { vtable = g_unk_7101a20ed8 + 2; }
};

struct UnkSlideBody_l995690 {
    void** vtable;

    s32 GetKind() { return reinterpret_cast<s32 (*)(UnkSlideBody_l995690*)>(vtable[3])(this); }
};

struct UnkSlideCollider_l995690 {
    u8 pad_0x0[0x10];
    ReflectedObject* component;  // 0x10
    u8 pad_0x18[0x158 - 0x18];
    UnkSlideBody_l995690* body;  // 0x158
};

struct UnkSlideOwner_l995690 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x220 - 0x38 - sizeof(Transform)];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x2a0 - 0x228];
    UnkCollisionContainer* collision;  // 0x2a0
    u8 pad_0x2a8[0x2e0 - 0x2a8];
    char* abilities;  // 0x2e0
};
static_assert(__builtin_offsetof(UnkSlideOwner_l995690, abilities) == 0x2e0, "layout");

struct UnkSlideMovement_l995690 {
    u8 pad_0x0[0x128];
    WeakHandle* target;  // 0x128
    u8 pad_0x130[0x154 - 0x130];
    Vector3 direction;  // 0x154
    u8 pad_0x160[0x3cc - 0x160];
    u32 mask;  // 0x3cc
};

struct UnkFloorSlide_l995690 {
    u8 pad_0x0[0x30];
    UnkSlideOwner_l995690* owner;        // 0x30
    UnkSlideMovement_l995690* movement;  // 0x38
    u8 pad_0x40[0x18c - 0x40];
    f32 center_height;  // 0x18c
    f32 height;         // 0x190
    f32 radius;         // 0x194
};
static_assert(__builtin_offsetof(UnkFloorSlide_l995690, radius) == 0x194, "layout");

static inline f32 Dot(const UnkHitVec_ld5b268& a, const CVector3D& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static inline Vector3 Forward(const base::math::Matrix44& xf) {
    return Vector3(xf.m[2], xf.m[6], xf.m[10]);
}

static inline UnkSlideCollider_l995690* Collider(const UnkHit_ld5b268& hit) {
    return reinterpret_cast<UnkSlideCollider_l995690*>(reinterpret_cast<const WeakHandle*>(hit.object.ptr)->target);
}

// Whether what was hit is a tile that the player's abilities break.
static inline bool IsBreakableTile(UnkFloorSlide_l995690* self, UnkHit_ld5b268& hit) {
    ReflectedObject* group = Collider(hit)->component;
    if (!group || !fn_710009d50c(group->refl_GetDynamicClass(), fn_7100ca0484()))
        return false;
    UnkQueryObj* tile = fn_7100ca2048(group, &hit.point, 1);
    return tile && fn_7100301be4(self->owner->abilities, reinterpret_cast<char*>(tile), reinterpret_cast<char*>(&hit));
}

static inline const UnkMtx44* Mtx(const UnkMatrix44_7100078c9c& xf) {
    return reinterpret_cast<const UnkMtx44*>(&xf);
}

static inline const Vec2* Delta(const CVector2D& delta) {
    return reinterpret_cast<const Vec2*>(&delta);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
s32 fn_7100995690(UnkFloorSlide_l994150* slide, f32* distance, s32) {
    UnkFloorSlide_l995690* self = reinterpret_cast<UnkFloorSlide_l995690*>(slide);
    if (!self->movement->target || !self->movement->target->target)
        return 0;
    if (fn_710117b348(self->owner->animation, fn_7100d2b3a8()))
        return 0;

    f32 reach = fn_71010d1598(reinterpret_cast<UnkGroundPlayer_b52*>(self->movement)) ? 130.0f : 110.0f;
    s32 result = 0;
    UnkGameManagerSub_0x608* sub = g_unk_7101d47310->field_0x608;
    UnkTree* tree = sub ? static_cast<UnkTree*>(sub->field_0x820) : nullptr;
    UnkSlideCollider_l995690* collider =
        tree ? reinterpret_cast<UnkSlideCollider_l995690*>(fn_71008640a4(self->owner->collision, &g_unk_717273b7c0))
             : nullptr;
    if (collider && collider->body && collider->body->GetKind() == 8) {
        Vector3 position = self->owner->xform.GetTranslation();
        position.y = position.y + self->center_height - self->height * 0.5f;
        UnkSlideCapsule_l995690 capsule;
        capsule.dims = UnkCapsuleDims_l995690{0.0f, 0.0f, 0.0f, self->radius};
        capsule.Update();
        fn_7100d60184(&capsule, 0.999f);

        Vector3 direction;
        direction = Forward(self->owner->xform.GetMatrix());
        if (fn_71010d1598(reinterpret_cast<UnkGroundPlayer_b52*>(self->movement)))
            direction = RotateVec3AboutZ(self->movement->direction,
                                         !(self->owner->xform.GetMatrix().m[2] < 0.0f) ? -1.57079637f : 1.57079637f);

        UnkMatrix44_7100078c9c xf = BuildTranslationMatrixFromVec3(position);
        CVector2D delta;
        {
            Vector3 step = direction * reach;
            fn_710007b430(&delta, reinterpret_cast<const CVector3D*>(&step));
        }
        UnkSlideQuery_l995690 ahead(reinterpret_cast<const CVector3D&>(position));
        if (SweepShapeAgainstCollisionTree(tree, self->movement->mask, capsule.Shape(), Mtx(xf), Delta(delta), &ahead,
                                           false) &&
            !IsBreakableTile(self, ahead.hit)) {
            f32 wall = fabsf(Dot(ahead.hit.normal, CVector3D{1.0f, 0.0f, 0.0f}));
            f32 ceiling = Dot(ahead.hit.normal, CVector3D{0.0f, -1.0f, 0.0f});
            bool solid = true;
            if (ceiling < -0.98f || wall > 0.98f) {
                // A smaller capsule, put a little ahead.
                UnkSlideCapsule_l995690 small;
                CVector2D center;
                {
                    Vector3 offset = self->movement->direction;
                    offset = offset * self->radius * 0.3f;
                    fn_710007b430(&center, reinterpret_cast<const CVector3D*>(&offset));
                }
                f32 small_radius = self->radius * 0.7f;
                small.dims = UnkCapsuleDims_l995690{center.x, center.y, 0.0f, small_radius};
                small.Update();
                UnkMatrix44_7100078c9c small_xf = BuildTranslationMatrixFromVec3(
                    Vector3(small.dims.center_x, small.dims.center_y, 0.0f) + position);
                solid = SweepShapeAgainstCollisionTree(tree, self->movement->mask, small.Shape(), Mtx(small_xf),
                                                       Delta(delta), nullptr, false);
            }
            if (solid) {
                bool ends_slide = !(ceiling > 0.02f);
                if (wall > 0.98f) {
                    // The floor right before the wall.
                    Vector3 before_wall = reinterpret_cast<const Vector3&>(ahead.hit.point);
                    before_wall = before_wall - direction * self->radius;
                    UnkMatrix44_7100078c9c floor_xf = BuildTranslationMatrixFromVec3(before_wall);
                    f32 drop = -(self->radius + self->height);
                    CVector2D down = {0.0f, drop};
                    ends_slide &= SweepShapeAgainstCollisionTree(tree, self->movement->mask, capsule.Shape(),
                                                                 Mtx(floor_xf), Delta(down), nullptr, false);
                }
                if (ends_slide && (ahead.hit.flags & 0x10)) {
                    result = wall > 0.98f ? 2 : 0;
                    if (result == 2)
                        *distance = fabsf(ahead.hit.point.x - position.x);
                }
            }
        }
    }
    return result;
}
