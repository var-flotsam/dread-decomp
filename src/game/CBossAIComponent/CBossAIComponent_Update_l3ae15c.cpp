// CBossAIComponent unit: the boss's update step. Unless the flag object at +0x14908 says otherwise, it
// refreshes the life bar at +0x148f0, runs the boss's timers and helpers and counts how long the owner
// stays near the arena's limit on its target's side, then runs the behaviour tree's step.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkAtExit.h"
#include "base/global/CStrId.h"
#include "game/CBossAIComponent.h"
#include "game/CCameraComponent.h"
#include "game/UnkActor.h"
#include "game/UnkBehaviorTree.h"
#include "game/UnkFadeQuads_ovb0259.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU441.h"
#include "types.h"

using base::global::CStrId;

struct UnkBossColorAI_ovb0102;
struct UnkBossAITimers_ovb0102;
struct UnkBossBlinkAI_ovb0102;
struct UnkStruct_71003ae428;
struct UnkSelf_71003ad45c;
struct UnkRenderItemPair_b64a2;
void fn_71003adb60(UnkBossColorAI_ovb0102* self, f32 dt, bool counting);
void CBossAIComponent_UpdateTimersAndRestoreDefaultCamera(UnkBossAITimers_ovb0102* self, f32 dt);
void CBossAIComponent_UpdateDamageFX(UnkBossBlinkAI_ovb0102* self, f32 dt);
bool fn_710110c4f8(void* self, bool flag);

struct UnkBossLife_l3ae15c {
    u8 pad_0x0[0x50];
    f32 max;
    f32 current;
};

struct UnkBossFlags_l3ae15c {
    u8 pad_0x0[0x50c];
    bool field_0x50c;
    bool field_0x50d;
    bool field_0x50e;
};

struct UnkBossLimit_l3ae15c {
    bool enabled;
    f32 x;
    u8 pad_0x8[0x8];
};

struct UnkBossAI_l3ae15c {
    u8 pad_0x0[0x30];
    UnkActor* owner;
    u8 pad_0x38[0x14700 - 0x38];
    f32 arena_limit_dist;              // 0x14700
    UnkBossLimit_l3ae15c limits[2];  // 0x14704: left, right
    f32 near_limit_time;  // 0x14724
    u8 pad_0x14728[0x147e9 - 0x14728];
    bool field_0x147e9;
    u8 pad_0x147ea[0x2];
    f32 field_0x147ec;
    f32 field_0x147f0;
    bool field_0x147f4;
    u8 pad_0x147f5[0x14804 - 0x147f5];
    s32 field_0x14804;
    u8 pad_0x14808[0x148d8 - 0x14808];
    bool field_0x148d8;
    f32 field_0x148dc;
    u8 pad_0x148e0[0x148f0 - 0x148e0];
    UnkFadeQuads_ovb0259 life_bar;  // 0x148f0
    UnkBossFlags_l3ae15c* flags;  // 0x14908

    // The life bar as the release functions see it (its first 0x10 bytes).
    UnkRenderItemPair_b64a2* LifeBarPair() { return reinterpret_cast<UnkRenderItemPair_b64a2*>(&life_bar); }
};
static_assert(__builtin_offsetof(UnkBossAI_l3ae15c, near_limit_time) == 0x14724, "layout");
static_assert(__builtin_offsetof(UnkBossAI_l3ae15c, field_0x147f4) == 0x147f4, "layout");
static_assert(__builtin_offsetof(UnkBossAI_l3ae15c, flags) == 0x14908, "layout");

// Whether the owner is near the arena's limit on the target's side, left or right.
static inline bool NearLimit(UnkBossAI_l3ae15c* self, UnkActor* target) {
    if (!self->limits[0].enabled && !self->limits[1].enabled)
        return false;
    f32 x = self->owner->field_0x44;
    if (target->field_0x44 > x) {
        if (!self->limits[1].enabled)
            return false;
        return __builtin_fabsf(x - self->limits[1].x) < self->arena_limit_dist;
    }
    if (!self->limits[0].enabled)
        return false;
    return __builtin_fabsf(x - self->limits[0].x) < self->arena_limit_dist;
}

void fn_71003ae15c(UnkBossAI_l3ae15c* self, f32 dt) {
    if (self->flags->field_0x50c) {
        fn_7100369c44(reinterpret_cast<UnkSelf_7100369c44*>(self), dt);
        return;
    }
    if (self->owner->field_0x1b8 &&
        fn_71010e390c(fn_7100defcec(g_unk_7101d47310), &GameManagerIdTable().field_0x998)) {
        UnkFadeQuads_ovb0259* bar = &self->life_bar;
        UnkBossLife_l3ae15c* life = static_cast<UnkBossLife_l3ae15c*>(self->owner->field_0x1b8);
        if (life->max > 1.1920929e-07f)
            fn_710035d5c4(bar, life->current / life->max);
        else
            fn_710035d5c4(bar, 0.0f);
    } else {
        fn_710035d558(self->LifeBarPair());
    }
    self->field_0x148dc = self->field_0x148d8 ? self->field_0x148dc + dt : 0.0f;

    fn_71003adb60(reinterpret_cast<UnkBossColorAI_ovb0102*>(self), dt, true);
    if (self->flags->field_0x50e && self->field_0x14804 >= 1) {
        if (fn_71003ad4dc(reinterpret_cast<UnkSelf_71003ad45c*>(self), self->field_0x14804, 0.15f))
            self->field_0x14804 = -1;
    }

    bool b = fn_710110c4f8(self, false);
    self->field_0x147e9 = b;
    if (b) {
        self->field_0x147ec += dt;
        if (self->field_0x147f0 != 0.0f)
            self->field_0x147f0 = 0.0f;
    } else {
        self->field_0x147f0 += dt;
        if (self->field_0x147ec != 0.0f)
            self->field_0x147ec = 0.0f;
    }

    CBossAIComponent_UpdateTimersAndRestoreDefaultCamera(reinterpret_cast<UnkBossAITimers_ovb0102*>(self), dt);
    fn_71003ae428(reinterpret_cast<UnkStruct_71003ae428*>(self), self->field_0x147f4, false, false);

    UnkActor* target = fn_7100d7c990(self->owner);
    bool near = target && NearLimit(self, target);
    if (near)
        self->near_limit_time += dt;
    else
        self->near_limit_time = 0.0f;

    fn_7100369c44(reinterpret_cast<UnkSelf_7100369c44*>(self), dt);
    CBossAIComponent_UpdateDamageFX(reinterpret_cast<UnkBossBlinkAI_ovb0102*>(self), dt);
}
