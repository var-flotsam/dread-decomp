// CInfesterBallAIComponent's unit: stops the roll, optionally turning round, then hands the mover and the
// owner's animation the new facing.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/IsNear.h"
#include "base/math/Vector3.h"
#include "game/CEnemyMovement.h"
#include "game/behaviortree/CGoToSideAction.h"
#include "game/behaviortree/CSetAnimDependsOnDirAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::Vector3;

// A vector with a flag saying whether it is set.
struct UnkOptVector_l5cfdc0 {
    Vector3 value;
    bool set;

    UnkOptVector_l5cfdc0() : value(0.0f, 0.0f, 0.0f), set(false) {}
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
struct UnkRollDir_l5cfdc0 {
    f32 x;
    f32 y;

    UnkRollDir_l5cfdc0(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkRollDir_l5cfdc0(const UnkRollDir_l5cfdc0& o) : x(o.x), y(o.y) {}
    UnkRollDir_l5cfdc0& operator=(const UnkRollDir_l5cfdc0& o) {
        x = o.x;
        y = o.y;
        return *this;
    }
    UnkRollDir_l5cfdc0 operator-() const { return UnkRollDir_l5cfdc0(-x, -y); }

    static UnkRollDir_l5cfdc0 Side(bool backwards) {
        const UnkRollDir_l5cfdc0 right(1.0f, 0.0f);
        return backwards ? right : -right;
    }
};

// The mover at +0x146c8: its move direction (+0x40) and its last non-zero one (+0x70).
struct UnkInfesterMover_l5cfdc0 {
    void** vtable;
    u8 pad_0x8[0x38];
    Vector3 dir;  // 0x40
    u8 pad_0x4c[0x24];
    Vector3 last_dir;  // 0x70

    void SetDirection(const Vector3& v) { dir = v; }
    void SetLastDirection(const Vector3& v) {
        if (!(IsNear(v.x, 0.0f) && IsNear(v.y, 0.0f)))
            last_dir = v;
    }
};

// The block handed to the mover (fn_71010c7e6c).
struct UnkMoverParams_l5cfdc0 {
    void** vtable;
    f32 field_0x8;
    u8 field_0xc;
    u8 pad_0xd[7];
    u8 field_0x14;
    u8 pad_0x15[3];
    base::math::CVector3D field_0x18;
    bool field_0x24;
    u8 pad_0x25[3];
    base::math::CVector3D field_0x28;
    bool field_0x34;
    u8 pad_0x35[3];
    u32 field_0x38;
    u8 pad_0x3c;
    u8 field_0x3d;
    u8 field_0x3e;
    u8 field_0x3f;
    u8 pad_0x40;
    u8 field_0x41;
    u8 pad_0x42[2];
    base::math::CVector3D field_0x44;
    bool field_0x50;
    u8 pad_0x51;
    u8 field_0x52;
};

// The kind-6 block handed to fn_71006f4b0c.
struct UnkAnimParams_l5cfdc0 {
    void** vtable;
    UnkOptVector_l5cfdc0 dir;  // 0x8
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

struct UnkInfesterMovement_l5cfdc0 {
    void** vtable;
    u8 pad_0x8[0xf1];
    bool active;  // 0xf9
};

struct UnkInfesterOwner_l5cfdc0 {
    u8 pad_0x0[0x1f0];
    UnkInfesterMovement_l5cfdc0* movement;  // 0x1f0
    u8 pad_0x1f8[0x298 - 0x1f8];
    void* anim;  // 0x298
};

struct UnkInfesterBallAI_l5cfdc0 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkInfesterOwner_l5cfdc0* owner;  // 0x30
    u8 pad_0x38[0x146c8 - 0x38];
    UnkInfesterMover_l5cfdc0* mover;  // 0x146c8
    u8 pad_0x146d0[8];
    UnkPair_l5cfdc0 field_0x146d8;
    u8 pad_0x146e8[0x20];
    u32 state;  // 0x14708
    u8 pad_0x1470c[1];
    bool backwards;  // 0x1470d
    u8 pad_0x1470e[3];
    bool field_0x14711;
    u8 pad_0x14712[2];
    bool has_path;  // 0x14714
    u8 pad_0x14715[0x63];
    UnkRollDir_l5cfdc0 direction;  // 0x14778

    Vector3 Direction() const { return Vector3(direction.x, direction.y, 0.0f); }
};
static_assert(__builtin_offsetof(UnkInfesterBallAI_l5cfdc0, field_0x146d8) == 0x146d8, "layout");
static_assert(__builtin_offsetof(UnkInfesterBallAI_l5cfdc0, direction) == 0x14778, "layout");

void fn_71005cfdc0(UnkInfesterBallAI_l5cfdc0* self, bool turn) {
    if (self->state != 1)
        self->state = 1;
    if (turn) {
        self->backwards = !self->backwards;
        self->direction = UnkRollDir_l5cfdc0::Side(self->backwards);
    }
    self->field_0x14711 = false;
    self->has_path = false;

    UnkMoverParams_l5cfdc0 params;
    params.field_0x14 = 0;
    params.field_0x18 = {};
    params.field_0x24 = false;
    params.field_0x28 = {};
    params.field_0x34 = false;
    params.vtable = g_unk_7101a24db8 + 2;
    params.field_0x3d = 0;
    params.field_0x41 = 0;
    params.field_0x52 = 0;
    params.field_0x44 = {};
    params.field_0x50 = false;
    params.field_0x38 = 1;
    params.field_0x8 = 1.0f;
    params.field_0xc = 1;
    params.field_0x3e = 1;
    params.field_0x3f = 1;
    fn_71010c7e6c(reinterpret_cast<UnkEffectSink*>(self->mover), &params, 1);

    self->mover->SetDirection(self->Direction());
    self->mover->SetLastDirection(self->Direction());

    reinterpret_cast<void (*)(UnkInfesterBallAI_l5cfdc0*)>(self->vtable[0x3d8 / 8])(self);
    UnkInfesterMovement_l5cfdc0* movement = self->owner->movement;
    if (movement->active) {
        movement->active = false;
        reinterpret_cast<void (*)(UnkInfesterMovement_l5cfdc0*)>(movement->vtable[0x260 / 8])(movement);
    }

    UnkAnimParams_l5cfdc0 anim;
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
}
