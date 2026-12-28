// CSamusGrappleMovementState's unit (tools/tu_map.py, unit 1461): turns Samus (and what is grappled with them)
// towards the grapple's target, starts the grapple action there and keeps the direction to the target; false when
// the target is too near to have a direction.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Vector3.h"
#include "game/ActionInsertRequest.h"
#include "game/UnkActor.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkMovementParams_l978740 {
    u32 values[23];
};

struct UnkMovementState_l978740 {
    f32 scale;                          // 0x0
    UnkMovementParams_l978740 current;  // 0x4
    f32 offset_a[3];                    // 0x60
    f32 offset_b[3];                    // 0x6c
    f32 transform[16];                  // 0x78
    UnkMovementParams_l978740 initial;  // 0xb8
    u8 field_0x114;
    u8 field_0x115;
    u8 field_0x116;
    u8 pad_0x117;
};

struct UnkActor1449;
struct UnkGrappleState_b9e0;
struct UnkGrappleState_l99bab0;
void fn_710099b9e0(UnkGrappleState_b9e0* self);
ActionInsertRequest fn_710099bab0(UnkGrappleState_l99bab0* self);
bool fn_710099b14c(UnkActor1449* self, const ActionInsertRequest& request, const UnkMovementState_l978740& movement,
                   const Vector3& angles, f32 time);
bool fn_710035343c(void* obj);
void fn_7100978740(UnkMovementState_l978740* self, f32 scale, const UnkMovementParams_l978740* params);

// The flags of a transform given by its translation, angles and scale: both cached values valid.
extern u32 g_unk_717273bb40 __attribute__((visibility("hidden")));

struct UnkGrappleActor_l99b5b8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0();
    virtual void SetAngle(const Vector3& angle, bool now);  // vf_0xd8
    u8 pad_0x8[0x30];
    Transform xform;  // 0x38
    u8 pad_0x94[0x2b0 - 0x94];
    void* aim;  // 0x2b0
};
static_assert(__builtin_offsetof(UnkGrappleActor_l99b5b8, aim) == 0x2b0, "layout");

// What the beam holds on to.
struct UnkGrappleTarget_l99b5b8 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkGrappleActor_l99b5b8* actor;  // 0x30

    // The point the beam holds.
    Vector3 vf_0x188() {
        return reinterpret_cast<Vector3 (*)(UnkGrappleTarget_l99b5b8*)>(vtable[0x188 / 8])(this);
    }
};

struct UnkGrappleHold_l99b5b8 {
    u8 pad_0x0[0x10];
    UnkGrappleTarget_l99b5b8* target;  // 0x10
};

// What turns along with Samus.
struct UnkGrappleFollower_l99b5b8 {
    u8 pad_0x0[0xb8];
    Transform xform;  // 0xb8
};

struct UnkGrappleComponent_l99b5b8 {
    u8 pad_0x0[0x30];
    UnkGrappleActor_l99b5b8* actor;  // 0x30
};

struct UnkGrappleMachine_l99b5b8 {
    u8 pad_0x0[0x8];
    UnkGrappleComponent_l99b5b8* component;  // 0x8
};

struct UnkActor1449 {
    u8 pad_0x0[0x8];
    UnkGrappleMachine_l99b5b8* machine;  // 0x8
    u8 pad_0x10[0xb18 - 0x10];
    UnkGrappleHold_l99b5b8* hold;  // 0xb18
    u8 pad_0xb20[0xb68 - 0xb20];
    f32 direction[3];  // 0xb68
    u8 pad_0xb74[0xb88 - 0xb74];
    UnkGrappleFollower_l99b5b8* follower;  // 0xb88
};
static_assert(__builtin_offsetof(UnkActor1449, follower) == 0xb88, "layout");

// A transform made of a translation, angles and a unit scale.
struct UnkPlacement_l99b5b8 {
    UnkMatrix44_7100078c9c matrix;
    Vector3 angle;  // 0x40
    Vector3 scale;  // 0x4c
    u32 flags;      // 0x58

    UnkPlacement_l99b5b8(const Vector3& translation, const Vector3& angle_)
        : matrix(BuildTranslationMatrixFromVec3(translation)),
          angle(angle_),
          scale(1.0f, 1.0f, 1.0f),
          flags(g_unk_717273bb40) {}
};
static_assert(sizeof(UnkPlacement_l99b5b8) == sizeof(UnkMovementParams_l978740), "layout");

static inline f32 Sign(f32 v) {
    return static_cast<f32>((v > 0.0f) - (v < 0.0f));
}

static inline bool IsNearZero(f32 v) {
    return v - 1e-5f <= 0.0f && v + 1e-5f >= 0.0f;
}

// `point` as seen from the actor's position.
static inline CVector3D OffsetFrom(const UnkActor* actor, const Vector3& point) {
    CVector3D origin = {actor->field_0x44, actor->field_0x54, actor->field_0x64};
    return CVector3D{point.x - origin.x, point.y - origin.y, point.z - origin.z};
}

// The x and y of a vector.
struct UnkFlat_l99b5b8 : CVector2D {
    explicit UnkFlat_l99b5b8(const CVector3D& v) { fn_710007b430(this, &v); }
};

bool fn_710099b5b8(UnkActor1449* self, bool face_target) {
    UnkGrappleActor_l99b5b8* actor = self->machine->component->actor;
    UnkGrappleTarget_l99b5b8* target = self->hold ? self->hold->target : nullptr;

    Vector3 point = target->vf_0x188();
    UnkFlat_l99b5b8 flat(OffsetFrom(reinterpret_cast<const UnkActor*>(actor), point));
    f32 length_sq = LengthSq(flat);
    if (!(length_sq > 1e-5f))
        return false;
    f32 length = sqrtf(length_sq);
    CVector2D direction = flat;

    fn_710099b9e0(reinterpret_cast<UnkGrappleState_b9e0*>(self));
    ActionInsertRequest request = fn_710099bab0(reinterpret_cast<UnkGrappleState_l99bab0*>(self));

    bool turned = false;
    if (actor->aim && fn_710035343c(actor->aim)) {
        Vector3 opposite = actor->xform.GetAngle();
        opposite.y = -opposite.y;
        actor->SetAngle(opposite, true);
        if (self->follower)
            self->follower->xform.SetAngle(opposite);
        turned = true;
    }

    f32 inverse = 1.0f / length;
    direction = CVector2D{inverse * direction.x, inverse * direction.y};
    Vector3 position = actor->xform.GetTranslation();
    Vector3 angle = actor->xform.GetAngle();
    if (IsNearZero(target->actor->xform.GetAngle().y)) {
        if (face_target && (Sign(angle.y) == Sign(flat.x) || turned))
            angle.y = Sign(flat.x) * 1.5707964f;
    } else {
        angle.y = -target->actor->xform.GetAngle().y;
    }

    Vector3 angles(0.0f, angle.y, atan2f(-direction.x, direction.y));
    UnkPlacement_l99b5b8 placement(position, angle);
    UnkMovementState_l978740 movement;
    fn_7100978740(&movement, 0.0f, reinterpret_cast<const UnkMovementParams_l978740*>(&placement));
    bool started = fn_710099b14c(self, request, movement, angles, -1.0f);
    self->direction[0] = direction.x;
    self->direction[1] = direction.y;
    self->direction[2] = 0.0f;
    return started;
}
