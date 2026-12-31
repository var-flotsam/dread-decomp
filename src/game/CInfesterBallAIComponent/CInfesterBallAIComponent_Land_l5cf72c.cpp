// CInfesterBallAIComponent's unit: finishes a pending turn, then on landing stops the mover and sets the
// ball's velocity and facing from the surface it rests on.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/IsNear.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CEnemyMovement.h"
#include "game/CMovementComponent.h"
#include "game/behaviortree/CGoToSideAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::Matrix44;
using base::math::Vector3;

struct UnkInfesterBallAI_l5cfdc0;
void fn_71005cfdc0(UnkInfesterBallAI_l5cfdc0* self, bool turn);

// A vector with a flag saying whether it is set.
struct UnkOptVector_l5cf72c {
    Vector3 value;
    bool set;

    UnkOptVector_l5cf72c() { __builtin_memset(this, 0, 13); }
    void Set(const Vector3& v) {
        value = v;
        set = true;
    }
};

struct UnkPair_l5cfdc0 {
    u64 first;
    u64 second;
};

// The roll's direction in the plane, copied member by member.
struct UnkRollDir_l5cf72c {
    f32 x;
    f32 y;
};

// The mover at +0x146c8: its move direction (+0x40), its last non-zero one (+0x70) and whether it runs.
struct UnkInfesterMover_l5cf72c {
    void** vtable;
    u8 pad_0x8[0x38];
    Vector3 dir;  // 0x40
    u8 pad_0x4c[0x24];
    Vector3 last_dir;  // 0x70
    u8 pad_0x7c[0xf9 - 0x7c];
    u8 active;  // 0xf9

    void SetDirection(const Vector3& v) { dir = v; }
    void SetLastDirection(const Vector3& v) {
        if (!(IsNear(v.x, 0.0f) && IsNear(v.y, 0.0f)))
            last_dir = v;
    }
};

// The block handed to the mover (fn_71010c7e6c) when it stops.
struct UnkStopParams_l5cf72c {
    void** vtable;
    f32 field_0x8;
    u8 field_0xc;
    u8 pad_0xd[7];
    u8 field_0x14;
    u8 pad_0x15[3];
    UnkOptVector_l5cf72c field_0x18;
    UnkOptVector_l5cf72c field_0x28;
    u32 field_0x38;

    UnkStopParams_l5cf72c() : field_0x14(0) {
        vtable = reinterpret_cast<void**>(g_unk_7101a2e1c0) + 2;
        field_0x38 = 2;
    }
};

// The kind-6 block handed to fn_71006f4b0c.
struct UnkAnimParams_l5cf72c {
    void** vtable;
    UnkOptVector_l5cf72c dir;  // 0x8
    f32 field_0x18;
    u8 field_0x1c;
    u8 pad_0x1d[3];
    UnkPair_l5cfdc0 field_0x20;
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;
    u8 field_0x38;
    u8 field_0x39;
};

struct UnkInfesterOwner_l5cf72c {
    u8 pad_0x0[0x298];
    void* anim;  // 0x298
};

// The ball's speed tunables at +0x146d0.
struct UnkInfesterSpeed_l5cf72c {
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
    virtual f32 Speed(UnkInfesterOwner_l5cf72c* owner);  // 0xb0

    u8 pad_0x8[0x524 - 0x8];
    f32 fall_scale;  // 0x524
};

// What the ball rests on; its transform is at +0x38.
struct UnkInfesterSurface_l5cf72c {
    u8 pad_0x0[0x38];
    Matrix44 transform;  // 0x38
};

struct UnkInfesterBallAI_l5cf72c {
    u8 pad_0x0[0x30];
    UnkInfesterOwner_l5cf72c* owner;  // 0x30
    u8 pad_0x38[0x146c8 - 0x38];
    UnkMovement_71010d08d4* mover;  // 0x146c8
    UnkInfesterSpeed_l5cf72c* speed;  // 0x146d0
    UnkPair_l5cfdc0 field_0x146d8;
    u8 pad_0x146e8[8];
    UnkInfesterSurface_l5cf72c* surface;  // 0x146f0
    u8 pad_0x146f8[0x15];
    u8 backwards;  // 0x1470d
    u8 pad_0x1470e;
    bool turn_pending;  // 0x1470f
    bool land_pending;  // 0x14710
    u8 pad_0x14711;
    bool landed;  // 0x14712
    u8 pad_0x14713[0x51];
    Vector3 velocity;  // 0x14764
    u8 pad_0x14770[8];
    UnkRollDir_l5cf72c direction;  // 0x14778

    UnkInfesterMover_l5cf72c* Mover() const { return reinterpret_cast<UnkInfesterMover_l5cf72c*>(mover); }
    Vector3 Direction() const { return Vector3(direction.x, direction.y, 0.0f); }
    const Matrix44& SurfaceMatrix() const { return fn_710002614c(&surface->transform); }
};
static_assert(__builtin_offsetof(UnkInfesterBallAI_l5cf72c, turn_pending) == 0x1470f, "layout");
static_assert(__builtin_offsetof(UnkInfesterBallAI_l5cf72c, velocity) == 0x14764, "layout");
static_assert(__builtin_offsetof(UnkInfesterBallAI_l5cf72c, direction) == 0x14778, "layout");

// CLEANUP(steering): fixed-store: the 13-byte clear of each unset vector (three floats and the flag)
void fn_71005cf72c(UnkInfesterBallAI_l5cf72c* self) {
    if (self->turn_pending) {
        self->turn_pending = false;
        fn_71005cfdc0(reinterpret_cast<UnkInfesterBallAI_l5cfdc0*>(self), false);
    }
    if (!self->land_pending)
        return;
    self->land_pending = false;

    UnkAnimParams_l5cf72c anim;
    anim.vtable = g_unk_7101a25fb0 + 2;
    anim.field_0x34 = 6;
    anim.field_0x20 = self->field_0x146d8;
    anim.field_0x30 = 1;
    anim.field_0x38 = self->backwards;
    anim.field_0x39 = 1;
    anim.field_0x18 = 1.0f;
    anim.field_0x1c = 1;
    anim.dir.Set(self->Direction());
    fn_71006f4b0c(self->owner->anim, &anim, 1);

    UnkInfesterMover_l5cf72c* mover = self->Mover();
    if (mover->active != 1) {
        mover->active = 1;
        reinterpret_cast<void (*)(UnkInfesterMover_l5cf72c*)>(mover->vtable[0x260 / 8])(mover);
    }

    UnkStopParams_l5cf72c params;
    fn_71010d08d4(self->mover, reinterpret_cast<const UnkMovementVec_71010d08d4*>(&g_unk_710164779c), true);
    params.field_0x8 = 0.0f;
    params.field_0xc = 1;
    self->velocity = reinterpret_cast<const Vector3&>(g_unk_710164779c);

    f32 speed;
    const f32* side;
    if (IsNear(self->SurfaceMatrix().m[5], 0.0f)) {
        const Vector3 up(0.0f, 1.0f, 0.0f);
        if (self->SurfaceMatrix().m[6] > 0.0f) {
            const Vector3 down(-up.x, -up.y, -up.z);
            params.field_0x28.Set(down);
            self->Mover()->SetDirection(down);
            self->velocity.y = self->speed->Speed(self->owner) * -0.5f;
        } else {
            params.field_0x28.Set(up);
            self->Mover()->SetDirection(up);
            self->velocity.y = self->speed->Speed(self->owner) * 0.5f;
        }
        speed = self->speed->Speed(self->owner) * self->speed->fall_scale;
        side = &self->SurfaceMatrix().m[1];
    } else {
        params.field_0x28.Set(self->Direction());
        self->Mover()->SetDirection(self->Direction());
        speed = self->speed->Speed(self->owner);
        side = &self->direction.x;
    }
    self->velocity.x = speed * ((*side > 0.0f) - (*side < 0.0f));
    fn_71010c7e6c(reinterpret_cast<UnkEffectSink*>(self->Mover()), &params, 1);
    self->Mover()->SetLastDirection(self->Direction());
    self->landed = true;
}
