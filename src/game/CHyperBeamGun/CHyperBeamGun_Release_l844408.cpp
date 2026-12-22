// CHyperBeamGun unit: while active, a charged gun resets its charge; otherwise it resets two timeline values, sends
// the owner's animation the action fitting its current one and stops the two sounds. Names and layouts are placeholders.
#include "../../game_s2/UnkSpitSend.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "game/CFXComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2730.h"
#include "game/UnkTimelineCalls.h"
#include "types.h"

inline UnkSound* base::snd::SoundHandle::Get() const {
    if (ref && ref->serial == serial && serial != -1)
        return ref->object;
    return nullptr;
}

extern const u64 g_unk_710164aca0;  // reached through the GOT
extern const u64 g_unk_710164aca8;  // reached through the GOT

struct UnkInputComponent;
struct CHyperBeamGunState_ovb0127;
void fn_71008458f8(CHyperBeamGunState_ovb0127* self, bool flag);

struct UnkHyperBeamOwner_l8435f0 {
    u8 pad_0x0[0x1d8];
    UnkInputComponent* input;  // 0x1d8
    u8 pad_0x1e0[0x40];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x58];
    UnkWorld* fx;  // 0x280
    u8 pad_0x288[0x60];
    UnkTimelineComponent* timeline;  // 0x2e8
};
static_assert(__builtin_offsetof(UnkHyperBeamOwner_l8435f0, timeline) == 0x2e8, "layout");

// The layout of CHyperBeamGun_Update_l8435f0.cpp, with the sounds named.
struct UnkHyperBeamGun_l8435f0 {
    void* vtable;
    u8 pad_0x8[0x10];
    UnkHyperBeamOwner_l8435f0* owner;  // 0x18
    u8 pad_0x20[0x1880];
    u32 fire_state;  // 0x18a0
    u32 field_0x18a4;
    u8 pad_0x18a8[0x10];
    base::snd::SoundHandle sound_a;  // 0x18b8
    base::snd::SoundHandle sound_b;  // 0x18c8
    u8 pad_0x18d8[0x20];
    bool can_charge;  // 0x18f8
    u8 pad_0x18f9;
    bool active;  // 0x18fa
    u8 pad_0x18fb;
    f32 field_0x18fc;
    bool charged;  // 0x1900
    bool field_0x1901;
    bool field_0x1902;
    u8 pad_0x1903;
    f32 charge;      // 0x1904
    f32 charge_max;  // 0x1908
    f32 field_0x190c;
    f32 delay;  // 0x1910
    f32 glow;   // 0x1914
};
static_assert(__builtin_offsetof(UnkHyperBeamGun_l8435f0, sound_b) == 0x18c8, "layout");
static_assert(__builtin_offsetof(UnkHyperBeamGun_l8435f0, glow) == 0x1914, "layout");

static inline void StopSound(UnkHyperBeamGun_l8435f0* self, base::snd::SoundHandle* sound) {
    if (sound->Get())
        fn_7100d7c510(reinterpret_cast<UnkShipRechargeEntity_b49a4*>(self->owner), sound, 0.0f, 0.0f);
}

void fn_7100844408(UnkHyperBeamGun_l8435f0* self) {
    if (!self->active)
        return;
    if (self->charged) {
        fn_71008458f8(reinterpret_cast<CHyperBeamGunState_ovb0127*>(self), fn_7101196fd8(g_unk_7101d47330));
        self->charge = 0.0f;
        u32 state = self->fire_state;
        self->field_0x18a4 = state;
        self->glow = self->charge_max;
        self->field_0x1902 = false;
        if (state == 0)
            return;
        UnkPart* part = fn_7101152b90(self->owner->fx, 0x805489787ebd4a19);
        if (!part)
            return;
        fn_7101152c0c(reinterpret_cast<UnkObject*>(self->owner->fx), part, 0, 1);
        return;
    }
    // At function scope: none of their stack slots is shared.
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
    if (animation && self->can_charge && !fn_710117ae38(animation, 0x054287c91177295f, false) &&
        !fn_710117ae38(animation, 0x8b433509a5380892, false)) {
        switch (static_cast<int>(fn_710117ae38(animation, 0x90b0b24b6a6a9e1d, false))) {
            // Declared before the first case label: no lifetime markers, so each keeps a slot of its own.
            base::reflection::UnkReflTypeIdArg chargeMode, chargeMask, endMode, endMask, idleMode, idleMask;
        default:
            chargeMode.id = 0x200;
            chargeMask.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(animation, 0x2b58fe4f8b7b9dfd, 0xf4061ff25a2163d6, &chargeMode,
                                                  &g_action_blend_time_default, &g_anim_time_ref_to_end_fraction, &chargeMask);
            break;
        case 0:
            if (fn_710117ae38(animation, 0x33963557fd146e7a, false) ||
                fn_710117ae38(animation, 0xc5ab5dad085632f3, false)) {
                endMode.id = 0;
                endMask.id = base::global::timeline::AllLayers().bits;
                CAnimationComponent_SendActionToTrack(animation, 0xe0a181c51453ea91, 0xf4061ff25a2163d6, &endMode,
                                                      &g_action_blend_time_default, &g_anim_time_ref_start, &endMask);
            } else {
                idleMode.id = 0;
                idleMask.id = base::global::timeline::AllLayers().bits;
                CAnimationComponent_SendActionToTrack(animation, 0x2b58fe4f8b7b9dfd, 0xf4061ff25a2163d6, &idleMode,
                                                      &g_action_blend_time_default, &g_anim_time_ref_start, &idleMask);
            }
            break;
        }
    }
    StopSound(self, &self->sound_a);
    StopSound(self, &self->sound_b);
}
