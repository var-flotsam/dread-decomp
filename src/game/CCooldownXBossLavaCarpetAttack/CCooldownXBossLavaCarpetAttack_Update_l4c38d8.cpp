// CCooldownXBossLavaCarpetAttack's unit (tools/tu_map.py): the attack's update. After the base update, steps the
// carpet's phase (+0x1c8) on the owner's animation, writes the result into the animation's values, runs down the
// timers of the stretches laid so far and hands on to fn_71004c493c.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../src/game_s7/PropertyBagS7.h"
#include "UnkClone.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAnimationComponent.h"
#include "game/CCharClassTweakPlayRateTrack.h"
#include "game/CCooldownXBossAttack.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkBroadphaseObject.h"
#include "types.h"

using base::global::CStrId;
using base::math::Vector3;

struct UnkLaserBite_b59;
void CCooldownXBossAttack_ActivateStartLavaTL(UnkLaserBite_b59* self);

struct UnkClone_fn_71004a8064;
using UnkCarpetStepOwner_l4c38d8 = UnkCloneOwner<UnkClone_fn_71004a8064>;
extern template UnkCarpetStepOwner_l4c38d8&
base::global::CRntVector<UnkCarpetStepOwner_l4c38d8>::GrowAt(u32);

extern CStrId g_unk_71726d7b58 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726d7b60 __attribute__((visibility("hidden")));

struct UnkCarpetAttack_l4c3d9c;
bool fn_71004c3d9c(UnkCarpetAttack_l4c3d9c* self, Vector3* from, f32 min_distance, Vector3* to, bool* started,
                   f32* start_time, f32* last_time, f32 time);

struct UnkLavaAttack_l4c52d4;
void fn_71004c4194(UnkLavaAttack_l4c52d4* self);

struct UnkLavaCarpet_l4c493c;
void fn_71004c493c(UnkLavaCarpet_l4c493c* self, f32 dt);

enum UnkCarpetPhase_l4c38d8 : u32 {
    kCarpetIdle = 0,
    kCarpetReady = 1,
    kCarpetSpread = 2,
    kCarpetSpreadMore = 3,
    kCarpetHold = 4,
    kCarpetEnd = 5,
};

// One step of a carpet pattern.
struct UnkCarpetStep_l4c38d8 {
    u8 pad_0x0[0xc];
    f32 min_distance;  // 0xc
    f32 time;          // 0x10
    f32 play_rate;     // 0x14
};

struct UnkCarpetDef_l4c38d8 {
    u8 pad_0x0[0xec];
    f32 forward;  // 0xec
    u8 pad_0xf0[0x100 - 0xf0];
    base::global::CRntVector<base::global::CRntVector<UnkCarpetStepOwner_l4c38d8>> patterns;  // 0x100
    f32 hold_speed;                                                                           // 0x128

    UnkCarpetStep_l4c38d8* StepAt(u32 pattern, u32 step) {
        return reinterpret_cast<UnkCarpetStep_l4c38d8*>(patterns[pattern].GrowAt(step).ptr);
    }
};
static_assert(__builtin_offsetof(UnkCarpetDef_l4c38d8, hold_speed) == 0x128, "layout");

struct UnkCarpetOwner_l4c38d8 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkCarpetStretch_l4c38d8 {
    bool started;
    Vector3 from;    // 0x4
    Vector3 to;      // 0x10
    f32 start_time;  // 0x1c
    f32 last_time;   // 0x20
    bool spreading;  // 0x24
    u8 pad_0x25[0x30 - 0x25];
};
static_assert(sizeof(UnkCarpetStretch_l4c38d8) == 0x30, "layout");

struct UnkCarpetStretches_l4c38d8 {
    u32 count;
    // Room for thirty; a stretch is made in place when it is added.
    alignas(UnkCarpetStretch_l4c38d8) u8 storage[30 * sizeof(UnkCarpetStretch_l4c38d8)];

    UnkCarpetStretch_l4c38d8* begin() { return reinterpret_cast<UnkCarpetStretch_l4c38d8*>(storage); }
    UnkCarpetStretch_l4c38d8* end() { return begin() + count; }
    UnkCarpetStretch_l4c38d8& Last() { return *(end() - 1); }
};

struct UnkCarpetSelf_l4c38d8 {
    void** vtable;
    UnkCarpetOwner_l4c38d8* owner;  // 0x8
    u8 pad_0x10[0x58 - 0x10];
    UnkEntry* shape;  // 0x58
    u8 pad_0x60[0x68 - 0x60];
    UnkCarpetDef_l4c38d8* def;  // 0x68
    u8 pad_0x70[0x1c0 - 0x70];
    u32 pattern;  // 0x1c0
    u32 step;     // 0x1c4
    u32 phase;    // 0x1c8
    u8 pad_0x1cc[0x1d0 - 0x1cc];
    UnkCarpetStep_l4c38d8* current;        // 0x1d0
    UnkCarpetStretches_l4c38d8 stretches;  // 0x1d8
    f32 progress;                          // 0x77c

    void vf_0xe8() { reinterpret_cast<void (*)(UnkCarpetSelf_l4c38d8*)>(vtable[0xe8 / 8])(this); }

    // Probes the floor for `stretch` and moves its ends along.
    bool Probe(UnkCarpetStretch_l4c38d8& stretch, f32 min_distance, f32 time) {
        return fn_71004c3d9c(reinterpret_cast<UnkCarpetAttack_l4c3d9c*>(this), &stretch.from, min_distance, &stretch.to,
                             &stretch.started, &stretch.start_time, &stretch.last_time, time);
    }

    // Spreads the newest stretch as the current step says.
    bool SpreadLast() {
        UnkCarpetStep_l4c38d8* now = current;
        g_tunable_char_class_tweak_play_rate_track.field_0x80 = now->play_rate;
        return Probe(stretches.Last(), now->min_distance, now->time);
    }

    void StartLava() {
        fn_7100d35a98(shape, true);
        CCooldownXBossAttack_ActivateStartLavaTL(reinterpret_cast<UnkLaserBite_b59*>(this));
    }
};
static_assert(__builtin_offsetof(UnkCarpetSelf_l4c38d8, stretches) == 0x1d8, "layout");
static_assert(__builtin_offsetof(UnkCarpetSelf_l4c38d8, progress) == 0x77c, "layout");

static inline void SetValue(UnkAnimationComponent* animation, const CStrId& key, f32 value) {
    fn_710033187c(reinterpret_cast<PropertyBag*>(animation->field_0x80), key, value);
}

static inline bool InLavaTrack(UnkAnimationComponent* animation) {
    return fn_710117b348(animation, fn_7100bf9a78());
}

// The attack's actions play on this track.
static const u64 kBodyTrack = 0xf4061ff25a2163d6;

void fn_71004c38d8(UnkCarpetSelf_l4c38d8* self, f32 dt) {
    fn_71004c1968(reinterpret_cast<UnkWhipSend_b58*>(self), dt);
    f32 lava = 0.0f;
    UnkAnimationComponent* animation = self->owner->animation;
    switch (self->phase) {
    case kCarpetIdle:
        SetValue(animation, g_unk_71726d7b60, 0.0f);
        break;
    case kCarpetReady:
        SetValue(animation, g_unk_71726d7b60, 0.0f);
        if (InLavaTrack(animation)) {
            self->vf_0xe8();
            self->StartLava();
            lava = 1.0f;
        }
        break;
    case kCarpetSpread: {
        CStrId name(*fn_7101177ae8(animation, kBodyTrack));
        u64 action = name.data->Key();
        f32 progress;
        if (action == 0xa09023cf545201f2 || action == 0xb31b575ac4147394)
            progress = 100.0f;
        else
            progress = fn_7101177ea0(animation, kBodyTrack);
        SetValue(animation, g_unk_71726d7b60, progress);
        if (InLavaTrack(animation)) {
            self->vf_0xe8();
            if (self->SpreadLast()) {
                fn_71004c4194(reinterpret_cast<UnkLavaAttack_l4c52d4*>(self));
            } else {
                self->StartLava();
                lava = 1.0f;
            }
        }
        break;
    }
    case kCarpetSpreadMore:
        SetValue(animation, g_unk_71726d7b60, fn_7101177ea0(animation, kBodyTrack));
        if (InLavaTrack(animation)) {
            self->vf_0xe8();
            if (self->SpreadLast()) {
                fn_71004c4194(reinterpret_cast<UnkLavaAttack_l4c52d4*>(self));
            } else {
                self->StartLava();
                lava = 1.0f;
            }
        }
        break;
    case kCarpetHold: {
        g_tunable_char_class_tweak_play_rate_track.field_0x80 = self->current->play_rate;
        UnkCarpetStretch_l4c38d8& held = self->stretches.Last();
        held.start_time += dt;
        self->progress += dt * 60.0f * self->def->hold_speed;
        SetValue(animation, g_unk_71726d7b60, self->progress);
        if (InLavaTrack(animation)) {
            held.spreading = true;
            self->vf_0xe8();
            fn_7100d35a98(self->shape, false);
            UnkCarpetStep_l4c38d8* next = self->def->StepAt(self->pattern, self->step);
            self->Probe(held, next->min_distance + 2.0f * self->def->forward, next->time);
            self->StartLava();
            lava = 1.0f;
        }
        break;
    }
    case kCarpetEnd:
        SetValue(animation, g_unk_71726d7b60, 100.0f);
        fn_71004c1e08(reinterpret_cast<UnkLaserBite_b59*>(self));
        fn_7100d35a98(self->shape, false);
        break;
    }

    if (UnkAnimationComponent* values = self->owner->animation)
        SetValue(values, g_unk_71726d7b58, lava);
    for (UnkCarpetStretch_l4c38d8& stretch : self->stretches) {
        if (stretch.spreading && stretch.started && stretch.start_time > 0.0f) {
            stretch.start_time -= dt;
            if (stretch.start_time < 0.0f)
                stretch.start_time = 0.0f;
        }
    }
    fn_71004c493c(reinterpret_cast<UnkLavaCarpet_l4c493c*>(self), dt);
}
