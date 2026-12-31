// CMissileBaseGun's unit (tools/tu_map.py unit 1309): fires a missile. Once the gun's slot 0x48 allows it, takes the
// ammunition, has the actordef factory load the gun's missile, puts it at the owner's position along the direction
// the owner aims in, sets its movement up from the gun, and plays the sound.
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
#include "game/UnkAnimationComponent.h"
#include "game/UnkBeamAnimation_ovb0138.h"
#include "game/UnkBeamVec_ovb0138.h"
#include "game/UnkBombLaying.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkHyperBeamSoundHandle.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU437.h"
#include "game/UnkTU54.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCameraComponent.h"
#include "reflected/CCharClassAddWeaponTimelineSuffixTrack.h"
#include "reflected/CMissileMovement.h"
#include "reflected/EWeaponType.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkAreaMgr_b189;
struct UnkAreaObject_b189;
struct UnkGrappleAnswer_b50;
struct UnkMissileGun_ovb0103;
struct UnkRefl_fn_7100554660;
template <>
base::reflection::ReflectedObject* base::reflection::refl_FindTyped<UnkRefl_fn_7100554660>(void*);

struct UnkMissileOwnerMovement_l84ec4c {
    u8 pad_0x0[0x10c];
    Vector3 velocity;  // 0x10c
};

struct UnkMissileOwner_l84ec4c {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x1f0 - 0x68];
    UnkMissileOwnerMovement_l84ec4c* movement;  // 0x1f0
    u8 pad_0x1f8[0x220 - 0x1f8];
    ReflectedObject* animation;  // 0x220
    void* field_0x228;
    u8 pad_0x230[0x260 - 0x230];
    void* grab;  // 0x260
    u8 pad_0x268[0x2b0 - 0x268];
    void* field_0x2b0;
};

struct UnkMissileShot_l84ec4c {
    u32 kind;
    bool field_0x4;
};

// The gun with the virtual slots called here (the class in include/reflected/ has no such slots).
struct UnkMissileGun_l84ec4c {
    void** vtable;
    u8 pad_0x8[0x8];
    CStrId projectile_def;           // 0x10
    UnkMissileOwner_l84ec4c* owner;  // 0x18
    u8 pad_0x20[0x1874 - 0x20];
    u32 weapon_type;  // 0x1874

    bool vf_0x48() { return reinterpret_cast<bool (*)(UnkMissileGun_l84ec4c*)>(vtable[0x48 / 8])(this); }
    f32 vf_0x180() { return reinterpret_cast<f32 (*)(UnkMissileGun_l84ec4c*)>(vtable[0x180 / 8])(this); }
    u32 vf_0x198() { return reinterpret_cast<u32 (*)(UnkMissileGun_l84ec4c*)>(vtable[0x198 / 8])(this); }
    f32 vf_0x1a0() { return reinterpret_cast<f32 (*)(UnkMissileGun_l84ec4c*)>(vtable[0x1a0 / 8])(this); }
    f32 vf_0x1a8() { return reinterpret_cast<f32 (*)(UnkMissileGun_l84ec4c*)>(vtable[0x1a8 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkMissileGun_l84ec4c, weapon_type) == 0x1874, "layout");

// The missile's movement (CMissileMovement) as a weapon a gun sets up.
struct UnkLaunchedMissile_l84ec4c : UnkLaidBombMovement {
    void vf_0x2b8(UnkMissileGun_l84ec4c* gun) {
        reinterpret_cast<void (*)(UnkLaunchedMissile_l84ec4c*, UnkMissileGun_l84ec4c*)>(vtable[0x2b8 / 8])(this, gun);
    }
    void vf_0x2c0() { reinterpret_cast<void (*)(UnkLaunchedMissile_l84ec4c*)>(vtable[0x2c0 / 8])(this); }
};

struct UnkMissileComponent_l84ec4c {
    void** vtable;

    void vf_0xb0(f32 value) {
        reinterpret_cast<void (*)(UnkMissileComponent_l84ec4c*, f32)>(vtable[0xb0 / 8])(this, value);
    }
};

struct UnkMissileActor_l84ec4c {
    u8 pad_0x0[0x2e8];
    UnkMissileComponent_l84ec4c* field_0x2e8;
};

void CMissileBaseGun_ConsumeOneAmmo(UnkMissileGun_ovb0103* self);
struct UnkMissileGun_l84f30c;
struct UnkMissileOwner_l84f30c;
struct UnkCaster_l84f30c;
bool fn_710084f30c(UnkMissileGun_l84f30c* self, const Vector3* pos, const Vector3* dir,
                   UnkMissileOwner_l84f30c* owner, UnkCaster_l84f30c* caster);
UnkAreaObject_b189* fn_7100eeb730(UnkAreaMgr_b189* self, const base::math::CVector2D* pos);

// Leaves of the owner's velocity only what goes the way of a missile fired along `direction`.
static inline void KeepAlongAim(Vector3& velocity, const Vector3& direction, u32 aim) {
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

// Has the actordef factory load what the id names, counting the read of its text.
static inline UnkBombEntity* LoadActorDef(UnkActorDefFactory* factory, CStrId& id) {
    u32 type_id = g_unk_7172a0ba48;
    ++id.data->reads;
    const char* path = reinterpret_cast<const char*>(&id.data->String());
    UnkBombDefType type;
    type.id = type_id;
    return reinterpret_cast<UnkBombEntity*>(
        fn_710119438c(factory, path, &id, reinterpret_cast<const UnkPowerUpLifeType_b52&>(type), nullptr));
}

// The angles of a direction. The caller's vector is passed as it is, so the callee takes it by reference.
static inline Vector3 AnglesOf(const Vector3& direction) {
    return fn_710007a7f0(direction);
}

bool fn_710084ec4c(UnkMissileGun_l84ec4c* self, UnkMissileShot_l84ec4c* shot) {
    if (!self->vf_0x48() || !self->owner)
        return false;
    CMissileBaseGun_ConsumeOneAmmo(reinterpret_cast<UnkMissileGun_ovb0103*>(self));
    UnkBombEntity* entity = LoadActorDef(g_unk_71726a0220, self->projectile_def);
    if (!entity || !fn_710009d50c(entity->refl_GetDynamicClass(), fn_7100d70c20()))
        return false;

    UnkMissileOwner_l84ec4c* owner = self->owner;
    f32 x = owner->x;
    f32 y = owner->y;
    f32 z = owner->z;
    Vector3 position;
    position.x = x;
    position.y = y;
    position.z = z;
    if (void* target = owner->field_0x228) {
        u64 key = GameManagerIdTable().field_0xd58.data->Key();
        fn_710117364c(target, &key, reinterpret_cast<UnkGrappleAnswer_b50*>(&position));
    }
    Vector3 direction;
    direction.x = 1.0f;
    direction.y = 0.0f;
    direction.z = 0.0f;
    u32 aim = 0;
    if (ReflectedObject* animation = self->owner->animation) {
        if (fn_710009d50c(animation->refl_GetDynamicClass(), fn_7100713bb0()))
            aim = static_cast<UnkBeamAnimation_ovb0138*>(animation)->field_0x530;
        fn_710034f54c(self->owner->field_0x2b0, aim, reinterpret_cast<UnkBeamVec_ovb0138*>(&direction));
    }
    entity->vf_0xd0(&position, true);
    {
        const Vector3 angles = AnglesOf(direction);
        entity->vf_0xd8(&angles, true);
    }

    if (auto* movement = reinterpret_cast<CMissileMovement*>(
            base::reflection::refl_FindTyped<UnkRefl_fn_7100554660>(entity))) {
        auto* launched = reinterpret_cast<UnkLaunchedMissile_l84ec4c*>(movement);
        movement->special_rocket = shot->kind == 2;
        u32 flags = self->vf_0x198();
        if (shot->kind == 2)
            flags |= 0x80;
        if (shot->field_0x4)
            flags |= 0x400;
        launched->vf_0x2b8(self);
        reinterpret_cast<Vector3&>(movement->direction) = direction;
        fn_7100ac7db4(launched, "Missile", false);
        launched->vf_0x290(reinterpret_cast<UnkBombOwner*>(self->owner));
        f32 damage = self->vf_0x180();
        fn_71008c1538(reinterpret_cast<UnkRequest*>(launched->request), damage);
        launched->field_0x3fc = flags;
        launched->field_0x408 = self->vf_0x1a0();
        launched->field_0x40c = self->vf_0x1a8();
        if (self->owner && self->owner->animation) {
            UnkTrackQuery query = {fn_7100beff48(), nullptr, -1.0f};
            if (fn_710117b08c(reinterpret_cast<UnkAnimationComponent*>(self->owner->animation), &query) &&
                query.result)
                movement->field_0x598 = static_cast<CCharClassAddWeaponTimelineSuffixTrack*>(query.result)->sSuffix;
        }
        Vector3 velocity(0.0f, 0.0f, 0.0f);
        if (!self->owner->grab || !fn_710113d83c(self->owner->grab)) {
            if (self->owner->movement)
                velocity = self->owner->movement->velocity;
            KeepAlongAim(velocity, direction, aim);
        }
        reinterpret_cast<Vector3&>(movement->drift) = velocity;
        if (fn_710084f30c(reinterpret_cast<UnkMissileGun_l84f30c*>(self), &position, &direction,
                          reinterpret_cast<UnkMissileOwner_l84f30c*>(entity),
                          reinterpret_cast<UnkCaster_l84f30c*>(movement))) {
            if (auto* component = reinterpret_cast<UnkMissileActor_l84ec4c*>(entity)->field_0x2e8)
                component->vf_0xb0(0.0f);
        }
        launched->vf_0x2c0();
        movement->bounds = AreaAt(position);
    }

    if (shot->kind == 2) {
        const u32 weapon = static_cast<u32>(EWeaponType::SpecialEnergyMissile);
        const u32 sound = shot->field_0x4 ? 4 : 3;
        fn_7100ed6910(g_unk_71726af0b0, reinterpret_cast<const CVector3D*>(&position), weapon, sound, 0);
        fn_7100ed6af0(g_unk_71726af0b0, weapon, 2);
    } else {
        fn_7100ed6910(g_unk_71726af0b0, reinterpret_cast<const CVector3D*>(&position), self->weapon_type, 3, 0);
    }
    return true;
}
