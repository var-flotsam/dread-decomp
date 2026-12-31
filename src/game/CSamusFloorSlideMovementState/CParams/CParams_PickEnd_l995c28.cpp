// build-flags: debug-info
// The CSamusFloorSlideMovementState::CParams unit: picks how the floor slide ends, 0 while it goes on. Sweeps the
// slide's capsule ahead for a wall (2, or 1 when it is near) or a slope to stand on (4), checks whether there is
// room to stand up past the slide's end (3), and otherwise ends it when the slide's distance has run out (1).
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
#include "game/CInventoryComponent.h"
#include "game/CMovementComponent.h"
#include "game/CPlayerInfo.h"
#include "game/CSamusFloorSlideMovementState/CParams.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkSegmentHit_ld5b268.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU365.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "game/logic/collision/CCapsuleShape2D.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCharClassTweakFloorSlideEndActionTrack.h"
#include "reflected/CSamusMovement/CTunableSamusMovement.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkFloorSlide_l992c0c;
struct UnkInventory;
struct UnkPlayer;

bool fn_7100301be4(char* abilities, char* tile, char* hit);

// A capsule's dimensions.
struct UnkCapsuleDims_l995c28 {
    f32 center_x;
    f32 center_y;
    f32 half_height;
    f32 radius;

    UnkCapsuleDims_l995c28() {}
    UnkCapsuleDims_l995c28(const CVector2D& center, f32 half_height, f32 radius)
        : center_x(center.x), center_y(center.y), half_height(half_height), radius(radius) {}
};

// A capsule collision shape (0xc0 bytes); slot 16 recomputes it after its dimensions change.
struct UnkSlideCapsule_l995c28 {
    void** vtable;
    u8 pad_0x8[0xa8 - 0x8];
    UnkCapsuleDims_l995c28 dims;  // 0xa8
    u8 pad_0xb8[0x8];

    UnkSlideCapsule_l995c28() { fn_7100d5ff7c(this); }
    explicit UnkSlideCapsule_l995c28(const UnkCapsuleDims_l995c28& dims) { fn_7100d5ffb4(this, &dims); }
    ~UnkSlideCapsule_l995c28() { fn_7100d6006c(this); }
    void Update() { reinterpret_cast<void (*)(UnkSlideCapsule_l995c28*)>(vtable[16])(this); }
    void SetDims(const CVector2D& center, f32 half_height, f32 radius) {
        dims.center_x = center.x;
        dims.center_y = center.y;
        dims.half_height = half_height;
        dims.radius = radius;
        Update();
    }
    UnkShape* Shape() { return reinterpret_cast<UnkShape*>(this); }
};

// The closest hit of a sweep.
struct UnkSlideQuery_l995c28 {
    void** vtable;
    UnkHit_ld5b268 hit;  // 0x8
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;  // 0x58
    u64 field_0x68;

    explicit UnkSlideQuery_l995c28(CVector3D from) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin = from;
        field_0x68 = 0;
    }
    ~UnkSlideQuery_l995c28() { vtable = g_unk_7101a20ed8 + 2; }
};

struct UnkSlideBody_l995c28 {
    void** vtable;

    s32 GetKind() { return reinterpret_cast<s32 (*)(UnkSlideBody_l995c28*)>(vtable[3])(this); }
};

struct UnkSlideCollider_l995c28 {
    u8 pad_0x0[0x10];
    ReflectedObject* component;  // 0x10
    u8 pad_0x18[0x158 - 0x18];
    UnkSlideBody_l995c28* body;  // 0x158
};

struct UnkSlideAimHolder_l995c28 {
    u8 pad_0x0[0x360];
    bool field_0x360;
};

struct UnkSlideOwner_l995c28 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x220 - 0x38 - sizeof(Transform)];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x270 - 0x228];
    UnkInventory* inventory;  // 0x270
    u8 pad_0x278[0x2a0 - 0x278];
    UnkCollisionContainer* collision;  // 0x2a0
    u8 pad_0x2a8[0x2b0 - 0x2a8];
    UnkSlideAimHolder_l995c28* aim_holder;  // 0x2b0
    u8 pad_0x2b8[0x2e0 - 0x2b8];
    char* abilities;  // 0x2e0
};
static_assert(__builtin_offsetof(UnkSlideOwner_l995c28, abilities) == 0x2e0, "layout");

struct UnkSlideMovement_l995c28 {
    u8 pad_0x0[0x154];
    Vector3 direction;  // 0x154
    u8 pad_0x160[0x3cc - 0x160];
    u32 mask;  // 0x3cc
};

struct UnkFloorSlide_l995c28 {
    void** vtable;
    u8 pad_0x8[0x30 - 0x8];
    UnkSlideOwner_l995c28* owner;        // 0x30
    UnkSlideMovement_l995c28* movement;  // 0x38
    u8 pad_0x40[0x18c - 0x40];
    f32 center_height;  // 0x18c
    f32 height;         // 0x190
    f32 radius;         // 0x194
    s32 state;          // 0x198
    f32 distance;       // 0x19c
    u8 pad_0x1a0[0x1b4 - 0x1a0];
    f32 field_0x1b4;
    u8 pad_0x1b8[0x1c4 - 0x1b8];
    bool field_0x1c4;
    f32 field_0x1c8;
    f32 field_0x1cc;
    f32 field_0x1d0;
    f32 field_0x1d4;

    // Whether there is room for the body where it is.
    bool HasRoom(bool unused, bool skip_second, const Vector3* at) {
        return reinterpret_cast<bool (*)(UnkFloorSlide_l995c28*, bool, bool, const Vector3*)>(vtable[0x130 / 8])(
            this, unused, skip_second, at);
    }
};
static_assert(__builtin_offsetof(UnkFloorSlide_l995c28, field_0x1d4) == 0x1d4, "layout");


// The game manager's bytes read here.
struct UnkSlideGate_l995c28 {
    u8 pad_0x0[0xc4];
    u8 field_0xc4;
    u8 pad_0xc5;
    u8 field_0xc6;
    u8 pad_0xc7;
    u32 field_0xc8;
    u8 pad_0xcc[0x40];
    u8 field_0x10c;
    u8 pad_0x10d[0x13c - 0x10d];
    u8 field_0x13c;

    // Unless it is active and gated, the gate (+0xc6) decides.
    bool IsOpen() const {
        if ((field_0xc8 || field_0x10c) && field_0xc4)
            return field_0xc6 != 0;
        return true;
    }
};

static inline const UnkSlideGate_l995c28* Gate() {
    return reinterpret_cast<const UnkSlideGate_l995c28*>(g_unk_7101d47310);
}

static inline bool IsPlayerInOtherState() {
    return fn_7100df5874(reinterpret_cast<UnkPlayer*>(g_unk_7101d47310));
}

// The property's qualified id, built on first use.
static inline const CGameBBPropID& Qid_l995c28(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

static inline const CCharClassTweakFloorSlideEndActionTrack* EndTrack(const UnkTrackQuery& query) {
    return static_cast<const CCharClassTweakFloorSlideEndActionTrack*>(query.result);
}

static inline bool HasAction(const UnkTrackQuery& query) {
    return EndTrack(query)->sAction.data != &g_string_pool->empty;
}

static inline f32 Sign(f32 v) {
    return (v > 0.0f) - (v < 0.0f);
}

static inline f32 Dot(const UnkHitVec_ld5b268& a, const CVector3D& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static inline Vector3 Scaled(f32 scale, const Vector3& v) {
    return Vector3(scale * v.x, scale * v.y, scale * v.z);
}

static inline Vector3 Forward(const base::math::Matrix44& xf) {
    return Vector3(xf.m[2], xf.m[6], xf.m[10]);
}

static inline UnkSlideCollider_l995c28* Collider(const UnkHit_ld5b268& hit) {
    return reinterpret_cast<UnkSlideCollider_l995c28*>(reinterpret_cast<const WeakHandle*>(hit.object.ptr)->target);
}

// Whether what was hit is a tile that the player's abilities break.
static inline bool IsBreakableTile(UnkFloorSlide_l995c28* self, UnkHit_ld5b268& hit) {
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

// Outside state 2 and without a track, neither the sweeps nor the check after them are made.
enum UnkSweeps_l995c28 { kSweepsNone, kSweepsSkipped, kSweepsMade };

static inline UnkSweeps_l995c28 SweepsFor(s32 state, const UnkTrackQuery& query) {
    if (state != 2) {
        if (!query.result)
            return kSweepsNone;
        return HasAction(query) ? kSweepsMade : kSweepsSkipped;
    }
    return !query.result || HasAction(query) ? kSweepsMade : kSweepsSkipped;
}

s32 fn_7100995c28(UnkFloorSlide_l992c0c* slide, s32) {
    UnkFloorSlide_l995c28* self = reinterpret_cast<UnkFloorSlide_l995c28*>(slide);
    if (self->state != 1 && self->state != 2)
        return 0;

    f32 reach = fn_71010d1598(reinterpret_cast<UnkGroundPlayer_b52*>(self->movement)) ? 130.0f : 110.0f;
    bool has_morph_ball = fn_71011428bc(self->owner->inventory, Qid_l995c28(g_unk_717275a8d8));
    UnkTrackQuery query;
    query.cls = fn_7100d30548();
    query.result = nullptr;
    query.value = -1.0f;
    fn_710117b08c(self->owner->animation, &query);

    s32 result = 0;
    UnkSweeps_l995c28 sweeps = SweepsFor(self->state, query);
    if (sweeps == kSweepsMade) {
        if (fn_7100f0e228(reinterpret_cast<char*>(g_unk_7101d47310->field_0x38)) || Gate()->field_0x13c)
            return 1;
        UnkGameManagerSub_0x608* sub = g_unk_7101d47310->field_0x608;
        UnkTree* tree = sub ? static_cast<UnkTree*>(sub->field_0x820) : nullptr;
        UnkSlideCollider_l995c28* collider =
            tree ? reinterpret_cast<UnkSlideCollider_l995c28*>(fn_71008640a4(self->owner->collision, &g_unk_717273b7c0))
                 : nullptr;
        if (collider && collider->body && collider->body->GetKind() == 8) {
            Vector3 position = self->owner->xform.GetTranslation();
            position.y = position.y + self->center_height - self->height * 0.5f;
            UnkSlideCapsule_l995c28 capsule;
            capsule.SetDims(CVector2D{0.0f, 0.0f}, 0.0f, self->radius);
            fn_7100d60184(&capsule, 0.999f);

            Vector3 direction = Forward(self->owner->xform.GetMatrix());
            if (fn_71010d1598(reinterpret_cast<UnkGroundPlayer_b52*>(self->movement)))
                direction = RotateVec3AboutZ(
                    self->movement->direction,
                    !(self->owner->xform.GetMatrix().m[2] < 0.0f) ? -1.57079637f : 1.57079637f);

            UnkMatrix44_7100078c9c xf = BuildTranslationMatrixFromVec3(position);
            CVector2D delta;
            {
                Vector3 step = Scaled(reach, direction);
                fn_710007b430(&delta, reinterpret_cast<const CVector3D*>(&step));
            }
            UnkSlideQuery_l995c28 ahead(reinterpret_cast<const CVector3D&>(position));
            if (SweepShapeAgainstCollisionTree(tree, self->movement->mask, capsule.Shape(), Mtx(xf), Delta(delta),
                                               &ahead, false) &&
                !IsBreakableTile(self, ahead.hit)) {
                f32 wall = fabsf(Dot(ahead.hit.normal, CVector3D{1.0f, 0.0f, 0.0f}));
                f32 ceiling = Dot(ahead.hit.normal, CVector3D{0.0f, -1.0f, 0.0f});
                bool solid = true;
                if (ceiling < -0.98f || wall > 0.98f) {
                    // A smaller capsule, put a little ahead.
                    UnkSlideCapsule_l995c28 small;
                    CVector2D center;
                    {
                        Vector3 offset = Scaled(self->radius, self->movement->direction);
                        offset = offset * 0.3f;
                        fn_710007b430(&center, reinterpret_cast<const CVector3D*>(&offset));
                    }
                    small.SetDims(center, 0.0f, self->radius * 0.7f);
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
                        if (query.result && !(EndTrack(query)->fMaxDistanceToCollision >= 0.0f)) {
                            result = wall > 0.98f ? 2 : 1;
                        } else if (query.result && fabsf(ahead.hit.point.x - position.x) <=
                                                       EndTrack(query)->fMaxDistanceToCollision) {
                            result = 1;
                        } else {
                            bool goes_on = self->state != 2 || wall > 0.98f;
                            result = goes_on ? (self->state == 2 ? 2 : 0) : 1;
                            bool is_no_floor = !(ceiling < -0.98f);
                            if (!(goes_on || is_no_floor))
                                result = self->HasRoom(false, false, nullptr) ? 4 : 0;
                        }
                    }
                }
            }
        }
    }
    if (sweeps != kSweepsNone && (result != 0 || query.result))
        return result;

    if (self->field_0x1c4 && has_morph_ball && self->field_0x1b4 >= 0.0f) {
        f32 facing = self->owner->xform.GetMatrix().m[2];
        const CSamusMovement::CTunableSamusMovement& tunable =
            reinterpret_cast<const CSamusMovement::CTunableSamusMovement&>(g_tunable_samus_movement);
        f32 ahead = IsPlayerInOtherState() ? tunable.fFloorSlideSpeedBoosterMinTunnelDistanceToExit
                                           : tunable.fFloorSlideMinTunnelDistanceToExit;
        f32 slid = IsPlayerInOtherState()
                       ? tunable.fFloorSlideSpeedBoosterDistance - self->field_0x1d0 - self->field_0x1d4
                       : tunable.fFloorSlideDistance - self->field_0x1c8 - self->field_0x1cc;
        if (self->field_0x1b4 >= 0.0f)
            slid -= 50.0f;
        f32 left = self->distance - slid;
        Vector3 back = Vector3(1.0f, 0.0f, 0.0f) * left * Sign(facing);
        UnkSlideCapsule_l995c28 capsule(
            UnkCapsuleDims_l995c28(CVector2D{0.0f, 0.0f}, self->height * 0.5f, self->radius));
        fn_7100d60184(&capsule, 0.999f);
        UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
        u32 mask = self->movement->mask;
        Vector3 offset(ahead * Sign(self->owner->xform.GetMatrix().m[2]), self->center_height, 0.0f);
        Vector3 at = self->owner->xform.GetTranslation() + offset - back;
        if (QueryCollisionTreeForTransformedShapeOverlaps(tree, mask, capsule.Shape(),
                                                          Mtx(BuildTranslationMatrixFromVec3(at)), nullptr, 0)) {
            f32 size = fn_7100d60238(&capsule) * 2.0f + fn_7100d60230(&capsule) * 2.0f;
            offset = offset + Vector3(0.0f, -1.0f, 0.0f) * size;
            at = self->owner->xform.GetTranslation() + offset - back;
            result = QueryCollisionTreeForTransformedShapeOverlaps(tree, mask, capsule.Shape(),
                                                                   Mtx(BuildTranslationMatrixFromVec3(at)), nullptr, 0)
                         ? 3
                         : 0;
        }
    }
    if (result != 0)
        return result;

    UnkSlideOwner_l995c28* owner = self->owner;
    if (owner->aim_holder && owner->aim_holder->field_0x360) {
        bool below = !(self->field_0x1b4 >= 0.0f);
        if (has_morph_ball || below)
            return below ? 1 : 3;
    }
    if (self->field_0x1c4 && self->field_0x1b4 < 0.0f)
        return 1;
    if (!Gate()->IsOpen())
        return reinterpret_cast<UnkSlideOwner_l995c28*>(fn_7100dec788(g_unk_7101d47310)) == owner;
    return 0;
}
