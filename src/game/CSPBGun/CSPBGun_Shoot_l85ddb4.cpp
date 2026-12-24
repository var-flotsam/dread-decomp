// CSPBGun's unit (1317): fires one shot: takes one from the gun, gives it its place, direction and strength and the
// part of the owner's velocity that goes the shot's way, and starts it in the sub-area it is in (else in the
// camera's). False when the gun has no shot to give.
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/CGrabComponent.h"
#include "game/UnkBeamVec_ovb0138.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2577.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkSPBGun_l85db1c;
struct UnkSPBShot_l85db1c;
struct UnkBeamGun_l82fab0;
struct UnkLineCheck_l82fab0;
struct UnkAreaMgr_b189;
struct UnkAreaObject_b189;

struct UnkMovement_l85ddb4 {
    u8 pad_0x0[0x10c];
    Vector3 velocity;  // 0x10c
};

struct UnkOwner_l85ddb4 {
    u8 pad_0x0[0x1f0];
    UnkMovement_l85ddb4* movement;  // 0x1f0
    u8 pad_0x1f8[0x68];
    void* grab;  // 0x260
};

// The shot fired.
struct UnkProjectile_l85ddb4 {
    u8 pad_0x0[0x10];
    f32 field_0x10;
    f32 field_0x14;
    f32 field_0x18;
    f32 field_0x1c;
    u32 field_0x20;
    u8 pad_0x24[0x68];
    u32 field_0x8c;
    u8 pad_0x90[0x10];
    Vector3 owner_velocity;  // 0xa0
    u8 pad_0xac[0xc];
    Vector3 direction;       // 0xb8
    Vector3 side;            // 0xc4
    CVector3D position;      // 0xd0
    CVector3D last_position;  // 0xdc
    u8 pad_0xe8[0x62];
    bool field_0x14a;

    void SetStrength(u32 kind, f32 a, f32 b) {
        field_0x20 = kind;
        field_0x14 = a;
        field_0x10 = b;
    }
};
static_assert(__builtin_offsetof(UnkProjectile_l85ddb4, field_0x14a) == 0x14a, "UnkProjectile_l85ddb4 layout");

struct UnkGun_l85ddb4;

struct UnkGunVtable_l85ddb4 {
    void* slots_0x0[8];
    UnkProjectile_l85ddb4* (*vf_0x40)(UnkGun_l85ddb4*);
    void* slots_0x48[39];
    f32 (*vf_0x180)(UnkGun_l85ddb4*);
    f32 (*vf_0x188)(UnkGun_l85ddb4*);
    void* slot_0x190;
    u32 (*vf_0x198)(UnkGun_l85ddb4*);
    f32 (*vf_0x1a0)(UnkGun_l85ddb4*);
    f32 (*vf_0x1a8)(UnkGun_l85ddb4*);
};
static_assert(__builtin_offsetof(UnkGunVtable_l85ddb4, vf_0x1a8) == 0x1a8, "UnkGunVtable_l85ddb4 layout");

// The gun as this function reads it.
struct UnkGun_l85ddb4 {
    UnkGunVtable_l85ddb4* vtable;
    u8 pad_0x8[0x10];
    UnkOwner_l85ddb4* owner;  // 0x18
};

struct UnkCameraArea_l85ddb4 {
    u8 pad_0x0[0x10];
    UnkAreaObject_b189* object;  // 0x10
};

struct UnkCameraHolder_l85ddb4 {
    u8 pad_0x0[0xc38];
    UnkCameraArea_l85ddb4* area;  // 0xc38
};

UnkAreaObject_b189* fn_7100eeb730(UnkAreaMgr_b189* self, const base::math::CVector2D* pos);
bool fn_710082fab0(UnkBeamGun_l82fab0* self, const Vector3* pos, const Vector3* dir, UnkLineCheck_l82fab0* check,
                   bool use_tree);
// Starts the shot for the gun and its owner in a sub-area.
struct UnkShot_lecc424;
struct UnkShotParams_lecc424;
struct UnkShotSource_lecc424;
struct UnkWeakTarget;
void fn_7100ecc424(UnkShot_lecc424* self, const UnkShotParams_lecc424* params, UnkWeakTarget* shooter,
                   UnkShotSource_lecc424* source, void* arg, bool flag);

static inline UnkManager* SubAreaManager() {
    UnkManager* manager = g_unk_7101d47360;
    if (!manager) {
        manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }
    return manager;
}

static inline UnkAreaObject_b189* AreaAt(UnkManager* manager, const UnkBeamVec_ovb0138* pos) {
    CVector2D point;
    fn_710007b430(&point, reinterpret_cast<const CVector3D*>(pos));
    return fn_7100eeb730(reinterpret_cast<UnkAreaMgr_b189*>(manager), &point);
}

static inline UnkAreaObject_b189* CameraArea() {
    auto* holder = static_cast<UnkCameraHolder_l85ddb4*>(fn_7100defcec(g_unk_7101d47310));
    return holder && holder->area ? holder->area->object : nullptr;
}

// The owner's velocity as far as it goes the way of a shot fired along `dir` from the arm position `arm`.
static inline Vector3 OwnerVelocity(const UnkGun_l85ddb4* gun, const UnkBeamVec_ovb0138* dir, u32 arm) {
    if (!gun->owner || (gun->owner->grab && fn_710113d83c(gun->owner->grab)))
        return Vector3(0.0f, 0.0f, 0.0f);
    Vector3 velocity(0.0f, 0.0f, 0.0f);
    if (gun->owner->movement)
        velocity = gun->owner->movement->velocity;
    switch (arm) {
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
    if (velocity.x > 0.0f && dir->x <= 0.0f)
        velocity.x = 0.0f;
    else if (velocity.x < 0.0f && dir->x >= 0.0f)
        velocity.x = 0.0f;
    bool not_falling = !(velocity.y < 0.0f);
    if (velocity.y > 0.0f && dir->y <= 0.0f)
        velocity.y = 0.0f;
    else if (dir->y >= 0.0f && !not_falling)
        velocity.y = 0.0f;
    return velocity;
}

bool fn_710085ddb4(UnkSPBGun_l85db1c* self, UnkSPBShot_l85db1c* shot, const UnkBeamVec_ovb0138* pos,
                   const UnkBeamVec_ovb0138* dir, const UnkBeamVec_ovb0138* side, u32 id) {
    UnkGun_l85ddb4* gun = reinterpret_cast<UnkGun_l85ddb4*>(self);
    UnkProjectile_l85ddb4* projectile = gun->vtable->vf_0x40(gun);
    if (!projectile)
        return false;
    projectile->last_position = projectile->position;
    reinterpret_cast<Vector3&>(projectile->position) = *reinterpret_cast<const Vector3*>(pos);
    projectile->direction = *reinterpret_cast<const Vector3*>(dir);
    projectile->SetStrength(gun->vtable->vf_0x198(gun), gun->vtable->vf_0x180(gun), gun->vtable->vf_0x188(gun));
    projectile->field_0x18 = gun->vtable->vf_0x1a0(gun);
    projectile->field_0x1c = gun->vtable->vf_0x1a8(gun);
    projectile->side = *reinterpret_cast<const Vector3*>(side);
    projectile->field_0x8c = 0;
    projectile->owner_velocity = OwnerVelocity(gun, dir, id);

    UnkAreaObject_b189* area = AreaAt(SubAreaManager(), pos);
    if (!area)
        area = CameraArea();
    fn_7100ecc424(reinterpret_cast<UnkShot_lecc424*>(projectile), reinterpret_cast<const UnkShotParams_lecc424*>(shot),
                  reinterpret_cast<UnkWeakTarget*>(gun), reinterpret_cast<UnkShotSource_lecc424*>(gun->owner), area,
                  false);
    if (fn_710082fab0(reinterpret_cast<UnkBeamGun_l82fab0*>(self), reinterpret_cast<const Vector3*>(pos),
                      reinterpret_cast<const Vector3*>(dir), reinterpret_cast<UnkLineCheck_l82fab0*>(projectile), false))
        projectile->field_0x14a = false;
    return true;
}
