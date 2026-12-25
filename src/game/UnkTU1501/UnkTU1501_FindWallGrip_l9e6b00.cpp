// UnkTU1501 (CSamusMovement's unit): whether the wall the body just hit is one it can cling to (a breakable tile group
// or a movable platform), and where: works the grip position out from the grab animation's motion, checks that the way
// there is clear and stores the grip in the movement.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CBaseObject.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkGameManager.h"
#include "game/UnkStruct_71007142e8.h"
#include "game/UnkTimeline.h"
#include "game/UnkTU1141.h"
#include "game/UnkTU1728.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkMovementOwner_b45a3;
struct UnkSamusMovement_l9eaf78;

struct UnkPlatformComponent_l9e6b00 {
    virtual const base::reflection::CClass* refl_GetDynamicClass() const;
};
struct UnkEntity_l9e6b00 {
    u8 pad_0x0[0x1f0];
    UnkPlatformComponent_l9e6b00* platform;  // 0x1f0
};
struct UnkHitComponent_l9e6b00 {
    virtual const base::reflection::CClass* refl_GetDynamicClass() const;
    u8 pad_0x8[0x30 - 0x8];
    UnkEntity_l9e6b00* entity;  // 0x30
};
struct UnkHitCollider_l9e6b00 {
    u8 pad_0x0[0x10];
    UnkHitComponent_l9e6b00* component;  // 0x10
};
struct UnkHitObject_l9e6b00 {
    u8 pad_0x0[0x10];
    UnkHitCollider_l9e6b00* collider;  // 0x10
};

// A reference to a counted object, assigned out of line.
struct UnkHitRef_l9e6b00 {
    UnkHitObject_l9e6b00* ptr;

    UnkHitRef_l9e6b00& operator=(const UnkHitRef_l9e6b00& other) asm("fn_71002a5d1c");
};

// A collision hit (0x48 bytes): the object hit and a second reference, an id, the point, two normals and flags.
struct UnkHit_l9e6b00 {
    UnkHitRef_l9e6b00 object;
    UnkHitRef_l9e6b00 field_0x8;
    s32 id;              // 0x10
    Vector3 point;       // 0x14
    Vector3 normal;      // 0x20
    Vector3 field_0x2c;  // the surface's own normal
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkHit_l9e6b00& operator=(const UnkHit_l9e6b00& o) {
        if (&o == this)
            return *this;
        object = o.object;
        field_0x8 = o.field_0x8;
        id = o.id;
        point = o.point;
        normal = o.normal;
        field_0x2c = o.field_0x2c;
        field_0x38 = o.field_0x38;
        flags = o.flags;
        field_0x40 = o.field_0x40;
        return *this;
    }
};
static_assert(sizeof(UnkHit_l9e6b00) == 0x48, "");

// The movement step: where it got the body and what it hit.
struct UnkStep_l9e6b00 {
    u8 pad_0x0[0x14];
    Vector3 field_0x14;
    Vector3 field_0x20;
    u8 pad_0x2c[0x38 - 0x2c];
    Vector3 position;  // 0x38
    u8 pad_0x44[0x960 - 0x44];
    UnkHit_l9e6b00 hit;  // 0x960
};
static_assert(__builtin_offsetof(UnkStep_l9e6b00, hit) == 0x960, "layout");

// Where the body clings: the position, the side it looks to and the wall.
struct UnkGrip_l9e6b00 {
    u8 valid;
    Vector3 position;    // 0x4
    Vector3 direction;   // 0x10
    u8 pad_0x1c[0x28 - 0x1c];
    UnkHit_l9e6b00 hit;  // 0x28
};

struct UnkBounds_l9e6b00 {
    CVector3D min;
    CVector3D max;
};
struct UnkCollisionShape_l9e6b00 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual UnkBounds_l9e6b00 GetBounds(const void* transform);  // vf_0x28
    u8 transform[0x40];  // 0x8
};
struct UnkCollider_l9e6b00 {
    u8 pad_0x0[0x158];
    UnkCollisionShape_l9e6b00* shape;  // 0x158
};

struct UnkOwner_l9e6b00 {
    u8 pad_0x0[0x38];
    Transform transform;  // 0x38
    u8 pad_0x94[0x220 - 0x94];
    char* animation;  // 0x220
};

struct UnkMovement_l9e6b00;
struct UnkMovementVtbl_l9e6b00 {
    void* slots_0x0[0x2a8 / 8];
    UnkCollider_l9e6b00* (*vf_0x2a8)(UnkMovement_l9e6b00* self);
};
struct UnkMovement_l9e6b00 {
    UnkMovementVtbl_l9e6b00* vtable;
    u8 pad_0x8[0x30 - 0x8];
    UnkOwner_l9e6b00* owner;  // 0x30
    u8 pad_0x38[0x40 - 0x38];
    f32 side;  // 0x40
    u8 pad_0x44[0x58 - 0x44];
    Vector3 direction;  // 0x58
    u8 pad_0x64[0x78 - 0x64];
    Vector3 velocity;  // 0x78
    u8 pad_0x84[0x3d0 - 0x84];
    u32 field_0x3d0;
    u8 pad_0x3d4[0x51b0 - 0x3d4];
    UnkGrip_l9e6b00 grip;  // 0x51b0
};
static_assert(__builtin_offsetof(UnkMovement_l9e6b00, grip.hit) == 0x51d8, "layout");

struct UnkTileMap_l9e6b00 {
    u8 pad_0x0[0x10];
    UnkHitCollider_l9e6b00* collider;  // 0x10
};
struct UnkScenario_l9e6b00 {
    u8 pad_0x0[0x850];
    UnkTileMap_l9e6b00* tiles;  // 0x850
};

extern const u64 g_unk_710164b488;

bool fn_71010dca80(UnkMovementOwner_b45a3* self, const void* arg);
u64 fn_7101179f38(char* p0, char* p1, u32 p2, u32 p3);
bool fn_71009eaf78(UnkSamusMovement_l9eaf78* self, const u64* key, void* arg, u32 value, const base::math::Vector3* from,
                   base::math::Vector3* out);

// A box's corners without their depth.
struct UnkBox2D_l9e6b00 {
    CVector2D min;
    CVector2D max;

    UnkBox2D_l9e6b00(const UnkBounds_l9e6b00& box) {
        fn_710007b430(&min, &box.min);
        fn_710007b430(&max, &box.max);
    }
};

static inline bool IsNear(f32 value, f32 target, f32 tolerance) {
    return value - tolerance <= target && value + tolerance >= target;
}

static inline bool IsNear(const Vector3& value, const Vector3& target, f32 tolerance) {
    return IsNear(value.x, target.x, tolerance) && IsNear(value.y, target.y, tolerance) &&
           IsNear(value.z, target.z, tolerance);
}

static inline bool IsMovablePlatform(const UnkHitCollider_l9e6b00* collider) {
    const UnkHitComponent_l9e6b00* component = collider->component;
    if (!component || !fn_710009d50c(component->refl_GetDynamicClass(), fn_710085fc44()))
        return false;
    const UnkEntity_l9e6b00* entity = component->entity;
    if (!entity)
        return false;
    const UnkPlatformComponent_l9e6b00* platform = entity->platform;
    return platform && fn_710009d50c(platform->refl_GetDynamicClass(), fn_7100951424());
}

// Whether the body can go the way an animation's motion takes it; where it ends is not asked for.
static inline bool IsMotionClear(UnkMovement_l9e6b00* self, const u64& key, UnkCollisionShape_l9e6b00* shape,
                                 const Vector3& from, Vector3 end) {
    return fn_71009eaf78(reinterpret_cast<UnkSamusMovement_l9eaf78*>(self), &key, shape, self->field_0x3d0, &from,
                         &end);
}

// How far a motion moves its root, turned by an actor's angles.
static inline Vector3 MotionOffset(const UnkStruct_71007142e8& motion, const Vector3& angle) {
    return fn_7100714d78(&motion.xform, reinterpret_cast<const base::math::Matrix44*>(&angle));
}

bool fn_71009e6b00(UnkMovement_l9e6b00* self, UnkStep_l9e6b00* step) {
    const UnkHitObject_l9e6b00* object = step->hit.object.ptr;
    if (!object)
        return false;
    UnkHitCollider_l9e6b00* collider = object->collider;
    if (!collider)
        return false;
    const UnkScenario_l9e6b00* scenario =
        reinterpret_cast<const UnkScenario_l9e6b00*>(g_unk_7101d47310->field_0x608);
    if (!scenario)
        return false;

    UnkGrip_l9e6b00& grip = self->grip;
    const UnkTileMap_l9e6b00* tiles = scenario->tiles;
    const bool holds = (tiles && collider == tiles->collider) ||
                       fn_7100023d00(reinterpret_cast<const UnkCameraCtrl*>(collider->component), fn_7100ca0484()) ||
                       IsMovablePlatform(collider);
    const UnkHit_l9e6b00& hit = step->hit;
    if (holds && self->owner->transform.GetMatrix().m[2] * hit.normal.x > 0.0f &&
        self->direction.x * hit.normal.x > 0.0f &&
        (IsNear(hit.field_0x2c.x, 0.0f, 0.1f) || IsNear(hit.field_0x2c.y, 0.0f, 0.1f)) &&
        !fn_71010dca80(reinterpret_cast<UnkMovementOwner_b45a3*>(self), &hit) &&
        (!(self->velocity.y > 0.0f) || self->side * hit.normal.x >= 0.0f)) {
        const Vector3 velocity = self->velocity;
        const f32 away = (step->field_0x14.x + step->field_0x20.x) * hit.normal.x;
        UnkTimeline* timeline = nullptr;
        if (!(velocity.y > 0.0f) ||hit.normal.y >= -0.9f || away <= 0.0f)
            timeline = reinterpret_cast<UnkTimeline*>(
                fn_7101179f38(self->owner->animation, reinterpret_cast<char*>(0x5184bdea49639a85), 1, 0));
        if (timeline) {
            UnkStruct_71007142e8 motion;
            fn_71007142e8(&motion);
            {
                UnkMotionTracks* tracks = timeline->tracks;
                const u32 flags = 2;
                fn_7100b8b3bc(timeline, &motion, tracks, &flags, 0.0f, timeline->frame_count);
            }
            const Vector3 offset = MotionOffset(motion, self->owner->transform.GetAngle());

            const Vector3 point = hit.point;
            UnkCollider_l9e6b00* body = self->vtable->vf_0x2a8(self);
            const UnkBox2D_l9e6b00 box(body->shape->GetBounds(body->shape->transform));
            const Vector3 at =
                Vector3(point.x + self->direction.x * box.max.x, point.y - box.min.y, point.z) - offset;
            const Vector3 start = at;
            if (IsNear(at, step->position, box.max.x) &&
                IsMotionClear(self, g_unk_710164b488, body->shape, start, Vector3(0.0f, 0.0f, 0.0f))) {
                grip.valid = 1;
                grip.position = at;
                grip.direction = self->direction;
                grip.hit = hit;
            }
        }
    }
    return grip.valid != 0;
}
