// Unit 1125: the step after the base's: while the owner has a movement, the velocity restarts from the owner's,
// takes this step's acceleration and is limited at the owner's position; a movement in mode 3 is then sent the
// direction and the speed as a share of its maximum.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CEnemyMovement.h"
#include "game/CMovementComponent.h"
#include "game/UnkActor.h"
#include "game/UnkKraidCreatureVec.h"
#include "game/UnkTU1124.h"
#include "game/UnkTU2523.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct Unk2_7100703fec {
    f32 x;
    f32 y;
    f32 z;
    Unk2_7100703fec(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    Unk2_7100703fec(const Unk2_7100703fec& other) : x(other.x), y(other.y), z(other.z) {}
    Unk2_7100703fec& operator=(const Unk2_7100703fec& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

struct UnkSteerMovement_l703dd4 {
    u8 pad_0x0[0x3cc];
    u32 limit_mode;  // 0x3cc
};

struct UnkSteer_l703dd4 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x100 - 0x38];
    CVector3D velocity;  // 0x100
};
static_assert(__builtin_offsetof(UnkSteer_l703dd4, velocity) == 0x100, "layout");

struct Unk1_7100703fec;
Unk2_7100703fec fn_7100703fec(Unk1_7100703fec* self);
struct UnkSelf_l70419c;
void fn_710070419c(UnkSelf_l70419c* self, f32 dt, const CVector2D* at, u32 mode, CVector3D* velocity, f32 limit);

template <class T>
struct UnkOpt_l703dd4 {
    T value;
    bool has;
};

// The block sent to the effect sink (vtable g_unk_7101a2e208, kind 3).
struct UnkSinkParams_l703dd4 {
    void** vtable;
    UnkOpt_l703dd4<f32> speed;       // 0x8
    UnkOpt_l703dd4<u32> field_0x10;
    UnkOpt_l703dd4<CVector3D> facing;  // 0x18
    UnkOpt_l703dd4<CVector3D> dir;     // 0x28
    u32 kind;                          // 0x38
    u8 field_0x3c;
    bool field_0x3d;
};
static_assert(__builtin_offsetof(UnkSinkParams_l703dd4, kind) == 0x38, "layout");

static inline f32 Length(const CVector3D& v) {
    return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
}

static inline CVector3D Normalized(const CVector3D& v) {
    f32 scale = 1.0f / (Length(v) + 0.0001f);
    return {v.x * scale, v.y * scale, v.z * scale};
}

static inline f32 Clamp01(f32 v) {
    if (v <= 0.0f)
        return 0.0f;
    return !(v >= 1.0f) ? v : 1.0f;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100703dd4(UnkSteer_l703dd4* self, f32 dt) {
    fn_71007038c0(reinterpret_cast<UnkTU1123_b257c*>(self));
    void* movement = self->owner->field_0x218;
    if (!movement)
        return;

    {
        UnkKraidCreatureVec current = fn_7100d7be08(self->owner);
        self->velocity.x = current.x;
        self->velocity.y = current.y;
        self->velocity.z = current.z;
    }
    Unk2_7100703fec acceleration = fn_7100703fec(reinterpret_cast<Unk1_7100703fec*>(self));
    CVector2D position;
    {
        UnkActor* owner = self->owner;
        f32 px = owner->field_0x44;
        f32 py = owner->field_0x54;
        f32 pz = owner->field_0x64;
        CVector3D owner_position = {px, py, pz};
        fn_710007b430(&position, &owner_position);
    }
    f32 dx = acceleration.x * dt;
    f32 dy = acceleration.y * dt;
    f32 dz = acceleration.z * dt;
    f32 x = dx + self->velocity.x;
    f32 y = dy + self->velocity.y;
    f32 z = dz + self->velocity.z;
    self->velocity.x = x;
    self->velocity.y = y;
    self->velocity.z = z;
    fn_710070419c(reinterpret_cast<UnkSelf_l70419c*>(self), dt, &position,
                  static_cast<UnkSteerMovement_l703dd4*>(movement)->limit_mode, &self->velocity, 2000.0f);

    CVector3D direction = Normalized(self->velocity);
    f32 speed = Length(self->velocity);
    f32 max_speed = fn_71010d0c64(static_cast<UnkMovement_l6fe9d4*>(movement));
    if (fn_71010cc3a4(movement) != 3)
        return;

    UnkSinkParams_l703dd4 params;
    params.vtable = g_unk_7101a2e208 + 2;
    params.field_0x10.has = false;
    params.field_0x3d = false;
    params.speed.value = Clamp01(speed / max_speed);
    params.kind = 3;
    params.dir.value = direction;
    params.dir.has = true;
    params.facing.value = direction;
    params.facing.has = true;
    params.speed.has = true;
    fn_71010c7e6c(static_cast<UnkEffectSink*>(self->owner->field_0x218), &params, 1);
}
