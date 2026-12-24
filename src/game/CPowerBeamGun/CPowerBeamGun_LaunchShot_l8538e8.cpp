// CPowerBeamGun's unit (tools/tu_map.py unit 1312): launches one shot. Takes a shot from the gun (slot 0x40), sets
// its place, direction, damage and start velocity, and hands it to the shot manager with the sub-area it is in; a
// shot whose way from the gun is blocked loses a flag.
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/CGrabComponent.h"
#include "game/UnkBeamVec_ovb0138.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2577.h"
#include "reflected/CPowerBeamGun/CTunablePowerBeam.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkBeamShot_ovb0138;
struct UnkPowerBeamGun_ovb0138;
struct UnkShot_lecc424;
struct UnkShotParams_lecc424;
struct UnkShotSource_lecc424;
struct UnkWeakTarget;
struct UnkBeamGun_l82fab0;
struct UnkLineCheck_l82fab0;
struct UnkAreaMgr_b189;
struct UnkAreaObject_b189;

struct UnkBeamPhysics_l8538e8 {
    u8 pad_0x0[0x10c];
    Vector3 velocity;  // 0x10c
};

struct UnkBeamOwner_l8538e8 {
    u8 pad_0x0[0x1f0];
    UnkBeamPhysics_l8538e8* physics;  // 0x1f0
    u8 pad_0x1f8[0x260 - 0x1f8];
    void* grab;  // 0x260
};

struct UnkLaunchedShot_l8538e8 {
    u8 pad_0x0[0x10];
    f32 field_0x10;
    f32 damage;  // 0x14
    f32 field_0x18;
    f32 field_0x1c;
    u32 flags;  // 0x20
    u8 pad_0x24[0x8c - 0x24];
    f32 field_0x8c;
    u8 pad_0x90[0x10];
    Vector3 start_velocity;  // 0xa0
    u8 pad_0xac[0xc];
    Vector3 direction;  // 0xb8
    Vector3 side;       // 0xc4
    CVector3D position;       // 0xd0
    CVector3D last_position;  // 0xdc
    u8 pad_0xe8[0x14a - 0xe8];
    bool field_0x14a;

    void SetDamage(u32 flags_, f32 damage_, f32 value) {
        flags = flags_;
        damage = damage_;
        field_0x10 = value;
    }
};
static_assert(__builtin_offsetof(UnkLaunchedShot_l8538e8, field_0x14a) == 0x14a, "layout");

struct UnkPowerBeamGun_l8538e8 {
    void** vtable;
    u8 pad_0x8[0x10];
    UnkBeamOwner_l8538e8* owner;  // 0x18

    // Slot 0x40: a shot of the kind `params` asks for, or null.
    UnkLaunchedShot_l8538e8* NewShot(const UnkBeamShot_ovb0138* params) {
        typedef UnkLaunchedShot_l8538e8* (*Fn)(UnkPowerBeamGun_l8538e8*, const UnkBeamShot_ovb0138*);
        return reinterpret_cast<Fn>(vtable[0x40 / 8])(this, params);
    }
    f32 vf_0x180() { return reinterpret_cast<f32 (*)(UnkPowerBeamGun_l8538e8*)>(vtable[0x180 / 8])(this); }
    f32 vf_0x188() { return reinterpret_cast<f32 (*)(UnkPowerBeamGun_l8538e8*)>(vtable[0x188 / 8])(this); }
    f32 vf_0x1a0() { return reinterpret_cast<f32 (*)(UnkPowerBeamGun_l8538e8*)>(vtable[0x1a0 / 8])(this); }
    f32 vf_0x1a8() { return reinterpret_cast<f32 (*)(UnkPowerBeamGun_l8538e8*)>(vtable[0x1a8 / 8])(this); }
};

struct UnkBeamCameras_l8538e8 {
    u8 pad_0x0[0xc38];
    struct Handle {
        u8 pad_0x0[0x10];
        void* target;  // 0x10
    }* area;  // 0xc38
};

struct UnkPowerBeamTunable_l8538e8 {
    u8 pad_0x0[0x38];
    f32 field_0x38;
};
extern CPowerBeamGun::CTunablePowerBeam g_tunable_power_beam;

void fn_7100ecc424(UnkShot_lecc424* self, const UnkShotParams_lecc424* params, UnkWeakTarget* shooter,
                   UnkShotSource_lecc424* source, void* arg, bool flag);
bool fn_710082fab0(UnkBeamGun_l82fab0* self, const Vector3* pos, const Vector3* dir, UnkLineCheck_l82fab0* check,
                   bool use_tree);
UnkAreaObject_b189* fn_7100eeb730(UnkAreaMgr_b189* self, const base::math::CVector2D* pos);

// The owner's velocity a shot fired along `direction` starts with: none of it against the shot.
static inline Vector3 StartVelocity(const UnkPowerBeamGun_l8538e8* self, const Vector3& direction, u32 aim) {
    if (!self->owner || (self->owner->grab && fn_710113d83c(self->owner->grab)))
        return Vector3(0.0f, 0.0f, 0.0f);
    Vector3 velocity(0.0f, 0.0f, 0.0f);
    if (UnkBeamPhysics_l8538e8* physics = self->owner->physics)
        velocity = physics->velocity;
    switch (aim) {
    case 1:
        velocity.x = 0.0f;
        if (velocity.y < 0.0f)
            velocity.y = 0.0f;
        break;
    case 5:
        velocity.x = 0.0f;
        if (velocity.y > 0.0f)
            velocity.y = 0.0f;
        break;
    case 0:
    case 2:
    case 3:
    case 4:
        velocity.y = 0.0f;
        break;
    }
    if (velocity.x > 0.0f && direction.x <= 0.0f)
        velocity.x = 0.0f;
    else if (velocity.x < 0.0f && direction.x >= 0.0f)
        velocity.x = 0.0f;
    if (velocity.y > 0.0f && direction.y <= 0.0f)
        velocity.y = 0.0f;
    else if (velocity.y < 0.0f && direction.y >= 0.0f)
        velocity.y = 0.0f;
    return velocity;
}

static inline UnkManager* AreaManager() {
    UnkManager* manager = g_unk_7101d47360;
    if (!manager) {
        manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }
    return manager;
}

// The sub-area at a position, or the camera's when there is none.
static inline void* AreaAt(const Vector3& position) {
    UnkManager* manager = AreaManager();
    CVector2D point;
    fn_710007b430(&point, reinterpret_cast<const CVector3D*>(&position));
    if (UnkAreaObject_b189* area = fn_7100eeb730(reinterpret_cast<UnkAreaMgr_b189*>(manager), &point))
        return area;
    auto* cameras = static_cast<UnkBeamCameras_l8538e8*>(fn_7100defcec(g_unk_7101d47310));
    return cameras && cameras->area ? cameras->area->target : nullptr;
}

bool fn_71008538e8(UnkPowerBeamGun_ovb0138* gun, UnkBeamShot_ovb0138* params, const UnkBeamVec_ovb0138& pos,
                   const UnkBeamVec_ovb0138& dir, const UnkBeamVec_ovb0138& side_dir, u32 id, bool flag) {
    auto* self = reinterpret_cast<UnkPowerBeamGun_l8538e8*>(gun);
    const Vector3& position = reinterpret_cast<const Vector3&>(pos);
    const Vector3& direction = reinterpret_cast<const Vector3&>(dir);
    const Vector3& side = reinterpret_cast<const Vector3&>(side_dir);
    UnkLaunchedShot_l8538e8* shot = self->NewShot(params);
    if (!shot)
        return false;

    shot->last_position = shot->position;
    *reinterpret_cast<Vector3*>(&shot->position) = position;
    shot->direction = direction;
    u32 flags = shot->flags;
    f32 damage = self->vf_0x180();
    f32 value = self->vf_0x188();
    shot->SetDamage(flags, damage, value);
    shot->field_0x18 = self->vf_0x1a0();
    shot->field_0x1c = self->vf_0x1a8();
    shot->side = side;
    if (side.x * side.x + side.y * side.y + side.z * side.z > 1.0f)
        shot->field_0x8c = reinterpret_cast<const UnkPowerBeamTunable_l8538e8*>(&g_tunable_power_beam)->field_0x38;
    shot->start_velocity = StartVelocity(self, direction, id);

    void* area = AreaAt(position);
    fn_7100ecc424(reinterpret_cast<UnkShot_lecc424*>(shot), reinterpret_cast<const UnkShotParams_lecc424*>(params),
                  reinterpret_cast<UnkWeakTarget*>(self), reinterpret_cast<UnkShotSource_lecc424*>(self->owner), area,
                  false);
    if (!flag && fn_710082fab0(reinterpret_cast<UnkBeamGun_l82fab0*>(self), &position, &direction,
                               reinterpret_cast<UnkLineCheck_l82fab0*>(shot), false))
        shot->field_0x14a = false;
    return true;
}
