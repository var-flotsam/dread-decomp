// CHyperBeamGun unit (tools/tu_map.py, unit 1305): the beam gun base's update. While active, a charged gun
// resets its charge and turns the glow effect on; otherwise it resets two timeline values, sends the owner's
// animation the idle action that fits its current state, and stops the two looping sounds. Names and layouts
// are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "game/CFXComponent.h"
#include "game/UnkAnimationComponent.h"
#include "base/snd/SoundSlot.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2730.h"
#include "game/UnkTimelineCalls.h"
#include "base/snd/SoundHandle.h"
#include "types.h"

inline UnkSound* base::snd::SoundHandle::Get() const { if (ref && ref->serial == serial && serial != -1) return ref->object; return nullptr; }

extern const u64 g_unk_710164aca0;  // reached through the GOT
extern const u64 g_unk_710164aca8;  // reached through the GOT

struct UnkHyperBeamGun_l8435f0;
struct CHyperBeamGunState_ovb0127;
void fn_71008458f8(CHyperBeamGunState_ovb0127* self, bool flag);

struct UnkHyperBeamOwner_l844408 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x58];
    UnkWorld* fx;  // 0x280
    u8 pad_0x288[0x60];
    UnkTimelineComponent* timeline;  // 0x2e8
};
static_assert(__builtin_offsetof(UnkHyperBeamOwner_l844408, timeline) == 0x2e8, "layout");

struct UnkHyperBeamGun_l844408 {
    u8 pad_0x0[0x18];
    UnkHyperBeamOwner_l844408* owner;  // 0x18
    u8 pad_0x20[0x1880];
    u32 fire_state;  // 0x18a0
    u32 field_0x18a4;
    u8 pad_0x18a8[0x10];
    base::snd::SoundHandle sound_a;  // 0x18b8
    base::snd::SoundHandle sound_b;  // 0x18c8
    u8 pad_0x18d8[0x20];
    struct Flags {
        bool can_charge;  // 0x18f8
        u8 pad_0x1;
        bool active;  // 0x18fa
        u8 pad_0x3[5];
        bool charged;  // 0x1900
        bool field_0x1901;
        bool field_0x1902;
        u8 pad_0x1903;
    } flags;
    f32 charge;      // 0x1904
    f32 charge_max;  // 0x1908
    u8 pad_0x190c[0x8];
    f32 glow;  // 0x1914
};
static_assert(__builtin_offsetof(UnkHyperBeamGun_l844408, sound_b) == 0x18c8, "layout");
static_assert(__builtin_offsetof(UnkHyperBeamGun_l844408, glow) == 0x1914, "layout");

static const u64 kGlowPart = 0x805489787ebd4a19;
static const u64 kIdleTrack = 0xf4061ff25a2163d6;

static inline void StopSound(UnkHyperBeamGun_l844408* self, base::snd::SoundHandle* sound) {
    if (sound->Get())
        fn_7100d7c510(reinterpret_cast<UnkShipRechargeEntity_b49a4*>(self->owner), sound, 0.0f, 0.0f);
}

void fn_7100844408(UnkHyperBeamGun_l8435f0* gun) {
    auto* self = reinterpret_cast<UnkHyperBeamGun_l844408*>(gun);
    if (!self->flags.active)
        return;
    if (self->flags.charged) {
        fn_71008458f8(reinterpret_cast<CHyperBeamGunState_ovb0127*>(self), fn_7101196fd8(g_unk_7101d47330));
        self->charge = 0.0f;
        self->field_0x18a4 = self->fire_state;
        self->glow = self->charge_max;
        self->flags.field_0x1902 = false;
        if (self->field_0x18a4 == 0)
            return;
        UnkPart* part = fn_7101152b90(self->owner->fx, kGlowPart);
        if (!part)
            return;
        fn_7101152c0c(reinterpret_cast<UnkObject*>(self->owner->fx), part, 0, 1);
        return;
    }
    // At function scope: none of their stack slots is shared, as in the original.
    base::reflection::UnkReflTypeIdArg value;
    // Sets the timeline value of `id` to the all-bits mask.
    auto resetTimeline = [&](UnkTimelineComponent* timeline, const u64* id) {
        value.id = base::global::timeline::AllLayers().bits;
        fn_7100a2cb7c(timeline, id, &value.id, false, -1.0f);
    };
    if (UnkTimelineComponent* timeline = self->owner->timeline) {
        resetTimeline(timeline, &g_unk_710164aca0);
        resetTimeline(timeline, &g_unk_710164aca8);
    }
    UnkAnimationComponent* animation = self->owner->animation;
    if (animation && self->flags.can_charge && !fn_710117ae38(animation, 0x054287c91177295f, false) &&
        !fn_710117ae38(animation, 0x8b433509a5380892, false)) {
        switch (static_cast<int>(fn_710117ae38(animation, 0x90b0b24b6a6a9e1d, false))) {
            // Declared before the first case label: no lifetime markers, so each keeps a slot of its own.
            base::reflection::UnkReflTypeIdArg mode1, mask1, mode2, mask2, mode3, mask3;
        case 1:
            mode1.id = 0x200;
            mask1.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(animation, 0x2b58fe4f8b7b9dfd, kIdleTrack, &mode1, &g_action_blend_time_default,
                                                  &g_anim_time_ref_to_end_fraction, &mask1);
            break;
        default:
            if (fn_710117ae38(animation, 0x33963557fd146e7a, false) ||
                fn_710117ae38(animation, 0xc5ab5dad085632f3, false)) {
                mode2.id = 0;
                mask2.id = base::global::timeline::AllLayers().bits;
                CAnimationComponent_SendActionToTrack(animation, 0xe0a181c51453ea91, kIdleTrack, &mode2,
                                                      &g_action_blend_time_default, &g_anim_time_ref_start, &mask2);
            } else {
                mode3.id = 0;
                mask3.id = base::global::timeline::AllLayers().bits;
                CAnimationComponent_SendActionToTrack(animation, 0x2b58fe4f8b7b9dfd, kIdleTrack, &mode3,
                                                      &g_action_blend_time_default, &g_anim_time_ref_start, &mask3);
            }
            break;
        }
    }
    StopSound(self, &self->sound_a);
    StopSound(self, &self->sound_b);
}
