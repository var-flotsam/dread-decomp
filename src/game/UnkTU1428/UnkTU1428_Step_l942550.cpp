// CMorphBallMovement's unit: the ball's movement for one frame. Takes the body's position and angle, works
// out the direction along the surface for the mode, drives, pulls and damps the ball along it, keeps the
// vertical speed in its range (narrower for the player in slow motion) and stops the ball while the
// owner's object at +0x1b8 is in state 2.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CActorComponent.h"
#include "game/CCharacterMovement.h"
#include "game/UnkGameManager.h"
#include "game/UnkSamusMovement_l9e13b4.h"
#include "game/UnkSlomoFlags.h"
#include "game/UnkTU1428.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2689.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::Vector3;

struct UnkBallMovement_l944ca0;
struct UnkBallTimers_l94360c;
struct UnkContact_l94dba0;
struct UnkContact_ovb0048;
struct UnkDriveBall_l9453a0;
struct UnkGravityBall_l945008;
struct UnkMorphBallDamp;
struct UnkMorphBallMovement_l949b7c;
struct UnkMorphBall_l94dba0;
struct UnkRollBall_l9433ac;
struct UnkRollMovement_l9439dc;
struct UnkVec3_l9439dc;

f32 fn_71009433ac(UnkRollBall_l9433ac* self);
f32 fn_71010db628(UnkSamusMovement_l9e13b4* self, f32 dt);
void fn_71010d1850(char* p0, f32 f0);
void fn_710094360c(UnkBallTimers_l94360c* self, f32 dt);
base::math::Vector3 fn_7100949b7c(UnkMorphBallMovement_l949b7c* self);
base::math::Vector3 fn_71010d252c(bool flag, const UnkContact_ovb0048* contact);
void fn_71009439dc(UnkRollMovement_l9439dc* self, const UnkVec3_l9439dc* dir, f32 dt);
void fn_7100943f3c(UnkMorphBall_l94dba0* self, UnkContact_l94dba0* contact, bool a);
void fn_7100944ca0(UnkBallMovement_l944ca0* self, const base::math::CVector3D* dir, f32 dt);
void fn_7100945008(UnkGravityBall_l945008* self, const Vector3* normal);
void CMorphBallMovement_DampVectorComponentAlongDir(UnkMorphBallDamp* self, const base::math::CVector3D* dir, f32 dt);
void fn_71009453a0(UnkDriveBall_l9453a0* self);

// The lowest and the highest vertical speed, copied word by word.
struct UnkSpeedRange_l942550 {
    f32 min;
    f32 max;

    UnkSpeedRange_l942550(const UnkSpeedRange_l942550& o) {
        ((a_u32*)this)[0] = ((const a_u32*)&o)[0];
        ((a_u32*)this)[1] = ((const a_u32*)&o)[1];
    }
};

struct UnkBallHold_l942550 {
    u8 pad_0x0[0x70];
    s32 state;  // 0x70
};

struct UnkBallOwner_l942550 {
    u8 pad_0x0[0x1b8];
    UnkBallHold_l942550* hold;  // 0x1b8
};

struct UnkBallStep_l942550 {
    u8 pad_0x0[0x30];
    UnkBallOwner_l942550* owner;  // 0x30
    u8 pad_0x38[0x40 - 0x38];
    f32 field_0x40;
    u8 pad_0x44[0x84 - 0x44];
    Vector3 position;  // 0x84
    Vector3 angle;     // 0x90
    u8 pad_0x9c[0xf9 - 0x9c];
    bool airborne;  // 0xf9
    u8 pad_0xfa[0x128 - 0xfa];
    void* contact;  // 0x128
    u8 pad_0x130[0x1d8 - 0x130];
    Vector3 velocity;  // 0x1d8
    u8 pad_0x1e4[0x280 - 0x1e4];
    UnkBody_l9e13b4 body;  // 0x280
    u8 pad_0x2e0[0x6f4 - 0x2e0];
    bool field_0x6f4;
    u8 pad_0x6f5[0x2288 - 0x6f5];
    u32 mode;  // 0x2288
    u8 pad_0x228c[0x22a4 - 0x228c];
    UnkSpeedRange_l942550 vertical_speed;  // 0x22a4
    u8 pad_0x22ac[0x23c0 - 0x22ac];
    f32 field_0x23c0;
    f32 field_0x23c4;
    f32 field_0x23c8;
    u8 pad_0x23cc[0x23d6 - 0x23cc];
    bool field_0x23d6;
    bool field_0x23d7;
    bool field_0x23d8;
    u8 pad_0x23d9[0x248c - 0x23d9];
    Vector3 field_0x248c;
    u8 pad_0x2498[0x2540 - 0x2498];
    bool field_0x2540;
    u8 pad_0x2541[0x2544 - 0x2541];
    f32 mode_time;  // 0x2544
    u8 pad_0x2548[0x2550 - 0x2548];
    Vector3 field_0x2550;
    u8 pad_0x255c[0x265c - 0x255c];
    f32 field_0x265c;

    bool HoldsSurface() const { return mode == 2 || mode == 4 || mode == 5; }
};
static_assert(__builtin_offsetof(UnkBallStep_l942550, body) == 0x280, "layout");
static_assert(__builtin_offsetof(UnkBallStep_l942550, vertical_speed) == 0x22a4, "layout");
static_assert(__builtin_offsetof(UnkBallStep_l942550, field_0x265c) == 0x265c, "layout");

// CPlayerMovement's tunable.
struct UnkSlowTunable_l942550 {
    u8 pad_0x0[0x2c];
    f32 slow_vertical_scale;  // 0x2c
};

static inline f32 SlowVerticalScale() {
    return reinterpret_cast<const UnkSlowTunable_l942550&>(g_tunable_player_movement).slow_vertical_scale;
}

// The cross product, written component by component into the result.
inline Vector3 CrossInto_l942550(const Vector3& a, const Vector3& b) {
    Vector3 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}



// The ball's sideways direction for its mode.
static inline Vector3 SideDirection(UnkBallStep_l942550* self) {
    switch (self->mode) {
    case 1:
        return fn_71010d252c(self->airborne, reinterpret_cast<const UnkContact_ovb0048*>(&self->contact));
    case 2:
    case 4:
    case 5:
        return CrossInto_l942550(fn_7100949b7c(reinterpret_cast<UnkMorphBallMovement_l949b7c*>(self)),
                                 Vector3(0.0f, 0.0f, 1.0f));
    case 3:
        return CrossInto_l942550(self->field_0x2550, Vector3(0.0f, 0.0f, 1.0f));
    default:
        return Vector3(1.0f, 0.0f, 0.0f);
    }
}

void fn_7100942550(UnkBallStep_l942550* self, f32 dt) {
    if (!self->owner || !fn_710024fbc8(self))
        return;

    self->field_0x265c = 0.0f;
    if (self->mode == 5) {
        self->field_0x265c = fn_71009433ac(reinterpret_cast<UnkRollBall_l9433ac*>(self));
    } else {
        UnkSamusMovement_l9e13b4* movement = reinterpret_cast<UnkSamusMovement_l9e13b4*>(self);
        if (self->mode == 1 && movement->field_0x6f4)
            self->field_0x265c = fn_71010db628(movement, dt);
    }
    fn_71010d1850(reinterpret_cast<char*>(self), dt);
    if (!self->field_0x23d6 && self->field_0x23d7 && !self->airborne) {
        self->field_0x23d6 = true;
        self->field_0x23c4 = 0.0f;
        self->field_0x23c8 = 0.0f;
        self->field_0x23d7 = false;
        self->field_0x23d8 = false;
    }
    fn_710094360c(reinterpret_cast<UnkBallTimers_l94360c*>(self), dt);

    fn_7100978aa8(&self->body, reinterpret_cast<UnkOwner_l9e13b4*>(self->owner), dt);
    self->position = self->body.xform.GetTranslation();
    self->angle = self->body.xform.GetAngle();

    Vector3 side = SideDirection(self);
    if (!fn_71009438e8(reinterpret_cast<UnkMorphBallDamp*>(self)))
        fn_71009439dc(reinterpret_cast<UnkRollMovement_l9439dc*>(self), reinterpret_cast<const UnkVec3_l9439dc*>(&side),
                      dt);
    self->field_0x248c = side * self->field_0x40;
    if (self->HoldsSurface())
        fn_7100943f3c(reinterpret_cast<UnkMorphBall_l94dba0*>(self), nullptr, true);
    if (!self->airborne && fn_71009438e8(reinterpret_cast<UnkMorphBallDamp*>(self)))
        fn_7100944ca0(reinterpret_cast<UnkBallMovement_l944ca0*>(self),
                      reinterpret_cast<const base::math::CVector3D*>(&side), dt);
    if (self->airborne)
        self->field_0x23c0 += dt;
    fn_7100945008(reinterpret_cast<UnkGravityBall_l945008*>(self), &side);
    CMorphBallMovement_DampVectorComponentAlongDir(reinterpret_cast<UnkMorphBallDamp*>(self),
                                                   reinterpret_cast<const base::math::CVector3D*>(&side), dt);

    UnkSpeedRange_l942550 range = self->vertical_speed;
    UnkGameManager* manager = g_unk_7101d47310;
    UnkSlomoFlags* slomo = reinterpret_cast<UnkSlomoFlags*>(&manager->field_0xc4);
    if ((manager->field_0xc8 != 0 || manager->field_0x10c) && slomo->enabled && !slomo->paused &&
        reinterpret_cast<UnkPlayer*>(self->owner) == fn_7100dec788(manager)) {
        range.min = SlowVerticalScale() * range.min;
        range.max = SlowVerticalScale() * range.max;
    }
    if (self->mode != 3 && !fn_7100df5a4c(g_unk_7101d47310)) {
        f32 speed = self->velocity.y;
        if (speed <= range.min)
            self->velocity.y = range.min;
        else
            self->velocity.y = speed >= range.max ? range.max : speed;
    }

    if (self->owner->hold && self->owner->hold->state == 2) {
        self->velocity.x = 0.0f;
        self->velocity.y = 0.0f;
        self->velocity.z = 0.0f;
    }
    if (self->HoldsSurface() && self->mode_time > 0.0f && !self->field_0x2540)
        fn_71009453a0(reinterpret_cast<UnkDriveBall_l9453a0*>(self));
}
