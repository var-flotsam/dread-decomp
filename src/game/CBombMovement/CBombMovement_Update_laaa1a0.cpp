// CBombMovement's unit (tools/tu_map.py unit 1610): the bomb's update. Moves the owner by the movement's velocity,
// spins it, sets the bomb off once its time is up and grows the explosion, and carries the bomb round with the
// rotating floor it was laid on.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CMovementComponent.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkTU341.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "game/logic/collision/CCollider.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CBombMovement.h"
#include "reflected/CBombMovement/CTunableBombMovement.h"
#include "types.h"

namespace base::reflection {
struct UnkTunable;
}

using base::math::Vector3;
using base::reflection::UnkTunable;

struct UnkPbMovement_lab0ab0;
struct UnkWeaponMovement_lac77c4;

struct UnkBombOwner_laaa1a0 {
    u8 pad_0x0[0x38];
    u8 xform_0x38[0x40];  // the Transform (game/UnkXformNode.h), with its cache below
    Vector3 angle_0x78;
    Vector3 scale_0x84;
    u32 flags_0x90;
    u8 pad_0x94[0x2a0 - 0x94];
    UnkCollisionContainer* collision;  // 0x2a0
    u8 pad_0x2a8[0x3b0 - 0x2a8];
    bool moved;  // 0x3b0
    u8 pad_0x3b1[0x3c0 - 0x3b1];
    bool turned;  // 0x3c0

    Transform* Xform() { return reinterpret_cast<Transform*>(xform_0x38); }
    Vector3 GetPosition() { return Xform()->GetTranslation(); }
    void SetPosition(const Vector3& position) {
        Xform()->SetTranslation(position);
        moved = true;
    }
    Vector3 GetAngle() {
        if (!(flags_0x90 & 2)) {
            angle_0x78 = fn_7100079b18(Xform(), angle_0x78.z);
            flags_0x90 |= 2;
        }
        return angle_0x78;
    }
    void SetAngle(const Vector3& angle) {
        Xform()->SetAngle(angle);
        turned = true;
    }
};
static_assert(__builtin_offsetof(UnkBombOwner_laaa1a0, turned) == 0x3c0, "layout");

// The movement with the virtual slots called here (the class in include/reflected/ has no such slots).
struct UnkBombMovement_laaa1a0 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkBombOwner_laaa1a0* owner;  // 0x30
    u8 pad_0x38[0x1d8 - 0x38];
    Vector3 velocity;  // 0x1d8
    u8 pad_0x1e4[0x488 - 0x1e4];
    bool exploded;                // 0x488
    f32 explosion_radius;         // 0x48c
    f32 explosion_radius_player;  // 0x490
    f32 time_laid;                // 0x494
    f32 explosion_time;           // 0x498
    f32 spin;                     // 0x49c
    WeakHandle* rotating_floor;   // 0x4a0
    f32 rotating_floor_angle;     // 0x4a8

    f32 vf_0x2e0() { return reinterpret_cast<f32 (*)(UnkBombMovement_laaa1a0*)>(vtable[0x2e0 / 8])(this); }
    f32 vf_0x2e8() { return reinterpret_cast<f32 (*)(UnkBombMovement_laaa1a0*)>(vtable[0x2e8 / 8])(this); }
    void vf_0x2f0() { reinterpret_cast<void (*)(UnkBombMovement_laaa1a0*)>(vtable[0x2f0 / 8])(this); }
    // Hits what is in `radius` around `position`, handing each hit to the two member functions (virtual ones, by their
    // vtable offsets).
    void vf_0x2f8(u32 kind, const Vector3* position, void* source, u64 on_actor, u64 actor_virtual, u64 on_tiles,
                  u64 tiles_virtual, f32 radius) {
        using Fn = void (*)(UnkBombMovement_laaa1a0*, u32, const Vector3*, void*, u64, u64, u64, u64, f32);
        reinterpret_cast<Fn>(vtable[0x2f8 / 8])(this, kind, position, source, on_actor, actor_virtual, on_tiles,
                                                tiles_virtual, radius);
    }
};
static_assert(__builtin_offsetof(UnkBombMovement_laaa1a0, rotating_floor_angle) == 0x4a8, "layout");

extern UnkTunable g_tunable_bomb_movement;
__attribute__((visibility("hidden"))) extern base::global::CStrId g_unk_7172753b40;

void fn_7100ac77c4(UnkWeaponMovement_lac77c4* self);  // Drops the hits on actors that are gone.

static inline bool IsNearZero(f32 v) {
    return v - 0.00001f <= 0.0f && v + 0.00001f >= 0.0f;
}

// Carries the bomb round by the angle its floor has turned since the last update.
static inline void FollowFloor(UnkBombMovement_laaa1a0* self, UnkWeakTarget* floor) {
    base::math::Matrix44 matrix = fn_7100d36a2c(reinterpret_cast<UnkShape*>(floor));
    f32 angle = atan2f(matrix.m[5], matrix.m[1]);
    f32 last_angle = self->rotating_floor_angle;
    self->rotating_floor_angle = angle;
    Vector3 center(matrix.m[3], matrix.m[7], 0.0f);
    UnkBombOwner_laaa1a0* owner = self->owner;
    Vector3 position(owner->Xform()->m[0][3], owner->Xform()->m[1][3], 0.0f);
    Vector3 offset = position - center;
    f32 distance = Length(offset);
    f32 turned = angle - last_angle;
    Vector3 direction = Normalized(offset);
    f32 around = turned + atan2f(direction.y, direction.x);
    f32 c = cosf(around);
    f32 s = sinf(around);
    f32 x = distance * c;
    f32 y = distance * s;
    owner = self->owner;
    owner->Xform()->m[0][3] = center.x + x;
    owner->Xform()->m[1][3] = center.y + y;
    owner->moved = true;
}

void fn_7100aaa1a0(UnkPbMovement_lab0ab0* movement, f32 dt) {
    auto* self = reinterpret_cast<UnkBombMovement_laaa1a0*>(movement);
    fn_71010d1b60(reinterpret_cast<UnkSteeringMovement_ovb0023*>(self), dt);

    if (!IsNearZero(self->velocity.x) || !IsNearZero(self->velocity.y) || !IsNearZero(self->velocity.z))
        self->owner->SetPosition(self->owner->GetPosition() + self->velocity * dt);

    if (!IsNearZero(self->spin)) {
        Vector3 angle = self->owner->GetAngle();
        angle = angle + Vector3(0.0f, 0.0f, self->spin * dt);
        UnkBombOwner_laaa1a0* owner = self->owner;
        owner->SetAngle(angle);
    }

    const auto& tunable = reinterpret_cast<const CBombMovement::CTunableBombMovement&>(g_tunable_bomb_movement);
    if (self->exploded) {
        self->time_laid = tunable.fTimeToExplode;
    } else {
        f32 time = self->time_laid;
        self->time_laid += dt;
        if (time < tunable.fTimeToExplode && self->time_laid >= tunable.fTimeToExplode) {
            self->time_laid = tunable.fTimeToExplode;
            self->vf_0x2f0();
        }
    }

    if (self->exploded) {
        self->explosion_time += dt;
        if (self->explosion_radius_player < self->vf_0x2e8()) {
            self->explosion_radius_player += self->vf_0x2e8() * dt / tunable.fExplosionExpansionTime;
            if (self->explosion_radius_player >= self->vf_0x2e8())
                self->explosion_radius_player = self->vf_0x2e8();
            Vector3 position = self->owner->GetPosition();
            self->vf_0x2f8(0x20, &position, nullptr, 0x2b8, 1, 0x2b0, 1, self->explosion_radius_player);
        }

        if (self->explosion_radius < tunable.fExplosionRadius) {
            self->explosion_radius += tunable.fExplosionRadius * dt / tunable.fExplosionExpansionTime;
            if (self->explosion_radius >= tunable.fExplosionRadius) {
                self->explosion_radius = tunable.fExplosionRadius;
                if (UnkCollisionContainer* collision = self->owner->collision) {
                    if (UnkCollisionObject* object = fn_71008640a4(collision, &g_unk_7172753b40))
                        fn_7100d35a98(reinterpret_cast<UnkEntry*>(object), false);
                }
            }
            fn_7100ac77c4(reinterpret_cast<UnkWeaponMovement_lac77c4*>(self));
            Vector3 position = self->owner->GetPosition();
            self->vf_0x2f8(0x81480, &position, nullptr, 0x2b8, 1, 0x2b0, 1, self->explosion_radius);
        }

        if (self->explosion_time >= self->vf_0x2e0())
            fn_7100232c68(self->owner);
    }

    if (self->rotating_floor && self->rotating_floor->target)
        FollowFloor(self, self->rotating_floor->target);
}
