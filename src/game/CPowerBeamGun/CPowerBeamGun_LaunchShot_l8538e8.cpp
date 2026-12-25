// CPowerBeamGun's unit (tools/tu_map.py unit 1312): firing and launching one shot. The launch takes a shot from the
// gun (slot 0x40), sets its place, direction, damage and start velocity, and hands it to the shot manager with the
// sub-area it is in; a shot whose way from the gun is blocked loses a flag. The fire, once the gun's slot 0x48 allows
// it, starts at the owner's position (or the point its component at +0x228 gives for the id table's string id at
// +0xd58), goes along the direction of the animation component's current bone (fn_710034f54c), launches the shot and
// plays its sound (fn_7100ed6910, kind 4 for a charged shot).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CGrabComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/CShotManager/CTunableShotManager.h"
#include "game/UnkBeamAnimation_ovb0138.h"
#include "game/UnkBeamVec_ovb0138.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkHyperBeamSoundHandle.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU437.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCameraComponent.h"
#include "reflected/CPowerBeamGun/CTunablePowerBeam.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkGrappleAnswer_b50;
struct UnkShot_lecc424;
struct UnkShotParams_lecc424;
struct UnkShotSource_lecc424;
struct UnkWeakTarget;
struct UnkBeamGun_l82fab0;
struct UnkLineCheck_l82fab0;
struct UnkAreaMgr_b189;
struct UnkAreaObject_b189;

struct UnkBeamOwner_ovb0138 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x220 - 0x68];
    ReflectedObject* animation;  // 0x220
    void* field_0x228;
    u8 pad_0x230[0x2b0 - 0x230];
    void* field_0x2b0;
};

struct UnkBeamShot_ovb0138 {
    u32 field_0x0;
    bool field_0x4;
};

struct UnkPowerBeamGun_ovb0138 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual bool vf_0x48();

    u8 pad_0x8[0x10];
    UnkBeamOwner_ovb0138* owner;  // 0x18
    u8 pad_0x20[0x1874 - 0x20];
    u32 field_0x1874;
    u8 pad_0x1878[0x8];
    bool field_0x1880;
};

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
    CCameraComponent* camera = fn_7100defcec(g_unk_7101d47310);
    return camera && camera->camera_collision ? camera->camera_collision->target : nullptr;
}

// The last two are not read.
bool fn_71008538e8(UnkPowerBeamGun_ovb0138* gun, UnkBeamShot_ovb0138* params, const UnkBeamVec_ovb0138& pos,
                   const UnkBeamVec_ovb0138& dir, const UnkBeamVec_ovb0138& side_dir, u32 id, bool flag, f32, f32) {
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

bool CPowerBeamGun_FireShot(UnkPowerBeamGun_ovb0138* self, UnkBeamShot_ovb0138* shot) {
    if (!self->owner || !self->vf_0x48())
        return false;
    self->field_0x1880 = false;
    UnkBeamOwner_ovb0138* owner = self->owner;
    f32 x = owner->x;
    f32 y = owner->y;
    f32 z = owner->z;
    UnkBeamVec_ovb0138 pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    if (void* target = owner->field_0x228) {
        u64 id = GameManagerIdTable().field_0xd58.data->Key();
        fn_710117364c(target, &id, reinterpret_cast<UnkGrappleAnswer_b50*>(&pos));
    }
    UnkBeamVec_ovb0138 dir;
    dir.x = 1.0f;
    dir.y = 0.0f;
    dir.z = 0.0f;
    u32 id = 0;
    if (ReflectedObject* animation = self->owner->animation) {
        if (fn_710009d50c(animation->refl_GetDynamicClass(), fn_7100713bb0()))
            id = static_cast<UnkBeamAnimation_ovb0138*>(animation)->field_0x530;
        fn_710034f54c(self->owner->field_0x2b0, id, &dir);
    }
    UnkBeamVec_ovb0138 side = {-dir.y, dir.x, dir.z};
    fn_71008538e8(self, shot, pos, dir, side, id, false, 0.0f, 0.0f);
    u32 kind = shot->field_0x4 ? 4 : 3;
    fn_7100ed6910(g_unk_71726af0b0, reinterpret_cast<const CVector3D*>(&pos), self->field_0x1874, kind, false);
    return true;
}
