// The CSamusGroundMovementState::CParams unit: whether Samus runs into a wall that they can get over (nothing in the
// way above it, something to stand on past it), with the distance to it stored.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CBreakableTileGroup.h"
#include "game/CFrozenComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2689.h"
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

bool fn_7100301be4(char* abilities, char* tile, char* hit);

// CPlayerMovement's tunable as read here.
struct UnkParkourTunable_l99df18 {
    u8 pad_0x0[0x3e];
    bool enabled;  // 0x3e
    u8 pad_0x3f;
    f32 reach;        // 0x40
    f32 water_reach;  // 0x44

    f32 Reach(bool in_water) const {
        const f32 wet = water_reach;
        const f32 dry = reach;
        return in_water ? wet : dry;
    }
};

struct UnkParkourGame_l99df18 {
    u8 pad_0x0[0x13c];
    bool field_0x13c;
};

// The collider's shape.
struct UnkShape_l99df18 {
    void** vtable;

    u32 GetType() { return reinterpret_cast<u32 (*)(UnkShape_l99df18*)>(vtable[0x18 / 8])(this); }
    Vector3 GetOffset() { return reinterpret_cast<Vector3 (*)(UnkShape_l99df18*)>(vtable[0x68 / 8])(this); }
};

// A capsule shape built on the stack; slot 16 recomputes it after its dimensions change.
struct UnkCapsule_l99df18 {
    void** vtable;
    u8 pad_0x8[0xa8 - 0x8];
    f32 center_x;     // 0xa8
    f32 center_y;     // 0xac
    f32 half_length;  // 0xb0
    f32 radius;       // 0xb4
    u8 pad_0xb8[0x8];

    UnkCapsule_l99df18() { fn_7100d5ff7c(this); }
    ~UnkCapsule_l99df18() { fn_7100d6006c(this); }
    // Sets the capsule's length and radius about its centre and rebuilds it.
    void Set(f32 length, f32 r) {
        const f32 half = length * 0.5f;
        center_x = 0.0f;
        center_y = 0.0f;
        half_length = half;
        radius = r;
        reinterpret_cast<void (*)(UnkCapsule_l99df18*)>(vtable[16])(this);
    }
    UnkShape* Shape() { return reinterpret_cast<UnkShape*>(this); }
};
static_assert(sizeof(UnkCapsule_l99df18) == 0xc0, "layout");

struct UnkBody_l99df18 {
    u8 pad_0x0[0x244];
    Vector3 velocity;  // 0x244
};

struct UnkActor_l99df18 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0x54 - 0x48];
    f32 y;  // 0x54
    u8 pad_0x58[0x64 - 0x58];
    f32 z;  // 0x64
    u8 pad_0x68[0x2c8 - 0x68];
    UnkFrostbiteComponent* frozen;  // 0x2c8
    u8 pad_0x2d0[0x2e0 - 0x2d0];
    char* abilities;  // 0x2e0
    u8 pad_0x2e8[0x2f0 - 0x2e8];
    UnkBody_l99df18* body;  // 0x2f0

    Vector3 Position() const { return Vector3(x, y, z); }
};

struct UnkCollisionComponent_l99df18 {
    u8 pad_0x0[0x30];
    UnkActor_l99df18* actor;  // 0x30
};

// What a hit's handle refers to.
struct UnkCollider_l99df18 {
    u8 pad_0x0[0x10];
    ReflectedObject* component;  // 0x10
    u8 pad_0x18[0x158 - 0x18];
    UnkShape_l99df18* shape;  // 0x158
};

struct UnkHitRef_l99df18 {
    WeakHandle* ptr;

    UnkHitRef_l99df18() : ptr(nullptr) {}
    ~UnkHitRef_l99df18() {
        if (WeakHandle* held = ptr) {
            if (--held->ref_count == 0)
                held->vf_0x10();
        }
    }
};

// What the cast found.
struct UnkCastHit_l99df18 {
    UnkHitRef_l99df18 collider;
    UnkHitRef_l99df18 second;
    s32 index;
    Vector3 point;  // 0x14
    Vector3 field_0x20;
    Vector3 field_0x2c;
    Vector3 field_0x38;

    UnkCastHit_l99df18()
        : index(-1), point(0, 0, 0), field_0x20(0, 0, 0), field_0x2c(0, 0, 0), field_0x38(0, 0, 0) {}
};

struct UnkMovement_l99df18 {
    void** vtable;
    u8 pad_0x8[0x40 - 0x8];
    Vector3 direction;  // 0x40
    u8 pad_0x4c[0x58 - 0x4c];
    Vector3 facing;  // 0x58
};

struct UnkSamusMovement_l99df18 : UnkMovement_l99df18 {
    u8 pad_0x64[0x128 - 0x64];
    WeakHandle* floor;  // 0x128
    u8 pad_0x130[0x3cc - 0x130];
    u32 mask;  // 0x3cc

    UnkCollider_l99df18* GetCollider() {
        return reinterpret_cast<UnkCollider_l99df18* (*)(UnkSamusMovement_l99df18*)>(vtable[0x2a8 / 8])(this);
    }
};

// Casts the capsule from `from` along `dir`.
struct UnkSamusMovement_l9ea3e4;
struct UnkCapsule_l9ea3e4;
struct UnkCastHit_l9ea3e4;
bool fn_71009ed53c(UnkSamusMovement_l9ea3e4* self, const base::math::Vector3* from, const base::math::Vector3* dir,
                   UnkCapsule_l9ea3e4* capsule, UnkCastHit_l9ea3e4* hit, f32 distance);

struct UnkGroundParams_l99df18 {
    u8 pad_0x0[0x30];
    UnkActor_l99df18* actor;        // 0x30
    UnkMovement_l99df18* movement;  // 0x38: Samus's

    UnkSamusMovement_l99df18* SamusMovement() const { return static_cast<UnkSamusMovement_l99df18*>(movement); }
};

static inline UnkCollider_l99df18* Collider(const WeakHandle* handle) {
    return reinterpret_cast<UnkCollider_l99df18*>(handle->target);
}

static inline ReflectedObject* Component(const WeakHandle* handle) {
    return handle && handle->target ? Collider(handle)->component : nullptr;
}

// The actor of a collision component, or null.
static inline UnkActor_l99df18* ActorOf(ReflectedObject* component) {
    if (component && fn_710009d50c(component->refl_GetDynamicClass(), fn_710085fc44()))
        return reinterpret_cast<UnkCollisionComponent_l99df18*>(component)->actor;
    return nullptr;
}

static inline UnkBody_l99df18* BodyOf(ReflectedObject* component) {
    UnkActor_l99df18* actor = ActorOf(component);
    return actor ? actor->body : nullptr;
}

// Whether what was hit is a tile that the player's abilities break.
static inline bool IsBreakableTile(UnkGroundParams_l99df18* self, UnkCastHit_l99df18& hit) {
    ReflectedObject* group = Collider(hit.collider.ptr)->component;
    if (!group || !fn_710009d50c(group->refl_GetDynamicClass(), fn_7100ca0484()))
        return false;
    UnkQueryObj* tile = fn_7100ca2048(group, &hit.point, 1);
    return tile && fn_7100301be4(self->actor->abilities, reinterpret_cast<char*>(tile), reinterpret_cast<char*>(&hit));
}

static inline bool IsAboutZero(f32 v) {
    return v - 0.001f <= 0.0f && v + 0.001f >= 0.0f;
}

static inline bool IsStill(const UnkBody_l99df18* body) {
    return IsAboutZero(body->velocity.x) && IsAboutZero(body->velocity.y) && IsAboutZero(body->velocity.z);
}

static inline const UnkMtx44* Mtx(const UnkMatrix44_7100078c9c& xf) {
    return reinterpret_cast<const UnkMtx44*>(&xf);
}

// A vector's x and y.
struct UnkFlat_l99df18 {
    CVector2D v;

    explicit UnkFlat_l99df18(const Vector3& from) { fn_710007b430(&v, reinterpret_cast<const CVector3D*>(&from)); }
    const Vec2* Delta() const { return reinterpret_cast<const Vec2*>(&v); }
};

bool fn_710099df18(UnkGroundParams_l99df18* self, f32* distance) {
    const UnkParkourTunable_l99df18& tunable = reinterpret_cast<const UnkParkourTunable_l99df18&>(g_tunable_player_movement);
    if (!tunable.enabled)
        return false;

    UnkMovement_l99df18* movement = self->movement;
    const Vector3& direction = movement->direction;
    if (direction.x + 0.1f >= 0.0f && direction.x - 0.1f <= 0.0f)
        return false;
    if (Dot(direction, movement->facing) < 0.0f && fn_71009e1310(movement))
        return false;

    UnkShape_l99df18* shape = self->SamusMovement()->GetCollider()->shape;
    u32 type = shape->GetType();
    if (!shape || type != 8)
        return false;

    UnkCapsule_l99df18 capsule;
    f32 length = fn_7100d60238(shape) * 2.0f;
    f32 radius = fn_7100d60230(shape);
    capsule.Set(length, radius);
    fn_7100d60184(&capsule, 0.999f);

    Vector3 from = self->actor->Position() + shape->GetOffset();
    f32 reach = tunable.Reach(fn_7100df5874(reinterpret_cast<UnkPlayer*>(g_unk_7101d47310)));
    UnkCastHit_l99df18 hit;
    if (!fn_71009ed53c(reinterpret_cast<UnkSamusMovement_l9ea3e4*>(self->SamusMovement()), &from, &direction,
                        reinterpret_cast<UnkCapsule_l9ea3e4*>(&capsule), reinterpret_cast<UnkCastHit_l9ea3e4*>(&hit),
                        reach))
        return false;
    if (IsBreakableTile(self, hit))
        return false;

    // A wall that moves, other than what Samus stands on, is no good.
    if (ReflectedObject* component = Component(hit.collider.ptr)) {
        UnkBody_l99df18* wall = BodyOf(component);
        UnkBody_l99df18* floor = BodyOf(Component(self->SamusMovement()->floor));
        if (floor) {
            if (!wall)
                return false;
            if (wall != floor && !(IsStill(wall) && IsStill(floor)))
                return false;
        } else if (wall && !IsStill(wall)) {
            return false;
        }
    }

    UnkActor_l99df18* actor = ActorOf(Component(hit.collider.ptr));
    UnkFrostbiteComponent* frozen = actor ? actor->frozen : nullptr;
    if (frozen && fn_71007f9f20(frozen) && !fn_71007f9fd0(frozen) &&
        fn_7100df5874(reinterpret_cast<UnkPlayer*>(g_unk_7101d47310)))
        return false;

    // The capsule has to fit above the wall, on the way over it and it has to find ground past it.
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    Vector3 above = Vector3(hit.point.x, 0.0f, hit.point.z) + Vector3(0.0f, 1.0f, 0.0f) * from.y -
                    direction * fn_7100d60230(shape) + Vector3(0.0f, 100.0f, 0.0f);
    if (QueryCollisionTreeForTransformedShapeOverlaps(tree, self->SamusMovement()->mask, capsule.Shape(),
                                                      Mtx(BuildTranslationMatrixFromVec3(above)), nullptr, true))
        return false;
    if (SweepShapeAgainstCollisionTree(tree, self->SamusMovement()->mask, capsule.Shape(),
                                       Mtx(BuildTranslationMatrixFromVec3(above)),
                                       UnkFlat_l99df18(direction * fn_7100d60230(shape) * 2.0f).Delta(), nullptr,
                                       false))
        return false;
    Vector3 past = direction * fn_7100d60230(shape) * 2.0f + above + Vector3(0.0f, -10.0f, 0.0f);
    if (!QueryCollisionTreeForTransformedShapeOverlaps(tree, self->SamusMovement()->mask, capsule.Shape(),
                                                       Mtx(BuildTranslationMatrixFromVec3(past)), nullptr, true))
        return false;
    if (reinterpret_cast<const UnkParkourGame_l99df18*>(g_unk_7101d47310)->field_0x13c)
        return false;

    *distance = Length(Vector3(hit.point.x, 0.0f, hit.point.z) - Vector3(self->actor->x, 0.0f, self->actor->z));
    *distance -= fn_7100d60230(shape);
    return true;
}
