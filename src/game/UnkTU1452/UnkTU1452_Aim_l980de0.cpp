// Unit 1452 (tools/tu_map.py): a grapple pull step's start. Tells the pullable grapple point about the
// owner, faces the state machine towards the point and turns the owner's pose towards it by the pull
// direction's share of that direction. Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU1450.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkActor_l981160;
void fn_7100981048(UnkUnit1452_b56* self);
void fn_7100981160(UnkUnit1452_b56* self, UnkActor_l981160* actor, const f32* point, f32 speed, bool turn,
                   bool flag);

struct UnkDirection_l980de0 {
    u8 pad_0x0[0x9ec];
    f32 x;  // 0x9ec
    f32 y;  // 0x9f0
};

struct UnkOwner_l980de0 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x1d8 - 0x94];
    UnkDirection_l980de0* direction;  // 0x1d8
};
static_assert(__builtin_offsetof(UnkOwner_l980de0, direction) == 0x1d8, "layout");

// The owner's pose as fn_71009788f4 builds it, with a transform of its own.
struct UnkPose_l980de0 {
    void* field_0x0;
    u8 pad_0x8[0xb0];
    Transform xform;  // 0xb8
};
static_assert(sizeof(UnkPose_l980de0) == 0x118, "layout");

struct UnkMoveState_l9788f4;
struct UnkMoveSource_l9788f4;
void fn_71009788f4(UnkMoveState_l9788f4*, f32, const UnkMoveSource_l9788f4*);

struct UnkMachine_l980de0;

struct UnkMachineVtbl_l980de0 {
    void* pad_0x0[0x208 / 8];
    void (*face)(UnkMachine_l980de0* self, const base::math::CVector3D* dir);  // 0x208
};

struct UnkMachine_l980de0 {
    const UnkMachineVtbl_l980de0* vtbl;
    u8 pad_0x8[0x28];
    UnkOwner_l980de0* owner;  // 0x30
};

struct UnkGrapplePoint_l980de0;

struct UnkGrapplePointVtbl_l980de0 {
    const base::reflection::CType* (*getType)(UnkGrapplePoint_l980de0* self);
    void* pad_0x8[0x188 / 8 - 1];
    base::math::Vector3 (*position)(UnkGrapplePoint_l980de0* self);  // 0x188
    void* pad_0x190[(0x1c0 - 0x190) / 8];
    void (*attach)(UnkGrapplePoint_l980de0* self, UnkOwner_l980de0* owner);  // 0x1c0
};

struct UnkGrapplePoint_l980de0 {
    const UnkGrapplePointVtbl_l980de0* vtbl;
};

void fn_7100980de0(UnkUnit1452_b56* self) {
    UnkMachine_l980de0* machine =
        reinterpret_cast<UnkMachine_l980de0*>(fn_710097f198(reinterpret_cast<UnkSmBase_b60*>(self)));
    UnkOwner_l980de0* owner = machine->owner;
    UnkGrapplePoint_l980de0* point = reinterpret_cast<UnkGrapplePoint_l980de0*>(fn_710097f1e0(self));
    if (!fn_710009d50c(point->vtbl->getType(point), fn_710082c6ac()))
        point = nullptr;

    point->vtbl->attach(point, owner);
    fn_7100981048(self);

    base::math::CVector2D p;
    {
        base::math::CVector3D d;
        base::math::Vector3 pos = point->vtbl->position(point);
        f32 ox = owner->xform.m[0][3], oy = owner->xform.m[1][3], oz = owner->xform.m[2][3];
        d.x = pos.x - ox;
        d.y = pos.y - oy;
        d.z = pos.z - oz;
        fn_710007b430(&p, &d);
    }
    f32 len = Length(p);
    f32 nx, ny;
    if (len != 0.0f) {
        f32 inv = 1.0f / len;
        nx = inv * p.x;
        ny = inv * p.y;
    } else {
        nx = p.x;
        ny = p.y;
    }

    {
        base::math::CVector3D side;
        side.x = (f32)((nx > 0.0f) - (nx < 0.0f));
        side.y = 0.0f;
        side.z = 0.0f;
        machine->vtbl->face(machine, &side);
    }

    f32 dx, dy;
    if (UnkDirection_l980de0* direction = owner->direction) {
        dx = direction->x;
        dy = direction->y;
    } else {
        dx = dy = 0.0f;
    }
    f32 factor = nx * dx + ny * dy;

    UnkPose_l980de0 pose;
    fn_71009788f4(reinterpret_cast<UnkMoveState_l9788f4*>(&pose), 0.0f,
                  reinterpret_cast<const UnkMoveSource_l9788f4*>(owner));
    base::math::Vector3 angle = owner->xform.GetAngle();
    pose.xform.SetAngle(angle);
    base::math::Vector3 target = point->vtbl->position(point);
    fn_7100981160(self, reinterpret_cast<UnkActor_l981160*>(&pose), &target.x, factor, true, true);
}
