// CCooldownXBossLavaCarpetAttack's unit (tools/tu_map.py): the attack's update. After the base update, steps the
// carpet's phase (+0x1c8) on the owner's animation, writes the result into the animation's values, runs down the
// timers of the active carpet segments and hands on to fn_71004c493c. Names and layouts are placeholders.
#include "../../../src/game_s7/PropertyBagS7.h"
#include "UnkClone.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAnimationComponent.h"
#include "game/CCharClassTweakPlayRateTrack.h"
#include "game/CCooldownXBossAttack.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkBroadphaseObject.h"
#include "types.h"

using base::global::CStrId;

struct UnkLaserBite_b59;
void CCooldownXBossAttack_ActivateStartLavaTL(UnkLaserBite_b59* self);

struct UnkClone_fn_71004a8064;
using UnkCarpetStepOwner_l4c38d8 = UnkCloneOwner<UnkClone_fn_71004a8064>;
extern template UnkCarpetStepOwner_l4c38d8&
base::global::CRntVector<UnkCarpetStepOwner_l4c38d8>::GrowAt(u32);

extern CStrId g_unk_71726d7b58 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726d7b60 __attribute__((visibility("hidden")));

struct UnkCarpetSelf_l4c38d8;
bool fn_71004c3d9c(UnkCarpetSelf_l4c38d8* self, f32* start, f32* end, bool* active, f32* timer, f32* extra,
                   f32 offset, f32 length);
void fn_71004c4194(UnkCarpetSelf_l4c38d8* self);
void fn_71004c493c(UnkCarpetSelf_l4c38d8* self, f32 dt);

// The tunable's play rate of the carpet track.
struct UnkCarpetTunable_l4c38d8 {
    u8 pad_0x0[0x80];
    f32 field_0x80;
};

// One step of a carpet pattern.
struct UnkCarpetStep_l4c38d8 {
    u8 pad_0x0[0xc];
    f32 field_0xc;
    f32 field_0x10;
    f32 field_0x14;
};

struct UnkCarpetDef_l4c38d8 {
    u8 pad_0x0[0xec];
    f32 field_0xec;
    u8 pad_0xf0[0x100 - 0xf0];
    base::global::CRntVector<base::global::CRntVector<UnkCarpetStepOwner_l4c38d8>> patterns;  // 0x100
    f32 field_0x128;
};
static_assert(__builtin_offsetof(UnkCarpetDef_l4c38d8, field_0x128) == 0x128, "layout");

struct UnkCarpetOwner_l4c38d8 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* field_0x220;
};

struct UnkCarpetSegment_l4c38d8 {
    bool active;
    f32 start[3];  // 0x4
    f32 end[3];    // 0x10
    f32 timer;     // 0x1c
    f32 field_0x20;
    bool field_0x24;
    u8 pad_0x25[0x30 - 0x25];
};

// The segments laid so far, in place.
struct UnkCarpetSegments_l4c38d8 {
    u32 count;
    UnkCarpetSegment_l4c38d8 items[30];

    UnkCarpetSegment_l4c38d8* begin() { return items; }
    UnkCarpetSegment_l4c38d8* end() { return &items[count]; }
    UnkCarpetSegment_l4c38d8& Last() { return end()[-1]; }
};

struct UnkCarpetSelf_l4c38d8 {
    void** vtable;
    UnkCarpetOwner_l4c38d8* owner;
    u8 pad_0x10[0x58 - 0x10];
    UnkEntry* field_0x58;
    u8 pad_0x60[0x68 - 0x60];
    UnkCarpetDef_l4c38d8* def;
    u8 pad_0x70[0x1c0 - 0x70];
    u32 pattern;
    u32 step;
    u32 phase;
    u8 pad_0x1cc[0x1d0 - 0x1cc];
    UnkCarpetStep_l4c38d8* current;
    UnkCarpetSegments_l4c38d8 segments;  // 0x1d8
    f32 field_0x77c;

    void vf_0xe8() { reinterpret_cast<void (*)(UnkCarpetSelf_l4c38d8*)>(vtable[0xe8 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkCarpetSelf_l4c38d8, segments) == 0x1d8, "layout");
static_assert(__builtin_offsetof(UnkCarpetSelf_l4c38d8, field_0x77c) == 0x77c, "layout");

static inline void SetValue(UnkAnimationComponent* anim, const CStrId& key, f32 value) {
    fn_710033187c(reinterpret_cast<PropertyBag*>(anim->field_0x80), key, value);
}

static inline bool InLavaTrack(UnkAnimationComponent* anim) { return fn_710117b348(anim, fn_7100bf9a78()); }

// Lays the newest segment along the current step.
static inline bool LayLast(UnkCarpetSelf_l4c38d8* self) {
    UnkCarpetStep_l4c38d8* current = self->current;
    reinterpret_cast<UnkCarpetTunable_l4c38d8*>(&g_tunable_char_class_tweak_play_rate_track)->field_0x80 = current->field_0x14;
    UnkCarpetSegment_l4c38d8& seg = self->segments.Last();
    return fn_71004c3d9c(self, seg.start, seg.end, &seg.active, &seg.timer, &seg.field_0x20, current->field_0xc,
                         current->field_0x10);
}

static inline void StartLava(UnkCarpetSelf_l4c38d8* self) {
    fn_7100d35a98(self->field_0x58, true);
    CCooldownXBossAttack_ActivateStartLavaTL(reinterpret_cast<UnkLaserBite_b59*>(self));
}

void fn_71004c38d8(UnkCarpetSelf_l4c38d8* self, f32 dt) {
    fn_71004c1968(reinterpret_cast<UnkWhipSend_b58*>(self), dt);
    const u64 kind = 0xf4061ff25a2163d6;
    f32 rate = 0.0f;
    UnkAnimationComponent* anim = self->owner->field_0x220;
    switch (self->phase) {
    case 0:
        SetValue(anim, g_unk_71726d7b60, 0.0f);
        break;
    case 1:
        SetValue(anim, g_unk_71726d7b60, 0.0f);
        if (InLavaTrack(anim)) {
            self->vf_0xe8();
            StartLava(self);
            rate = 1.0f;
        }
        break;
    case 2: {
        CStrId name(*fn_7101177ae8(anim, kind));
        u64 hash = name.data->Key();
        f32 value;
        if (hash == 0xa09023cf545201f2 || hash == 0xb31b575ac4147394)
            value = 100.0f;
        else
            value = fn_7101177ea0(anim, kind);
        SetValue(anim, g_unk_71726d7b60, value);
        if (InLavaTrack(anim)) {
            self->vf_0xe8();
            if (LayLast(self)) {
                fn_71004c4194(self);
            } else {
                StartLava(self);
                rate = 1.0f;
            }
        }
        break;
    }
    case 3:
        SetValue(anim, g_unk_71726d7b60, fn_7101177ea0(anim, kind));
        if (InLavaTrack(anim)) {
            self->vf_0xe8();
            if (LayLast(self)) {
                fn_71004c4194(self);
            } else {
                StartLava(self);
                rate = 1.0f;
            }
        }
        break;
    case 4: {
        reinterpret_cast<UnkCarpetTunable_l4c38d8*>(&g_tunable_char_class_tweak_play_rate_track)->field_0x80 = self->current->field_0x14;
        UnkCarpetSegment_l4c38d8& seg = self->segments.Last();
        seg.timer += dt;
        self->field_0x77c += dt * 60.0f * self->def->field_0x128;
        SetValue(anim, g_unk_71726d7b60, self->field_0x77c);
        if (InLavaTrack(anim)) {
            seg.field_0x24 = true;
            self->vf_0xe8();
            fn_7100d35a98(self->field_0x58, false);
            UnkCarpetStep_l4c38d8* step = reinterpret_cast<UnkCarpetStep_l4c38d8*>(
                self->def->patterns[self->pattern].GrowAt(self->step).ptr);
            fn_71004c3d9c(self, seg.start, seg.end, &seg.active, &seg.timer, &seg.field_0x20,
                          step->field_0xc + 2.0f * self->def->field_0xec, step->field_0x10);
            StartLava(self);
            rate = 1.0f;
        }
        break;
    }
    case 5:
        SetValue(anim, g_unk_71726d7b60, 100.0f);
        fn_71004c1e08(reinterpret_cast<UnkLaserBite_b59*>(self));
        fn_7100d35a98(self->field_0x58, false);
        break;
    }
    if (UnkAnimationComponent* track = self->owner->field_0x220)
        SetValue(track, g_unk_71726d7b58, rate);
    for (UnkCarpetSegment_l4c38d8& seg : self->segments) {
        if (seg.field_0x24 && seg.active && seg.timer > 0.0f) {
            seg.timer -= dt;
            if (seg.timer < 0.0f)
                seg.timer = 0.0f;
        }
    }
    fn_71004c493c(self, dt);
}
