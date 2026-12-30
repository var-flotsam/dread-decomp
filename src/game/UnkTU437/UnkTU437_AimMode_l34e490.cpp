// Unit 437 (tools/tu_map.py, CAimComponent by its hint): which direction the owner aims in, from a forced-aim
// track, the aim angle against the tuned limits and the gun's state; sets the two out-flags on the way.
#include "base/math/Matrix44.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CGunComponent.h"
#include "game/CHyperBeamGun.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU39.h"
#include "game/UnkTU437.h"
#include "reflected/CAimComponent/CTunableAim.h"
#include "reflected/CCharClassForceAimDirectionTrack.h"
#include "reflected/EAimDirection.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkGunComponent;
struct UnkAimComponent_l34a7b4;  // the component, as its caller sees it

bool fn_71009e9250(void* body, EAimDirection direction);

struct UnkAimBody_l34e490;

struct UnkAimBodyVtbl_l34e490 {
    u8 pad_0x0[0x3b8];
    bool (*vf_0x3b8)(UnkAimBody_l34e490* self);
};

struct UnkAimBody_l34e490 {
    UnkAimBodyVtbl_l34e490* vtable;
    u8 pad_0x8[0x7c - 0x8];
    f32 field_0x7c;
    u8 pad_0x80[0xf9 - 0x80];
    bool field_0xf9;
    u8 pad_0xfa[0x3a8 - 0xfa];
    bool field_0x3a8;
    u8 pad_0x3a9[0x7e4 - 0x3a9];
    bool field_0x7e4;
};

struct UnkAimGun_l34e490 {
    u8 pad_0x0[0x178];
    bool busy;  // 0x178
};

struct UnkAimGrapple_l34e490 {
    u8 pad_0x0[0x10];
    u32 field_0x10;
};

struct UnkAimGrappleSub_l34e490 {
    u8 pad_0x0[0x490];
    UnkAimGrapple_l34e490* field_0x490;
};

struct UnkAimGrappleHolder_l34e490 {
    u8 pad_0x0[0x10];
    UnkAimGrappleSub_l34e490* field_0x10;
};

struct UnkAimCurrentGun_l34e490 {
    u8 pad_0x0[0x20];
    base::global::CStrId id;  // 0x20
    u8 pad_0x28[0x1888 - 0x28];
    UnkAimGrappleHolder_l34e490* field_0x1888;
};

struct UnkAimOwner_l34e490 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x208 - 0x78];
    UnkAimBody_l34e490* body;  // 0x208
    u8 pad_0x210[0x220 - 0x210];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x2a8 - 0x228];
    UnkAimGun_l34e490* gun;  // 0x2a8
};

struct UnkAimState_l34e490 {
    u8 pad_0x0[0x10];
    u32 field_0x10;
};

struct UnkAimRanges_l34e490 {
    u8 pad_0x0[0x80];
    f32 near;      // 0x80
    f32 near_air;  // 0x84
};

struct UnkAimComponent_l34e490 {
    u8 pad_0x0[0x30];
    UnkAimOwner_l34e490* owner;  // 0x30
    u8 pad_0x38[0x50 - 0x38];
    UnkAimState_l34e490* state;  // 0x50
    u8 pad_0x58[0x2b0 - 0x58];
    UnkAimRanges_l34e490* ranges;  // 0x2b0
    u8 pad_0x2b8[0x330 - 0x2b8];
    f32 weight_x;  // 0x330
    f32 weight_y;  // 0x334
    u8 pad_0x338[0x4];
    f32 angle;  // 0x33c
    u8 pad_0x340[0x4];
    bool field_0x344;
    u8 pad_0x345[0x358 - 0x345];
    u32 field_0x358;
    u8 pad_0x35c[0x368 - 0x35c];
    u8 list_0x368[0xb0];
    u8 list_0x418[0xb0];
    bool field_0x4c8;
    u8 pad_0x4c9[0x3];
    f32 field_0x4cc;
    f32 field_0x4d0;
    f32 field_0x4d4;
    bool field_0x4d8;
};
static_assert(__builtin_offsetof(UnkAimComponent_l34e490, field_0x4d8) == 0x4d8, "layout");

static inline bool InState2_l34e490(const UnkAimComponent_l34e490* self) {
    return self->state && self->state->field_0x10 == 2;
}

// Whether the gun is the hyper beam and it can fire.
static inline bool HyperBeamReady_l34e490(UnkAimGun_l34e490* gun) {
    if (!(*fn_71008407fc(reinterpret_cast<UnkGunComponent*>(gun)) == GameManagerIdTable().field_0x1848))
        return false;
    auto* beam = static_cast<base::reflection::ReflectedObject*>(
        fn_710083cd30(reinterpret_cast<UnkComponent_710035131c*>(gun)));
    if (beam && !fn_710009d50c(beam->refl_GetDynamicClass(), fn_71008424e8()))
        beam = nullptr;
    return fn_7100845fac(beam);
}

// Whether the gun is the grapple beam and it is not in its state 1.
static inline bool GrappleBusy_l34e490(UnkAimGun_l34e490* gun) {
    auto* current =
        reinterpret_cast<UnkAimCurrentGun_l34e490*>(fn_710083cd4c(reinterpret_cast<UnkSamusGunComponent_b50*>(gun)));
    if (!current || !(current->id == GameManagerIdTable().field_0x1240))
        return false;
    if (!fn_710009d50c(reinterpret_cast<base::reflection::ReflectedObject*>(current)->refl_GetDynamicClass(),
                       fn_7100832034()))
        return false;
    UnkAimGrappleHolder_l34e490* holder = current->field_0x1888;
    if (!holder || !holder->field_0x10)
        return false;
    UnkAimGrapple_l34e490* grapple = holder->field_0x10->field_0x490;
    return !grapple || grapple->field_0x10 != 1;
}

// Whether the aim started recently.
static inline bool IsRecent_l34e490(const UnkAimComponent_l34e490* self, const UnkAimBody_l34e490* body) {
    f32 time = self->field_0x4cc;
    bool recent = false;
    if ((time >= 0.0f && (body->field_0x3a8 ? time < self->ranges->near : time < self->ranges->near_air)) ||
        (self->field_0x358 != 0 && self->field_0x4d0 >= 0.0f && self->field_0x4d0 < self->ranges->near))
        recent = true;
    return recent;
}

// A vector's x and y in the plane.
static inline CVector2D Flat_l34e490(const base::math::Vector3& v) {
    CVector2D flat;
    fn_710007b430(&flat, reinterpret_cast<const CVector3D*>(&v));
    return flat;
}

// The direction a forced-aim track or the aim angle asks for. `forced` tells the track's from the angle's.
static inline EAimDirection AnalogDirection_l34e490(UnkAimComponent_l34e490* self, UnkAimBody_l34e490* body,
                                                    UnkAimGun_l34e490* gun, UnkAnimationComponent* animation,
                                                    bool* grounded_out, bool* forced_out, bool* locked,
                                                    bool* blend) {
    UnkTrackQuery query = {fn_7100cf9bb8(), nullptr, -1.0f};
    if (self->owner->animation) {
        fn_710117b08c(self->owner->animation, &query);
        if (query.result) {
            EAimDirection forced = reinterpret_cast<CCharClassForceAimDirectionTrack*>(query.result)->eDirection;
            *blend = false;
            *forced_out = true;
            return forced;
        }
    }

    bool recent = IsRecent_l34e490(self, body);
    bool grounded = fn_71009e12d0(body);
    *grounded_out = grounded;
    f32 upper = fn_7100030dec(reinterpret_cast<UnkFloatList_b46a1*>(self->list_0x368));
    f32 lower = fn_7100030dec(reinterpret_cast<UnkFloatList_b46a1*>(self->list_0x418));
    bool limited = self->field_0x4c8;
    if (!grounded || InState2_l34e490(self)) {
        f32 angle = self->angle;
        if (!limited) {
            if (angle < g_tunable_aim.fFrontDownDown)
                return EAimDirection::Down;
            if (angle > g_tunable_aim.fFrontUpUp)
                return EAimDirection::Up;
        } else {
            if (angle < lower)
                return EAimDirection::Down;
            if (angle > upper)
                return EAimDirection::Up;
        }
        bool held = self->field_0x344;
        if (!(held && !recent)) {
            if (angle > g_tunable_aim.fFrontUpDown && angle <= g_tunable_aim.fFrontUpUp) {
                *locked = true;
                return EAimDirection::FrontUp;
            }
            if (angle < g_tunable_aim.fFrontDownUp && angle >= g_tunable_aim.fFrontDownDown) {
                *locked = true;
                return EAimDirection::FrontDown;
            }
        }
        const bool fresh = recent && !held;
        if ((fresh &&
             ((angle > g_tunable_aim.fFrontLockUp && angle <= g_tunable_aim.fFrontUpDown) ||
              (angle < g_tunable_aim.fFrontLockDown && angle >= g_tunable_aim.fFrontDownUp))) ||
            (InState2_l34e490(self) && ((angle >= 0.0f && angle <= g_tunable_aim.fFrontLockUp) ||
                                        (angle < 0.0f && angle >= g_tunable_aim.fFrontLockDown)))) {
            *locked = true;
            return EAimDirection::Front;
        }
        if ((gun && gun->busy) || fn_7100df59a8(g_unk_7101d47310) ||
            (gun && fn_710084088c(reinterpret_cast<UnkSamusGunComponent_b50*>(gun))) ||
            g_unk_7101d47310->field_0xc8 != 0 || g_unk_7101d47310->field_0x10c || fn_7100df5740(g_unk_7101d47310))
            return EAimDirection::Front;
        if (self->field_0x358 != 0) {
            if (recent) {
                *blend = false;
                return EAimDirection::Front;
            }
            if (self->field_0x4d4 > 0.0f ||
                (fn_710117b348(animation, fn_7100d038f8()) && !self->field_0x4d8)) {
                *blend = false;
                return EAimDirection::Front;
            }
        }
    } else {
        const base::math::Matrix44& m = fn_710002614c(&self->owner->transform);
        base::math::Vector3 facing(m.m[2], m.m[6], m.m[10]);
        CVector2D flat = Flat_l34e490(facing);
        f32 dot = flat.x * self->weight_x + flat.y * self->weight_y;
        bool crouched = fn_71009e6434(reinterpret_cast<UnkHelper*>(body));
        f32 up = crouched ? g_tunable_aim.fFrontUp : g_tunable_aim.fFrontUpUp;
        f32 angle = self->angle;
        f32 down = crouched ? g_tunable_aim.fFrontDown : g_tunable_aim.fFrontDownDown;
        if (dot > 0.0f && angle <= up && angle >= down)
            return EAimDirection::Front;
        if (angle < down)
            return EAimDirection::Down;
        if (angle > up)
            return EAimDirection::Up;
    }
    return EAimDirection::None;
}

// The direction, before a None clears `blend`.
static inline EAimDirection AimDirection_l34e490(UnkAimComponent_l34e490* self, bool* locked, bool* blend) {
    UnkAimOwner_l34e490* owner = self->owner;
    UnkAimBody_l34e490* body = owner->body;
    UnkAnimationComponent* animation = owner->animation;
    if (!body || !animation)
        return EAimDirection::None;
    UnkAimGun_l34e490* gun = owner->gun;

    bool forced = false;
    bool grounded = false;
    EAimDirection direction =
        AnalogDirection_l34e490(self, body, gun, animation, &grounded, &forced, locked, blend);
    if (forced)
        return direction;

    if (fn_71009e9250(body, direction))
        direction = EAimDirection::Front;
    if (direction == EAimDirection::None && !body->field_0xf9 && !fn_71009e12d0(body) && body->field_0x7e4 &&
        body->field_0x7c > 0.0f)
        direction = EAimDirection::Front;
    bool blocked = grounded && body->vtable->vf_0x3b8(body);
    if (direction == EAimDirection::Down && blocked) {
        direction = EAimDirection::Front;
    } else if (direction == EAimDirection::None) {
        if (!gun)
            return EAimDirection::None;
        if (GrappleBusy_l34e490(gun))
            direction = EAimDirection::Front;
    }
    if (gun && HyperBeamReady_l34e490(gun))
        direction = EAimDirection::Front;
    return direction;
}

s32 fn_710034e490(UnkAimComponent_l34a7b4* component, bool* locked, bool* blend) {
    auto* self = reinterpret_cast<UnkAimComponent_l34e490*>(component);
    *locked = false;
    *blend = true;
    EAimDirection direction = AimDirection_l34e490(self, locked, blend);
    if (direction == EAimDirection::None)
        *blend = false;
    return static_cast<s32>(direction);
}

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
