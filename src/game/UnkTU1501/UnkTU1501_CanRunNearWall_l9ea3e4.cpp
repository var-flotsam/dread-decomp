// CSamusMovement's unit (unit 1501): while moving sideways, casts the movement's capsule from the actor's
// position along the facing and tells whether it may run along a wall it would meet.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1501.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "game/logic/collision/CCapsuleShape2D.h"
#include "types.h"

extern base::reflection::UnkTunable g_tunable_player_movement;

// The settings tunable as read here.
struct UnkSamusTunable_l9ea3e4 {
    u8 pad_0x0[0x54];
    bool field_0x54;
};

struct UnkMovementOwner_b45a3;
bool fn_71010dca80(UnkMovementOwner_b45a3* self, const void* arg);

struct UnkShape_l9ea3e4;

// The capsule seen through its virtual functions; Rebuild is at 0x80.
struct UnkShapeVirtual_l9ea3e4 {
    virtual void v0x00(); virtual void v0x08(); virtual void v0x10(); virtual void v0x18();
    virtual void v0x20(); virtual void v0x28(); virtual void v0x30(); virtual void v0x38();
    virtual void v0x40(); virtual void v0x48(); virtual void v0x50(); virtual void v0x58();
    virtual void v0x60(); virtual void v0x68(); virtual void v0x70(); virtual void v0x78();
    virtual void Rebuild();
};

struct UnkShapeVtbl_l9ea3e4 {
    void* pad_0x0[3];
    u32 (*GetType)(UnkShape_l9ea3e4* self);  // 0x18
    void* pad_0x20[9];
    base::math::Vector3 (*GetOffset)(UnkShape_l9ea3e4* self);  // 0x68
    void* pad_0x70[2];
    void* pad_0x80;
};
struct UnkShape_l9ea3e4 {
    const UnkShapeVtbl_l9ea3e4* vtable;
};

// A capsule shape built on the stack.
struct UnkCapsule_l9ea3e4 : UnkShape_l9ea3e4 {
    u8 pad_0x8[0xa0];
    f32 center_x;    // 0xa8
    f32 center_y;    // 0xac
    f32 halfLength;  // 0xb0
    f32 radius;      // 0xb4
    u8 pad_0xb8[0x8];

    UnkCapsule_l9ea3e4() { fn_7100d5ff7c(this); }
    ~UnkCapsule_l9ea3e4() { fn_7100d6006c(this); }
    // Sets the capsule's length and radius about its centre and rebuilds it.
    void Set(f32 length, f32 r) {
        const f32 half = length * 0.5f;
        center_x = 0.0f;
        center_y = 0.0f;
        halfLength = half;
        radius = r;
        reinterpret_cast<UnkShapeVirtual_l9ea3e4*>(this)->Rebuild();
    }
};
static_assert(sizeof(UnkCapsule_l9ea3e4) == 0xc0, "layout");

// A reference-counted object released through its vtable's +0x10.
struct UnkRefCounted_l9ea3e4;
struct UnkRefCountedVtbl_l9ea3e4 {
    void* slots[0x10 / 8];
    void (*Destroy)(UnkRefCounted_l9ea3e4* self);
};
struct UnkRefCounted_l9ea3e4 {
    UnkRefCountedVtbl_l9ea3e4* vtable;
    u32 refs;
};
struct UnkRefPtr_l9ea3e4 {
    UnkRefCounted_l9ea3e4* ptr;
    UnkRefPtr_l9ea3e4() : ptr(nullptr) {}
    ~UnkRefPtr_l9ea3e4() {
        if (UnkRefCounted_l9ea3e4* held = ptr) {
            if (--held->refs == 0)
                held->vtable->Destroy(held);
        }
    }
};

// What the cast found.
struct UnkCastHit_l9ea3e4 {
    UnkRefPtr_l9ea3e4 first;
    UnkRefPtr_l9ea3e4 second;
    s32 index;
    base::math::Vector3 field_0x14;
    base::math::Vector3 field_0x20;
    base::math::Vector3 field_0x2c;
    base::math::Vector3 field_0x38;

    UnkCastHit_l9ea3e4()
        : index(-1), field_0x14(0, 0, 0), field_0x20(0, 0, 0), field_0x2c(0, 0, 0), field_0x38(0, 0, 0) {}
};

// The CCharClassToRunNearWallTrack record: how far to look for the wall.
struct UnkRunNearWallTrack_l9ea3e4 {
    u8 pad_0x0[0x54];
    f32 distance;
};

struct UnkSamusMovement_l9ea3e4;
struct UnkCollider_l9ea3e4 {
    u8 pad_0x0[0x158];
    UnkShape_l9ea3e4* shape;
};
struct UnkSamusMovementVtbl_l9ea3e4 {
    void* slots[0x2a8 / 8];
    UnkCollider_l9ea3e4* (*GetCollider)(UnkSamusMovement_l9ea3e4* self);
};
struct UnkSamusMovement_l9ea3e4 {
    const UnkSamusMovementVtbl_l9ea3e4* vtable;
    u8 pad_0x8[0x28];
    UnkActor* actor;  // 0x30
    u8 pad_0x38[8];
    f32 field_0x40;
    u8 pad_0x44[0x7a0];
    bool field_0x7e4;
};

inline base::math::Vector3 Position(const UnkActor* actor) {
    return base::math::Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

struct UnkSamusMovement_l9ed53c;
struct UnkShape;
struct UnkWallHit_l9ed53c;
bool fn_71009ed53c(UnkSamusMovement_l9ed53c* self, const base::math::Vector3* pos, const base::math::Vector3* dir,
                   UnkShape* shape, UnkWallHit_l9ed53c* out, f32 distance);

bool fn_71009ea3e4(UnkSamusMovement* move) {
    UnkSamusMovement_l9ea3e4* self = reinterpret_cast<UnkSamusMovement_l9ea3e4*>(move);
    if (!reinterpret_cast<const UnkSamusTunable_l9ea3e4*>(&g_tunable_player_movement)->field_0x54)
        return false;
    f32 side = self->field_0x40;
    if (side + 0.1f >= 0.0f && side - 0.1f <= 0.0f)
        return false;

    UnkShape_l9ea3e4* shape = self->vtable->GetCollider(self)->shape;
    u32 type = shape->vtable->GetType(shape);
    if (!shape || type != 8)
        return false;

    UnkCapsule_l9ea3e4 capsule;
    f32 length = fn_7100d60238(shape) * 2.0f;
    f32 radius = fn_7100d60230(shape);
    capsule.Set(length, radius);
    fn_7100d60184(&capsule, 0.999f);

    base::math::Vector3 from = Position(self->actor) + shape->vtable->GetOffset(shape);

    UnkCastHit_l9ea3e4 hit;
    f32 distance = self->field_0x7e4 ? 5.0f : 15.0f;
    UnkTrackQuery query = {fn_7100c53d88(), nullptr, -1.0f};
    fn_710117b08c(static_cast<UnkAnimationComponent*>(self->actor->field_0x220), &query);
    if (query.result)
        distance = reinterpret_cast<UnkRunNearWallTrack_l9ea3e4*>(query.result)->distance;

    f32 facing = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->actor->field_0x38)).m[2];
    f32 sign = (facing > 0.0f) - (facing < 0.0f);
    base::math::Vector3 dir(sign, sign * 0.0f, sign * 0.0f);

    bool free = false;
    if (fn_71009ed53c(reinterpret_cast<UnkSamusMovement_l9ed53c*>(self), &from, &dir,
                      reinterpret_cast<UnkShape*>(&capsule), reinterpret_cast<UnkWallHit_l9ed53c*>(&hit), distance))
        free = !fn_71010dca80(reinterpret_cast<UnkMovementOwner_b45a3*>(self), &hit);
    return free;
}
