// build-flags: debug-info
// Unit 2573: the update of a shot (the shot manager calls it for every live one). A shot that has left its
// area, or is far from its owner and off the screen, dies unless its owner still aims along it; otherwise it
// turns towards its target or the player's locked one, moves (the first moments eased out from the muzzle) and
// dies when something is in the way.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CShotManager/CTunableShotManager.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU315.h"
#include "game/UnkVec3fOps.h"
#include "game/logic/collision/CCollider.h"
#include "reflected/CCharClassAutoaimProjectile3DTrack.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkShot;
struct UnkAim_b49;
struct UnkAimActor_b49;
struct UnkMotionSelf_l3519c0;
struct UnkMotionOwner_l3519c0;
struct UnkLineCheck_l82fab0;
struct UnkVelocityTracker_lecd074;

base::math::Vector3 CAimComponent_GetActorTargetPosition(UnkAim_b49* self, UnkAimActor_b49* actor);
f32 fn_7100351fe0(void* self, f32 time, const CVector3D* a, const CVector3D* b);
base::math::Vector3 fn_71003519c0(UnkMotionSelf_l3519c0* self, UnkMotionOwner_l3519c0* owner, f32 dt);
void fn_7100ecd074(UnkVelocityTracker_lecd074* self, f32 dt);
bool fn_7100ecd1a4(UnkLineCheck_l82fab0* self, const Vector3* from, const Vector3* to);

struct UnkShotLife_lecca00 {
    u8 pad_0x0[0x70];
    s32 state;  // 0x70, 2 when it is over
};

struct UnkShotAimer_lecca00 {
    u8 pad_0x0[0x10c];
    Vector3 direction;  // 0x10c
};

struct UnkShotActor_lecca00 {
    u8 pad_0x0[0x38];
    f32 transform[3][4];  // 0x38, the translation in the last column
    u8 pad_0x68[0x1b8 - 0x68];
    UnkShotLife_lecca00* life;  // 0x1b8
    u8 pad_0x1c0[0x1f0 - 0x1c0];
    UnkShotAimer_lecca00* aimer;  // 0x1f0
    u8 pad_0x1f8[0x208 - 0x1f8];
    void* field_0x208;
    u8 pad_0x210[0x220 - 0x210];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x2b0 - 0x228];
    void* aim;  // 0x2b0
};

struct UnkShotHandle_lecca00 {
    u8 pad_0x0[0x10];
    UnkShotActor_lecca00* actor;  // 0x10
};

struct UnkShotBounds_lecca00 {
    void** vtable;
    bool Contains(const CVector2D* p) {
        return reinterpret_cast<bool (*)(UnkShotBounds_lecca00*, const CVector2D*)>(vtable[0x50 / 8])(this, p);
    }
};

struct UnkShotArea_lecca00 {
    u8 pad_0x0[0x158];
    UnkShotBounds_lecca00* bounds;  // 0x158
};

struct UnkShotHit_lecca00 {
    UnkShotHandle_lecca00* handle;
    u8 pad_0x8[0x10];

    UnkShotActor_lecca00* Actor() const { return handle ? handle->actor : nullptr; }
};

struct UnkShot_lecca00 {
    u8 pad_0x0[0x70];
    UnkShotHandle_lecca00* owner;   // 0x70
    UnkShotHandle_lecca00* target;  // 0x78
    UnkShotArea_lecca00* area;      // 0x80
    f32 speed;                      // 0x88
    f32 muzzle_time;                // 0x8c, how long it eases out from the muzzle
    f32 muzzle_progress;            // 0x90
    Vector3 velocity;             // 0x94
    Vector3 owner_velocity;       // 0xa0
    u8 pad_0xac[0xc];
    Vector3 direction;      // 0xb8
    Vector3 muzzle_offset;  // 0xc4
    Vector3 position;       // 0xd0
    Vector3 last_position;  // 0xdc
    Vector3 muzzle;         // 0xe8
    u8 pad_0xf4[4];
    UnkShotHit_lecca00* hits;  // 0xf8
    u32 hit_count;             // 0x100
    u8 pad_0x104[0x149 - 0x104];
    bool field_0x149;
    bool is_live;  // 0x14a
    u8 pad_0x14b[0x170 - 0x14b];
    f32 time;  // 0x170
    u8 pad_0x174[0x1bc - 0x174];
    bool follows_lock;  // 0x1bc

    UnkShotActor_lecca00* Owner() const { return owner ? owner->actor : nullptr; }
    UnkShotActor_lecca00* Target() const { return target ? target->actor : nullptr; }
    UnkShotBounds_lecca00* Bounds() const { return area ? area->bounds : nullptr; }
};
static_assert(__builtin_offsetof(UnkShot_lecca00, follows_lock) == 0x1bc, "shot layout");

// How far a shot may go from its owner off the screen, how far while its owner aims along it, and how far
// behind it the bounds are checked.
static const f32 kFar_lecca00 = 1400.0f;
static const f32 kFarthest_lecca00 = 2500.0f;
static const f32 kTail_lecca00 = 200.0f;

static inline Vector3 Times_lecca00(const Vector3& v, f32 s) {
    return Vector3(v.x * s, v.y * s, v.z * s);
}

inline Vector3 Scaled_lecca00(f32 s, const Vector3& v) {
    return Vector3(s * v.x, s * v.y, s * v.z);
}

inline Vector3 Translation_lecca00(const UnkShotActor_lecca00* actor) {
    return Vector3(actor->transform[0][3], actor->transform[1][3], actor->transform[2][3]);
}

inline Vector3 OnPlane_lecca00(Vector3 v) {
    v.z = 0.0f;
    return v;
}

inline bool IsOnScreen_lecca00(UnkRenderManager* manager, const Vector3& p) {
    return IsPositionOnScreen(manager, &p, false, false);
}

inline bool ContainsPoint_lecca00(UnkShotBounds_lecca00* bounds, const Vector3& p) {
    CVector2D flat;
    fn_710007b430(&flat, reinterpret_cast<const CVector3D*>(&p));
    return bounds->Contains(&flat);
}

// Whether the shot or its tail is inside its area.
inline bool IsInside_lecca00(const UnkShot_lecca00* self) {
    UnkShotBounds_lecca00* bounds = self->Bounds();
    if (bounds && ContainsPoint_lecca00(bounds, OnPlane_lecca00(self->position)))
        return true;
    bounds = self->Bounds();
    return bounds && ContainsPoint_lecca00(bounds, OnPlane_lecca00(self->position) - self->direction * kTail_lecca00);
}

inline f32 Clamp01_lecca00(f32 v) {
    return !(v <= 0.0f) ? (!(v >= 1.0f) ? v : 1.0f) : 0.0f;
}

// Whether the owner still aims along the shot and is not too far from it.
inline bool IsAimedAlong_lecca00(const UnkShot_lecca00* self, f32 distance_sq) {
    const UnkShotActor_lecca00* owner = self->Owner();
    if (!owner || !owner->field_0x208 || !fn_7100df5874(reinterpret_cast<UnkPlayer*>(g_unk_7101d47310)))
        return false;
    const Vector3 aim = self->owner->actor->aimer->direction;
    const bool is_along = Dot(aim, self->direction) > 0.0f;
    return distance_sq <= kFarthest_lecca00 * kFarthest_lecca00 && is_along;
}

void fn_7100ecca00(UnkShot* shot, f32 dt) {
    UnkShot_lecca00* self = reinterpret_cast<UnkShot_lecca00*>(shot);
    f32 distance_sq = 3.40282347e+38f;
    if (const UnkShotActor_lecca00* owner = self->Owner())
        distance_sq = LengthSq(self->position - Translation_lecca00(owner));
    bool is_inside = IsInside_lecca00(self);
    if (distance_sq > kFar_lecca00 * kFar_lecca00) {
        is_inside &= IsOnScreen_lecca00(g_unk_7101d47300, self->position - self->direction * kTail_lecca00);
    }
    if (!is_inside && !IsAimedAlong_lecca00(self, distance_sq)) {
        self->is_live = false;
        return;
    }

    if (self->field_0x149)
        self->field_0x149 = false;
    fn_7100ecd074(reinterpret_cast<UnkVelocityTracker_lecd074*>(self), dt);

    const UnkShotActor_lecca00* target = self->Target();
    const UnkShotLife_lecca00* life = target ? target->life : nullptr;
    const UnkShotActor_lecca00* owner = self->Owner();
    if (life && owner && life->state != 2) {
        // Not towards a target the shot has already hit.
        bool is_hit = false;
        if (self->hit_count != 0) {
            const UnkShotActor_lecca00* actor;
            const UnkShotHit_lecca00* hit = self->hits;
            do {
                actor = hit->Actor();
                is_hit |= actor == self->Target();
                ++hit;
            } while (actor != self->Target() && hit != self->hits + self->hit_count);
        }
        if (!is_hit) {
            void* aim = owner->aim;
            const Vector3 point = CAimComponent_GetActorTargetPosition(static_cast<UnkAim_b49*>(aim),
                                                                       reinterpret_cast<UnkAimActor_b49*>(self->Target()));
            const f32 time = fn_7100351fe0(aim, self->speed, reinterpret_cast<const CVector3D*>(&self->position),
                                            reinterpret_cast<const CVector3D*>(&point));
            const Vector3 motion = fn_71003519c0(static_cast<UnkMotionSelf_l3519c0*>(aim),
                                                 reinterpret_cast<UnkMotionOwner_l3519c0*>(self->Target()), time);
            const Vector3 direction = Normalized(point + motion - self->position);
            self->velocity = Scaled_lecca00(self->speed, direction);
        }
    }
    if (self->follows_lock) {
        void* lock = fn_7100ed77a0(g_unk_71726af0b0);
        const UnkShotActor_lecca00* owner;
        if (lock && (owner = self->Owner()) && owner->animation &&
            fn_710117b348(owner->animation, CCharClassAutoaimProjectile3DTrack::refl_GetClass())) {
            const base::math::Matrix44 m = fn_7100d36a2c(static_cast<UnkShape*>(lock));
            self->direction = Normalized(Vector3(m.m[3], m.m[7], m.m[11]) - self->position);
            self->velocity = Scaled_lecca00(Length(self->velocity), self->direction);
        }
    }

    const Vector3 step = Times_lecca00(self->velocity, dt);
    const Vector3 sum = step + self->position;
    const Vector3 drift = Times_lecca00(self->owner_velocity, dt);
    Vector3 to;
    to.x = sum.x + drift.x;
    to.y = sum.y + drift.y;
    to.z = sum.z + drift.z;
    if (self->muzzle_time > 0.0f && self->muzzle_progress < 1.0f) {
        self->muzzle = step + self->muzzle;
        self->muzzle = drift + self->muzzle;
        self->muzzle_progress = Clamp01_lecca00(dt / self->muzzle_time + self->muzzle_progress);
        const f32 left = 1.0f - self->muzzle_progress;
        const Vector3 muzzle = self->muzzle;
        to = muzzle + Scaled_lecca00(1.0f - left * left, self->muzzle_offset);
    }
    const Vector3 next = to;
    if (fn_7100ecd1a4(reinterpret_cast<UnkLineCheck_l82fab0*>(self), &self->position, &to)) {
        self->is_live = false;
    } else {
        self->last_position = self->position;
        self->position = next;
    }
    self->time += dt;
}
