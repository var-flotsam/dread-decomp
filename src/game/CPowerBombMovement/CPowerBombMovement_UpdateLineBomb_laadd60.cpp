// CPowerBombMovement unit (tools/tu_map.py unit 1612): the line bomb's update. After the bomb's own update, an
// exploded bomb runs on in four steps of 0.1 s: each step finds which of the next four of the twelve points around
// the bomb can be reached, and opens or closes them. The explosion at each open point then grows and hits what it
// reaches.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "game/CPowerBombMovement.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkTU54.h"
#include "game/UnkTimelineComponent.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "reflected/CLineBombMovement/CTunableLineBombMovement.h"
#include "types.h"

using base::global::CStrId;
using base::math::Vector3;

struct UnkPbMovement_lab0ab0;
struct UnkPowerBombCaster_laaef20;
struct UnkWeaponMovement_lac77c4;
struct UnkWeaponMovement_ovb0054;

struct UnkLineBombOwner_laadd60 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x2a0 - 0x94];
    UnkCollisionContainer* collision;  // 0x2a0
};
static_assert(__builtin_offsetof(UnkLineBombOwner_laadd60, collision) == 0x2a0, "layout");

struct UnkLineBombMovement_laadd60 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkLineBombOwner_laadd60* owner;  // 0x30
    u8 pad_0x38[0x488 - 0x38];
    bool exploded;  // 0x488
    u8 pad_0x489[0x4e4 - 0x489];
    f32 arm_radius;         // 0x4e4: the radius of the point being checked
    f32 time_to_next_step;  // 0x4e8
    u8 step;                // 0x4ec: four more points belong to each step
    u16 open_arms;          // 0x4ee
    u16 closed_arms;        // 0x4f0
    f32 arm_radii[12];      // 0x4f4

    // vtable slot 0x2f8: hits what is in `radius` around `position`, handing each hit to the two member functions
    // (virtual ones, by their vtable offsets).
    void vf_0x2f8(u32 kind, const Vector3* position, void* source, u64 on_actor, u64 actor_virtual, u64 on_tiles,
                  u64 tiles_virtual, f32 radius) {
        using Fn = void (*)(UnkLineBombMovement_laadd60*, u32, const Vector3*, void*, u64, u64, u64, u64, f32);
        reinterpret_cast<Fn>(vtable[0x2f8 / 8])(this, kind, position, source, on_actor, actor_virtual, on_tiles,
                                                tiles_virtual, radius);
    }
};
static_assert(__builtin_offsetof(UnkLineBombMovement_laadd60, arm_radii) == 0x4f4, "layout");

extern CLineBombMovement::CTunableLineBombMovement g_tunable_line_bomb_movement;

extern base::global::CStrId g_unk_7172753e30 __attribute__((visibility("hidden")));      // the bomb's own collider
extern base::global::CStrId g_unk_7172753e60[12] __attribute__((visibility("hidden")));  // each point's collider
// Each point's timeline.
extern const u64 g_unk_710164b698;
extern const u64 g_unk_710164b6a0;
extern const u64 g_unk_710164b6a8;
extern const u64 g_unk_710164b6b0;
extern const u64 g_unk_710164b6b8;
extern const u64 g_unk_710164b6c0;
extern const u64 g_unk_710164b6c8;
extern const u64 g_unk_710164b6d0;
extern const u64 g_unk_710164b6d8;
extern const u64 g_unk_710164b6e0;
extern const u64 g_unk_710164b6e8;
extern const u64 g_unk_710164b6f0;

void fn_7100aaa1a0(UnkPbMovement_lab0ab0* self, f32 dt);  // The bomb's update.
void fn_7100ac773c(UnkWeaponMovement_ovb0054* self);        // Forgets the hits.
void fn_7100ac77c4(UnkWeaponMovement_lac77c4* self);        // Drops the hits on actors that are gone.
u32 fn_7100aaef20(UnkPowerBombCaster_laaef20* caster, u16 skipMask, const base::math::Vector3* pos, u16 a,
                  u16 b, u16 c);

static inline void EnableCollider(UnkLineBombMovement_laadd60* self, const CStrId& name, bool enable) {
    fn_7100d35a98(reinterpret_cast<UnkEntry*>(fn_71008640a4(self->owner->collision, &name)), enable);
}

// Finds which points can be reached along the four lines out from the bomb.
static inline void FindOpenArms(UnkLineBombMovement_laadd60* self) {
    Vector3 position(self->owner->xform.m[0][3], self->owner->xform.m[1][3], 0.0f);
    auto* caster = reinterpret_cast<UnkPowerBombCaster_laaef20*>(self);
    self->open_arms = 0;
    self->open_arms |= fn_7100aaef20(caster, self->closed_arms, &position, 0, 4, 8);
    self->open_arms |= fn_7100aaef20(caster, self->closed_arms, &position, 1, 5, 9);
    self->open_arms |= fn_7100aaef20(caster, self->closed_arms, &position, 2, 6, 10);
    self->open_arms |= fn_7100aaef20(caster, self->closed_arms, &position, 3, 7, 11);
}

// Starts the explosion at a point that can be reached; closes one that cannot.
static inline void StartArm(UnkLineBombMovement_laadd60* self, u32 arm, const u64* timeline) {
    if (!(self->open_arms & (1 << arm))) {
        self->closed_arms |= 1 << arm;
        return;
    }
    self->arm_radii[arm] = 0.0f;
    fn_7100d7c828(reinterpret_cast<UnkActor*>(self->owner), timeline, false);
    EnableCollider(self, g_unk_7172753e60[arm], true);
}

// Grows the explosion at an open point up to its full radius and hits what it reaches there.
static inline void GrowArm(UnkLineBombMovement_laadd60* self, u8 arm, f32 dt) {
    if (!(self->open_arms & (1 << arm)))
        return;
    f32& radius = self->arm_radii[arm];
    if (!(radius < g_tunable_line_bomb_movement.fExplosionRadius))
        return;
    radius += g_tunable_line_bomb_movement.fExplosionRadius * dt / g_tunable_line_bomb_movement.fExplosionExpansionTime;
    if (radius >= g_tunable_line_bomb_movement.fExplosionRadius)
        radius = g_tunable_line_bomb_movement.fExplosionRadius;
    fn_7100ac77c4(reinterpret_cast<UnkWeaponMovement_lac77c4*>(self));
    f32 source = 0.0f;
    self->arm_radius = radius;
    Transform& xform = self->owner->xform;
    Vector3 origin = xform.GetTranslation();
    origin.z = 0.0f;
    Vector3 position = origin + RotateVec3ByAngles(g_unk_710164b6f8[arm], xform.GetAngle());
    self->vf_0x2f8(0x814a0, &position, &source, 0x2b8, 1, 0x2b0, 1, self->arm_radius);
    self->arm_radius = 0.0f;
}

void fn_7100aadd60(UnkLineBombMovement_laadd60* self, f32 dt) {
    // The base update must not see the step.
    u8 step = self->step;
    self->step = 0;
    fn_7100aaa1a0(reinterpret_cast<UnkPbMovement_lab0ab0*>(self), dt);
    self->step = step;
    if (!self->exploded)
        return;

    if (self->time_to_next_step > 0.0f && self->step < 4) {
        self->time_to_next_step -= dt;
        if (self->time_to_next_step <= 0.0f) {
            ++self->step;
            if (!g_tunable_line_bomb_movement.bSingleHit)
                fn_7100ac773c(reinterpret_cast<UnkWeaponMovement_ovb0054*>(self));
            switch (self->step) {
            case 1:
                EnableCollider(self, g_unk_7172753e30, false);
                FindOpenArms(self);
                StartArm(self, 0, &g_unk_710164b698);
                StartArm(self, 1, &g_unk_710164b6a0);
                StartArm(self, 2, &g_unk_710164b6a8);
                StartArm(self, 3, &g_unk_710164b6b0);
                break;
            case 2:
                EnableCollider(self, g_unk_7172753e60[0], false);
                EnableCollider(self, g_unk_7172753e60[1], false);
                EnableCollider(self, g_unk_7172753e60[2], false);
                EnableCollider(self, g_unk_7172753e60[3], false);
                FindOpenArms(self);
                StartArm(self, 4, &g_unk_710164b6b8);
                StartArm(self, 5, &g_unk_710164b6c0);
                StartArm(self, 6, &g_unk_710164b6c8);
                StartArm(self, 7, &g_unk_710164b6d0);
                break;
            case 3:
                EnableCollider(self, g_unk_7172753e60[4], false);
                EnableCollider(self, g_unk_7172753e60[5], false);
                EnableCollider(self, g_unk_7172753e60[6], false);
                EnableCollider(self, g_unk_7172753e60[7], false);
                FindOpenArms(self);
                StartArm(self, 8, &g_unk_710164b6d8);
                StartArm(self, 9, &g_unk_710164b6e0);
                StartArm(self, 10, &g_unk_710164b6e8);
                StartArm(self, 11, &g_unk_710164b6f0);
                break;
            case 4:
                EnableCollider(self, g_unk_7172753e60[8], false);
                EnableCollider(self, g_unk_7172753e60[9], false);
                EnableCollider(self, g_unk_7172753e60[10], false);
                EnableCollider(self, g_unk_7172753e60[11], false);
                break;
            }
            self->time_to_next_step = 0.1f;
        }
    }

    for (u8 i = 0; i < self->step * 4; ++i)
        GrowArm(self, i, dt);
}
