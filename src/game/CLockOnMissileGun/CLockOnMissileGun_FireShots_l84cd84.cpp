// CLockOnMissileGun's unit (tools/tu_map.py unit 1308): fires at the current locked-on target. Takes three missiles
// from the ammunition, plays the shot's sounds and launches the target's three missiles, one a call or all at once
// as the tunables say, then goes on to the next target.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CGrabComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/CShotManager/CTunableShotManager.h"
#include "game/UnkBeamAnimation_ovb0138.h"
#include "game/UnkBeamVec_ovb0138.h"
#include "game/UnkBombLaying.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkHyperBeamSoundHandle.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU437.h"
#include "game/UnkTU54.h"
#include "game_s2/UnkRefObject.h"
#include "types.h"

#include <new>

using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkCinematic_l197290;
struct UnkGrappleAnswer_b50;
struct UnkLockOnMissileGun;
struct UnkMissileGun_ovb0103;

// A locked-on target.
#pragma pack(push, 4)
struct UnkLockOnTarget_l84cd84 {
    UnkRefObject* object = nullptr;
    u32 field_0x8 = 0;
    u32 field_0xc = 0;
    u32 field_0x10 = 0;
    bool field_0x14 = true;
    bool field_0x15 = false;
};
#pragma pack(pop)
static_assert(sizeof(UnkLockOnTarget_l84cd84) == 0x18, "layout");

struct UnkMissileOwnerPhysics_l84cd84 {
    u8 pad_0x0[0x10c];
    Vector3 velocity;  // 0x10c
};

struct UnkMissileOwner_l84cd84 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x1f0 - 0x68];
    UnkMissileOwnerPhysics_l84cd84* physics;  // 0x1f0
    u8 pad_0x1f8[0x220 - 0x1f8];
    ReflectedObject* animation;  // 0x220
    void* model_updater;         // 0x228
    u8 pad_0x230[0x260 - 0x230];
    void* grab;  // 0x260
    u8 pad_0x268[0x2b0 - 0x268];
    void* field_0x2b0;
};

struct UnkLockOnGun_l84cd84 {
    void** vtable;
    u64 field_0x8;
    base::global::CStrId projectile_def;  // 0x10
    UnkMissileOwner_l84cd84* owner;       // 0x18
    u8 pad_0x20[0x1874 - 0x20];
    u32 weapon_type;  // 0x1874
    u8 pad_0x1878[0x1920 - 0x1878];
    base::UnkCountedArray<UnkLockOnTarget_l84cd84, 5> targets;  // 0x1920
    bool firing;                                               // 0x199c
    u8 pad_0x199d[0x1b];
    u32 target;  // 0x19b8: the target being fired at
    u32 shot;    // 0x19bc: how many of its three missiles are out

    f32 vf_0x180() { return reinterpret_cast<f32 (*)(UnkLockOnGun_l84cd84*)>(vtable[0x180 / 8])(this); }
    s32 vf_0x198() { return reinterpret_cast<s32 (*)(UnkLockOnGun_l84cd84*)>(vtable[0x198 / 8])(this); }
    f32 vf_0x1a0() { return reinterpret_cast<f32 (*)(UnkLockOnGun_l84cd84*)>(vtable[0x1a0 / 8])(this); }
    f32 vf_0x1a8() { return reinterpret_cast<f32 (*)(UnkLockOnGun_l84cd84*)>(vtable[0x1a8 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkLockOnGun_l84cd84, firing) == 0x199c, "layout");
static_assert(__builtin_offsetof(UnkLockOnGun_l84cd84, target) == 0x19b8, "layout");

struct UnkLockOnMissileMovement_l84cd84 {
    void** vtable;
    u8 pad_0x8[0x38];
    Vector3 direction;  // 0x40
    u8 pad_0x4c[0x238 - 0x4c];
    Vector3 start_velocity;  // 0x238
    u8 pad_0x244[0x348 - 0x244];
    u8 request[0xb4];  // 0x348
    s32 field_0x3fc;
    u8 pad_0x400[0x8];
    f32 field_0x408;
    f32 field_0x40c;

    void vf_0x290(UnkMissileOwner_l84cd84* owner) {
        reinterpret_cast<void (*)(UnkLockOnMissileMovement_l84cd84*, UnkMissileOwner_l84cd84*)>(vtable[0x290 / 8])(this,
                                                                                                                 owner);
    }
    void vf_0x2b8(UnkLockOnGun_l84cd84* gun) {
        reinterpret_cast<void (*)(UnkLockOnMissileMovement_l84cd84*, UnkLockOnGun_l84cd84*)>(vtable[0x2b8 / 8])(this,
                                                                                                              gun);
    }
    void vf_0x2c0() {
        reinterpret_cast<void (*)(UnkLockOnMissileMovement_l84cd84*)>(vtable[0x2c0 / 8])(this);
    }
};
static_assert(__builtin_offsetof(UnkLockOnMissileMovement_l84cd84, field_0x40c) == 0x40c, "layout");

struct UnkMissileEntityScale_l84cd84 {
    u8 pad_0x0[0x94];
    Vector3 scale;  // 0x94
};

struct UnkLockOnTunable_l84cd84 {
    u8 pad_0x0[0x28];
    bool field_0x28;
    bool one_shot_a_call;  // 0x29
};
extern base::reflection::UnkTunable g_tunable_lock_on_missile;
extern const f32 g_unk_7101a78468[15];  // the angle off the aim of each target's three missiles

void CMissileBaseGun_ConsumeOneAmmo(UnkMissileGun_ovb0103* self);
UnkCinematic_l197290* fn_710084d7f0(void* owner);  // The entity's lock-on missile movement, or null.
// Gives the missile its target.
void fn_7100ab804c(UnkLockOnMissileMovement_l84cd84* movement, UnkLockOnTarget_l84cd84* target);
struct UnkMissileGun_l84f30c;
struct UnkMissileOwner_l84f30c;
struct UnkCaster_l84f30c;
bool fn_710084f30c(UnkMissileGun_l84f30c* self, const Vector3* pos, const Vector3* dir,
                   UnkMissileOwner_l84f30c* owner, UnkCaster_l84f30c* caster);

static inline Vector3 Position(const UnkMissileOwner_l84cd84* owner) {
    return Vector3(owner->x, owner->y, owner->z);
}

static inline const base::math::CVector3D* AsCVector(const Vector3& v) {
    return reinterpret_cast<const base::math::CVector3D*>(&v);
}

// The target at `index`, the array grown with empty ones up to it.
static inline UnkLockOnTarget_l84cd84& TargetAt(base::UnkCountedArray<UnkLockOnTarget_l84cd84, 5>& targets, u32 index) {
    u32 needed = index + 1;
    if (needed > targets.count) {
        for (u32 i = targets.count; i < needed; ++i)
            new (&targets.begin()[i]) UnkLockOnTarget_l84cd84();
        targets.count = needed;
    }
    return targets.begin()[index];
}

// The part of the owner's velocity a missile fired along `direction` starts with: none of it against the shot.
static inline Vector3 StartVelocity(UnkMissileOwner_l84cd84* const& owner, u32 aim, const UnkBeamVec_ovb0138& direction) {
    if (owner->grab && fn_710113d83c(owner->grab))
        return Vector3(0.0f, 0.0f, 0.0f);
    Vector3 velocity(0.0f, 0.0f, 0.0f);
    if (UnkMissileOwnerPhysics_l84cd84* physics = owner->physics)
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

// The entity made from the gun's projectile definition, or null.
static inline UnkBombEntity* LoadMissile(UnkLockOnGun_l84cd84* self) {
    UnkBombDefType type;
    UnkBombEntity* missile;
    return LoadBombDef(g_unk_71726a0220, self->projectile_def, type, missile) ? missile : nullptr;
}

static inline Vector3 operator+(f32 a, const Vector3& v) {
    return Vector3(a + v.x, a + v.y, a + v.z);
}

static inline void SetRotation(UnkBombEntity* missile, const Vector3& rotation) {
    missile->vf_0xd8(&rotation, true);
}

static inline void LaunchMissile(UnkLockOnGun_l84cd84* self, u32 shot) {
    UnkBombEntity* missile = LoadMissile(self);
    if (!missile)
        return;
    UnkMissileOwner_l84cd84* owner = self->owner;
    f32 x = owner->x;
    f32 y = owner->y;
    f32 z = owner->z;
    UnkBeamVec_ovb0138 pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    if (void* target = owner->model_updater) {
        u64 id = GameManagerIdTable().field_0xd58.data->Key();
        fn_710117364c(target, &id, reinterpret_cast<UnkGrappleAnswer_b50*>(&pos));
    }
    UnkBeamVec_ovb0138 dir;
    dir.x = 1.0f;
    dir.y = 0.0f;
    dir.z = 0.0f;
    u32 aim = 0;
    if (ReflectedObject* animation = self->owner->animation) {
        if (fn_710009d50c(animation->refl_GetDynamicClass(), fn_7100713bb0()))
            aim = static_cast<UnkBeamAnimation_ovb0138*>(animation)->field_0x530;
        fn_710034f54c(self->owner->field_0x2b0, aim, &dir);
    }

    f32 spread = g_unk_7101a78468[(self->target * 3 + shot) % 15];
    missile->vf_0xd0(reinterpret_cast<const Vector3*>(&pos), true);
    SetRotation(missile, spread + fn_710007a7f0(Vector3(dir.x, dir.y, 0.0f)));
    reinterpret_cast<UnkMissileEntityScale_l84cd84*>(missile)->scale = Vector3(0.2f, 0.2f, 0.2f);

    auto* movement = reinterpret_cast<UnkLockOnMissileMovement_l84cd84*>(fn_710084d7f0(missile));
    if (!movement)
        return;
    s32 kind = self->vf_0x198();
    movement->vf_0x2b8(self);
    base::math::Matrix44 matrix = MakeRotationMatrixZ(spread);
    movement->direction = TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&matrix),
                                                                      reinterpret_cast<const Vector3*>(&dir));
    fn_7100ac7db4(reinterpret_cast<UnkLaidBombMovement*>(movement), "Missile", false);
    movement->vf_0x290(self->owner);
    f32 damage = self->vf_0x180();
    fn_71008c1538(reinterpret_cast<UnkRequest*>(movement->request), damage);
    movement->field_0x3fc = kind;
    movement->field_0x408 = self->vf_0x1a0();
    movement->field_0x40c = self->vf_0x1a8();
    fn_7100ab804c(movement, &TargetAt(self->targets, self->target));
    movement->start_velocity = StartVelocity(self->owner, aim, dir);
    fn_710084f30c(reinterpret_cast<UnkMissileGun_l84f30c*>(self), reinterpret_cast<const Vector3*>(&pos),
                  reinterpret_cast<const Vector3*>(&dir), reinterpret_cast<UnkMissileOwner_l84f30c*>(missile),
                  reinterpret_cast<UnkCaster_l84f30c*>(movement));
    movement->vf_0x2c0();
}

void fn_710084cd84(UnkLockOnMissileGun* gun) {
    auto* self = reinterpret_cast<UnkLockOnGun_l84cd84*>(gun);
    if (self->target >= self->targets.count) {
        self->firing = false;
        return;
    }
    if (self->shot == 0) {
        CMissileBaseGun_ConsumeOneAmmo(reinterpret_cast<UnkMissileGun_ovb0103*>(self));
        CMissileBaseGun_ConsumeOneAmmo(reinterpret_cast<UnkMissileGun_ovb0103*>(self));
        CMissileBaseGun_ConsumeOneAmmo(reinterpret_cast<UnkMissileGun_ovb0103*>(self));
    }
    fn_7100ed6910(g_unk_71726af0b0, AsCVector(Position(self->owner)), self->weapon_type, 3, 0);
    fn_7100ed6910(g_unk_71726af0b0, AsCVector(Position(self->owner)), self->weapon_type, 1, 0);

    s32 shot = self->shot;
    while (shot < 3) {
        LaunchMissile(self, shot);
        ++shot;
        ++self->shot;
        if (reinterpret_cast<const UnkLockOnTunable_l84cd84*>(&g_tunable_lock_on_missile)->one_shot_a_call)
            break;
    }
    if (self->shot >= 3) {
        ++self->target;
        self->shot = 0;
    }
}
