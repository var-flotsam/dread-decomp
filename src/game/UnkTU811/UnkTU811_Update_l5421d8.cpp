// UnkTU811 (CEmmyAIComponent's unit): the E.M.M.I. AI's step for the frame. Steps its senses, charges a level by the
// settings' rate (up or down), pulses a glow colour and hands it to the material slots, and tells the player's
// timeline when the E.M.M.I. closes in on or lets go of them.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/timeline/TLayers.h"
#include "base/math/CVector4D.h"
#include "base/reflection/CClass.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CActorComponent.h"
#include "game/CEnemyMovement.h"
#include "game/CGrabComponent.h"
#include "game/UnkActor.h"
#include "game/UnkSlots.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU811.h"
#include "game/UnkTimelineCalls.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::CVector4D;

// The timeline entries the player's timeline is given, by whether the E.M.M.I. is closing in.
struct UnkEmmyKey_b60;
extern UnkEmmyKey_b60 g_unk_7101649de0 __attribute__((visibility("hidden")));
extern UnkEmmyKey_b60 g_unk_7101649de8 __attribute__((visibility("hidden")));
extern UnkEmmyKey_b60 g_unk_7101649df0 __attribute__((visibility("hidden")));
extern UnkEmmyKey_b60 g_unk_7101649df8 __attribute__((visibility("hidden")));

struct UnkEmmyAI_l5421d8;
struct UnkEmmyAI_b0194;
struct UnkEmmyLook_l543484;
struct UnkEmmyAI_l542988;
struct UnkEmmyAI_l543148;
struct UnkPartA_l5421d8;
struct UnkPartB_l5421d8;
struct UnkPartC_l5421d8;
f32 fn_71005414c8(UnkEmmyAI_b0194* self);
void fn_7100542988(UnkEmmyAI_l542988* self, f32 dt);
void fn_7100543148(UnkEmmyAI_l543148* self, f32 dt);
void fn_7100543484(UnkEmmyLook_l543484* self);
void fn_7100543888(UnkEmmyAI_l5421d8* self, f32 dt);
void fn_71005012b8(UnkPartA_l5421d8* part, f32 dt);
void fn_71004f3aa0(UnkPartB_l5421d8* part, f32 dt);
void fn_71007053a0(UnkPartC_l5421d8* part, f32 dt);

struct UnkFrameTimer_l5421d8 {
    u8 pad_0x0[0x2c];
    f32 time;  // 0x2c
};

// A sense, stepped through its vtable.
struct UnkSense_l5421d8 {
    void** vtable;

    void Update(f32 dt) { reinterpret_cast<void (*)(UnkSense_l5421d8*, f32)>(vtable[0x18 / 8])(this, dt); }
};

struct UnkSight_l5421d8 {
    UnkSense_l5421d8 first;
    u8 pad_0x8[0xf8];
    UnkSense_l5421d8 second;  // 0x100

    void Update(f32 dt) {
        first.Update(dt);
        second.Update(dt);
    }
};

struct UnkHearing_l5421d8 {
    UnkSense_l5421d8 first;
    u8 pad_0x8[0x68];
    UnkSense_l5421d8 second;  // 0x70
    u8 pad_0x78[0x68];
    UnkSense_l5421d8 third;  // 0xe0

    void Update(f32 dt) {
        first.Update(dt);
        second.Update(dt);
        third.Update(dt);
    }
};

struct UnkAlert_l5421d8 {
    UnkSense_l5421d8 sense;
    u8 pad_0x8[0xa8];
    bool active;  // 0xb0
    u8 pad_0xb1[0xf];
    f32 since;  // 0xc0
    u8 pad_0xc4[0x3c];
    WeakHandle* player;  // 0x100
    u8 pad_0x108[0x34];
    f32 speed;  // 0x13c

    // Whether the player it remembers is there and another than `actor`.
    bool IsOther(UnkActor* actor) const {
        return player && player->target && player->target != reinterpret_cast<UnkWeakTarget*>(actor);
    }
};

struct UnkSettings_l5421d8 {
    u8 pad_0x0[0x1d0];
    f32 charge_rate;  // 0x1d0
    f32 grabbed_max;  // 0x1d4
    f32 max;          // 0x1d8
    bool charges;     // 0x1dc
};

struct UnkSettingsSource_l5421d8 {
    void** vtable;

    UnkSettings_l5421d8* Get() {
        return reinterpret_cast<UnkSettings_l5421d8* (*)(UnkSettingsSource_l5421d8*)>(vtable[0xd8 / 8])(this);
    }
};

// The model component's way to the material slots.
struct UnkMaterials_l5421d8 {
    u8 pad_0x0[0x138];
    UnkSlots* slots;  // 0x138

    void SetColor(u32 slot, const CVector4D& color) { fn_71001c2764(slots, slot, 0, &color, 1, true); }
};
struct UnkModel_l5421d8 {
    u8 pad_0x0[0x50];
    UnkMaterials_l5421d8* materials;  // 0x50
};

struct UnkEmmyAI_l5421d8 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x28];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x14780 - 0x38];
    UnkSight_l5421d8 sight;  // 0x14780
    u8 pad_0x14888[0x14980 - 0x14888];
    UnkHearing_l5421d8 hearing;  // 0x14980
    u8 pad_0x14a68[0x14ad0 - 0x14a68];
    UnkAlert_l5421d8 alert;  // 0x14ad0
    u8 pad_0x14c10[0x27720 - 0x14c10];
    bool barrier;  // 0x27720
    u8 pad_0x27721[0x29ee0 - 0x27721];
    UnkSettingsSource_l5421d8* settings;  // 0x29ee0
    u8 pad_0x29ee8[0x29f14 - 0x29ee8];
    bool discharging;  // 0x29f14
    f32 level;         // 0x29f18
    u8 pad_0x29f1c[0x2a010 - 0x29f1c];
    u32 glow_slot;     // 0x2a010
    f32 glow_period;   // 0x2a014
    f32 glow_time;     // 0x2a018
    bool closing_in;   // 0x2a01c
    CVector4D color;   // 0x2a020
    u32 second_slot;   // 0x2a030
    u8 pad_0x2a034[0x2a1d0 - 0x2a034];
    u8 part_a[0x48];  // 0x2a1d0
    u8 part_b[0x50];  // 0x2a218
    u8 part_c[0x8];   // 0x2a268
};
static_assert(__builtin_offsetof(UnkEmmyAI_l5421d8, alert) == 0x14ad0, "UnkEmmyAI_l5421d8 layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l5421d8, second_slot) == 0x2a030, "UnkEmmyAI_l5421d8 layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l5421d8, part_c) == 0x2a268, "UnkEmmyAI_l5421d8 layout");

// Puts the entry on all the layers of the timeline.
static inline void Play(void* timeline, const UnkEmmyKey_b60* key) {
    u32 layers = base::global::timeline::AllLayers().bits;
    fn_7100a2cb7c(static_cast<UnkTimelineComponent*>(timeline), reinterpret_cast<const u64*>(key), &layers, false,
                  -1.0f);
}

static inline f32 NotNegative(f32 v) { return v <= 0.0f ? 0.0f : v; }

static inline void NotNegative(CVector4D& out, const CVector4D& v) {
    out.x = NotNegative(v.x);
    out.y = NotNegative(v.y);
    out.z = NotNegative(v.z);
    out.w = NotNegative(v.w);
}

static inline f32 Min(f32 v, f32 max) { return !(v >= max) ? v : max; }

inline f32 Clamp_l5421d8(const f32& v, const f32& max) { return v <= 0.0f ? 0.0f : v >= max ? max : v; }

void fn_71005421d8(UnkEmmyAI_l5421d8* self, f32 dt) {
    fn_710024fb28(reinterpret_cast<UnkBaseComponent*>(self));
    self->sight.Update(dt);
    self->hearing.Update(dt);
    self->alert.sense.Update(dt);
    self->alert.speed = fn_71005414c8(reinterpret_cast<UnkEmmyAI_b0194*>(self));

    if (self->settings->Get()->charges) {
        fn_7100542988(reinterpret_cast<UnkEmmyAI_l542988*>(self), dt);
        const f32 sign = self->discharging ? 1.0f : -1.0f;
        self->level += sign * (self->settings->Get()->charge_rate * dt);
        void* movement = self->owner->field_0x218;
        const f32& max = movement && fn_71010cc3a4(movement) == 4 ? self->settings->Get()->grabbed_max
                                                                  : self->settings->Get()->max;
        self->level = Clamp_l5421d8(self->level, max);
        self->alert.speed = Min(self->level + self->alert.speed, 4.0f);
    }
    fn_7100543148(reinterpret_cast<UnkEmmyAI_l543148*>(self), dt);

    if (reinterpret_cast<const UnkFrameTimer_l5421d8*>(g_unk_7101d47328)->time - self->alert.since > 0.05f &&
        self->alert.active) {
        self->alert.active = false;
        if (!fn_710009d50c(self->refl_GetDynamicClass(), fn_71004fa488()))
            fn_7100552324(reinterpret_cast<UnkEmmyRelaxAI_b59*>(self));
    }
    fn_7100543484(reinterpret_cast<UnkEmmyLook_l543484*>(self));

    self->glow_time += dt;
    if (self->glow_time >= self->glow_period)
        self->glow_time = 0.0f;
    f32 glow = 1.0f;
    if (!self->barrier) {
        const f32 wave = sinf(self->glow_time / self->glow_period * 6.2831855f + 1.5707964f) * 0.5f + 0.5f;
        if (!(wave >= 1.0f))
            glow = wave < 0.0f ? 0.02f : wave + (1.0f - wave) * 0.02f;
    }

    if (UnkActor* player = fn_7100d7c990(self->owner)) {
        bool closing_in = false;
        if (fn_71005436e8(reinterpret_cast<UnkEmmyAIComponent_b46a1*>(self)) && self->barrier) {
            void* grab = self->owner->field_0x260;
            closing_in = !(grab && fn_710113d83c(grab));
        }
        if (closing_in != self->closing_in || self->alert.IsOther(player)) {
            if (player->field_0x2e8) {
                if (self->alert.IsOther(player) ||
                    (self->owner->field_0x260 && fn_710113d83c(self->owner->field_0x260)))
                    Play(player->field_0x2e8, closing_in ? &g_unk_7101649de8 : &g_unk_7101649de0);
                else
                    Play(player->field_0x2e8, closing_in ? &g_unk_7101649df0 : &g_unk_7101649df8);
            }
            self->closing_in = closing_in;
        }
    }

    CVector4D color;
    NotNegative(color, fn_710007b5c0(&self->color, glow));
    static_cast<UnkModel_l5421d8*>(self->owner->field_0x228)->materials->SetColor(self->glow_slot, color);
    if (self->second_slot != 0xffffffff)
        static_cast<UnkModel_l5421d8*>(self->owner->field_0x228)->materials->SetColor(self->second_slot, color);

    fn_7100543888(self, dt);
    fn_71005012b8(reinterpret_cast<UnkPartA_l5421d8*>(self->part_a), dt);
    fn_71004f3aa0(reinterpret_cast<UnkPartB_l5421d8*>(self->part_b), dt);
    fn_71007053a0(reinterpret_cast<UnkPartC_l5421d8*>(self->part_c), dt);

    // The player it remembers is another one now.
    UnkActor* player = fn_7100d7c990(self->owner);
    if (self->alert.IsOther(player)) {
        UnkActor* old = reinterpret_cast<UnkActor*>(self->alert.player->target);
        if (old->field_0x2e8)
            Play(old->field_0x2e8, &g_unk_7101649de0);
    }
    AssignRef(&self->alert.player, player ? fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(player)) : nullptr);
}
