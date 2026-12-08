// Unit 1452 (tools/tu_map.py): a grapple pull step. Reads the grapple track's state, tells the pullable
// grapple point when it changes, then turns the point towards the owner by a factor taken from the pull
// direction. Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1450.h"
#include "types.h"

const base::reflection::CClass* fn_7100d0c298();  // CCharClassIgnoreGrapplePullTrack::refl_GetClass

struct UnkStep_b0249;
struct UnkActor_l981160;
void fn_7100981514(UnkStep_b0249* self, void* arg);
void fn_7100981048(UnkUnit1452_b56* self);
void fn_7100981160(UnkUnit1452_b56* self, UnkActor_l981160* actor, const f32* point, f32 speed, bool turn,
                   bool flag);

struct UnkOwner_l981260;

struct UnkDirection_l981260 {
    u8 pad_0x0[0x9ec];
    f32 x;  // 0x9ec
    f32 y;  // 0x9f0
};

struct UnkOwner_l981260 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x1d8 - 0x68];
    UnkDirection_l981260* direction;  // 0x1d8
    u8 pad_0x1e0[0x40];
    UnkAnimationComponent* animation;  // 0x220
};
static_assert(__builtin_offsetof(UnkOwner_l981260, direction) == 0x1d8, "layout");
static_assert(__builtin_offsetof(UnkOwner_l981260, animation) == 0x220, "layout");

struct UnkGrapplePoint_l981260;

struct UnkGrapplePointVtbl_l981260 {
    const base::reflection::CType* (*getType)(UnkGrapplePoint_l981260* self);
    void* pad_0x8[0x188 / 8 - 1];
    base::math::Vector3 (*position)(UnkGrapplePoint_l981260* self);  // 0x188
    void* pad_0x190[(0x1d0 - 0x190) / 8];
    void (*setState)(UnkGrapplePoint_l981260* self, UnkOwner_l981260* owner, u32 state, u32 previous);  // 0x1d0
};

struct UnkGrapplePoint_l981260 {
    const UnkGrapplePointVtbl_l981260* vtbl;
};

struct UnkPuller_l981260;

struct UnkPullerVtbl_l981260 {
    void* pad_0x0[0x498 / 8];
    void (*offset)(UnkPuller_l981260* self, f32 value, UnkOwner_l981260* owner, f32* out);  // 0x498
};

struct UnkPuller_l981260 {
    const UnkPullerVtbl_l981260* vtbl;
};

struct UnkTarget_l981260 {
    u8 pad_0x0[0x240];
    UnkPuller_l981260* puller;  // 0x240
};

struct UnkTargetOwner_l981260 {
    u8 pad_0x0[0x30];
    UnkTarget_l981260* target;  // 0x30
};

struct UnkTargetOwner2_l981260;

struct UnkTargetHolder_l981260 {
    u8 pad_0x0[0x30];
    UnkOwner_l981260* owner;  // 0x30
};

struct UnkGrappleTrack_l981260 {
    u8 pad_0x0[0x18];
    u32 state;  // 0x18
};

struct UnkActor_l981260 {
    f32 value;  // 0x0
    u8 pad_0x4[0x5c];
    f32 a;  // 0x60
    u8 pad_0x64[0x8];
    f32 b;  // 0x6c
};

struct UnkPullTarget_l981260 {
    u8 pad_0x0[0x30];
    UnkOwner_l981260* actor;  // 0x30
};

struct UnkPullActor_l981260 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x18];
    UnkPuller_l981260* puller;  // 0x240
};

struct UnkPullTarget2_l981260 {
    u8 pad_0x0[0x30];
    UnkPullActor_l981260* actor;  // 0x30
};

struct UnkState_l981260 {
    u8 pad_0x0[0xe4];
    u32 state;  // 0xe4
};

static inline UnkGrapplePoint_l981260* GrapplePoint(UnkUnit1452_b56* self) {
    UnkGrapplePoint_l981260* point = reinterpret_cast<UnkGrapplePoint_l981260*>(fn_710097f1e0(self));
    if (point && !fn_710009d50c(point->vtbl->getType(point), fn_710082c6ac()))
        point = nullptr;
    return point;
}

void fn_7100981260(UnkState_l981260* self, UnkActor_l981260* actor) {
    UnkUnit1452_b56* unit = reinterpret_cast<UnkUnit1452_b56*>(self);
    UnkGrapplePoint_l981260* point = GrapplePoint(unit);
    UnkOwner_l981260* owner =
        reinterpret_cast<UnkTargetHolder_l981260*>(fn_710097f198(reinterpret_cast<UnkSmBase_b60*>(self)))->owner;

    UnkAnimationComponent* ownerAnimation = owner->animation;
    UnkTrackQuery query = {fn_7100d001f8(), nullptr, -1.0f};
    fn_710117b08c(ownerAnimation, &query);
    u32 state = query.result ? reinterpret_cast<UnkGrappleTrack_l981260*>(query.result)->state : 0;
    u32 previous = self->state;
    if (state != previous) {
        point->vtbl->setState(point, owner, state, previous);
        self->state = state;
    }
    if (state == 3) {
        fn_7100981514(reinterpret_cast<UnkStep_b0249*>(self), actor);
        return;
    }

    f32 factor;
    bool ignorePull = false;
    if (UnkPullTarget2_l981260* target = reinterpret_cast<UnkPullTarget2_l981260*>(fn_710097f1e0(unit))) {
        if (UnkPullActor_l981260* pulled = target->actor) {
            if (UnkPuller_l981260* puller = pulled->puller) {
                f32 offset = 0.0f;
                puller->vtbl->offset(puller, actor->value, owner, &offset);
                if (!(offset + 0.1f >= 0.0f) || !(offset + -0.1f <= 0.0f)) {
                    actor->a = offset + actor->a;
                    actor->b = offset + actor->b;
                }
            }
            if (UnkAnimationComponent* animation = pulled->animation)
                ignorePull = fn_710117b348(animation, fn_7100d0c298());
        }
    }

    if (ignorePull) {
        factor = 0.0f;
    } else if (state == 2) {
        factor = 1.0f;
    } else {
        // The factor starts as the pull direction's x and becomes its dot product with the 2D direction.
        f32 dy;
        if (UnkDirection_l981260* direction = owner->direction) {
            factor = direction->x;
            dy = direction->y;
        } else {
            factor = 0.0f;
            dy = factor;
        }
        base::math::CVector2D p;
        base::math::CVector3D d;
        base::math::Vector3 pos = point->vtbl->position(point);
        f32 ox = owner->x, oy = owner->y, oz = owner->z;
        d.x = pos.x - ox;
        d.y = pos.y - oy;
        d.z = pos.z - oz;
        fn_710007b430(&p, &d);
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
        factor = factor * nx + dy * ny;
        fn_7100981048(unit);
    }

    base::math::Vector3 target = point->vtbl->position(point);
    fn_7100981160(unit, reinterpret_cast<UnkActor_l981160*>(actor), &target.x, factor, false, false);
}
