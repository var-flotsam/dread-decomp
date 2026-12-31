// CChozoCommanderAIComponent unit (665): the damage handler. In the ultimate grab's test mode it starts that attack
// (+0x150d0) unless one is running; it soaks hits while shielded, else scales and caps the damage and may start the
// stage change.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAIAttackComponent.h"
#include "game/CBossAIComponent.h"
#include "game/CCharClassLifeComponent.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/CDamageSourceFactor.h"
#include "game/CGrabComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU54.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkTimelineComponent.h"
#include "reflected/CCharClassCommanderGroundStageChangeTrack.h"
#include "types.h"

struct UnkGrabComponent_ovb0057;

struct UnkCommanderPlayer_l4519b8 {
    void** vtable;
    u8 pad_0x8[0x198];
    base::reflection::ReflectedObject* current;  // 0x1a0

    void vf_0x178() { reinterpret_cast<void (*)(UnkCommanderPlayer_l4519b8*)>(vtable[0x178 / 8])(this); }
};

struct UnkCommanderLife_l4519b8 {
    u8 pad_0x0[0x50];
    f32 fMaxLife;      // 0x50
    f32 fCurrentLife;  // 0x54
};

struct UnkStageLimits_l4519b8 {
    u8 pad_0x0[0x94];
    f32 field_0x94;
    f32 field_0x98;
};

struct UnkCommanderOwner_l4519b8 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x140];
    UnkCommanderLife_l4519b8* life;  // 0x1b8
    u8 pad_0x1c0[0x60];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x38];
    void* grab;  // 0x260
    u8 pad_0x268[0x10];
    UnkCommanderPlayer_l4519b8* player;  // 0x278
    u8 pad_0x280[0x68];
    UnkTimelineComponent* timeline;  // 0x2e8
};
static_assert(__builtin_offsetof(UnkCommanderOwner_l4519b8, timeline) == 0x2e8, "");

struct UnkHitSource_l4519b8 {
    void** vtable;

    const base::math::Matrix44* vf_0x70() {
        return reinterpret_cast<const base::math::Matrix44* (*)(UnkHitSource_l4519b8*)>(vtable[0x70 / 8])(this);
    }
};

struct UnkCommanderHit_l4519b8 {
    u8 pad_0x0[0x20];
    bool handled;  // 0x20
    u8 pad_0x21[0x3f];
    UnkHitSource_l4519b8* source;  // 0x60
    u8 pad_0x68[0x10];
    base::math::Vector3 field_0x78;  // 0x78
    u8 pad_0x84[0x30];
    u32 flags;  // 0xb4
    u8 pad_0xb8[0x40];
    f32 damage;  // 0xf8
};
static_assert(__builtin_offsetof(UnkCommanderHit_l4519b8, damage) == 0xf8, "");

struct UnkCommanderCharClass_l4519b8 {
    u8 pad_0x0[0x15c0];
    u8 factors[0x70];      // 0x15c0
    u8 factors_alt[0x70];  // 0x1630
};

struct UnkCommanderAI_l4519b8 {
    u8 pad_0x0[0x30];
    UnkCommanderOwner_l4519b8* owner;  // 0x30
    u8 pad_0x38[0x1108];
    u32 field_0x1140;
    u8 pad_0x1144[0x1385c];
    UnkCommanderCharClass_l4519b8* char_class;  // 0x149a0
    u8 pad_0x149a8[0x728];
    u8 entry_0x150d0[0x720];
    u8 entry_0x157f0[0x508];
    f32 soaked;                  // 0x15cf8
    bool shielded;               // 0x15cfc
    u8 pad_0x15cfd[0x3];
    f32 field_0x15d00;
    u8 pad_0x15d04;
    bool can_soak;               // 0x15d05
    u8 pad_0x15d06[0xe];
    f32 field_0x15d14;
    u8 pad_0x15d18[0x58];
    bool bUltimateGrabTestMode;  // 0x15d70
    u8 pad_0x15d71[0x147];
    bool may_switch;  // 0x15eb8
    bool switched;    // 0x15eb9
    u8 pad_0x15eba[0x2e];
    base::math::Vector3 hit_pos;      // 0x15ee8
    base::math::Vector3 field_0x15ef4;  // 0x15ef4
};
static_assert(__builtin_offsetof(UnkCommanderAI_l4519b8, char_class) == 0x149a0, "");
static_assert(__builtin_offsetof(UnkCommanderAI_l4519b8, entry_0x157f0) == 0x157f0, "");
static_assert(__builtin_offsetof(UnkCommanderAI_l4519b8, bUltimateGrabTestMode) == 0x15d70, "");
static_assert(__builtin_offsetof(UnkCommanderAI_l4519b8, hit_pos) == 0x15ee8, "");

static inline base::math::Vector3 Translation(const base::math::Matrix44& m) {
    return base::math::Vector3(m.m[3], m.m[7], m.m[11]);
}

// Whether the second factor table applies from now on: switches to it for good on the matching entry.
static inline bool SwitchesFactors(UnkCommanderAI_l4519b8* self) {
    if (fn_7101105970(reinterpret_cast<UnkScorpiusAI_b69a4*>(self)) == self->entry_0x157f0 && self->may_switch) {
        self->switched = true;
        return true;
    }
    return false;
}

static inline base::math::Vector3 TransformPoint(const base::math::Matrix44& m, const base::math::Vector3& point) {
    return TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&m), &point);
}

// CLEANUP(steering): barrier: keeps a load of the damage in each arm of the factor table's choice
u32 fn_71004519b8(UnkCommanderAI_l4519b8* self, UnkCommanderHit_l4519b8* hit) {
    if (self->bUltimateGrabTestMode) {
        UnkCommanderPlayer_l4519b8* player = self->owner->player;
        // The player's entry is read before the player is checked, as in the original.
        base::reflection::ReflectedObject* current = player->current;
        bool ultimate = current && fn_710009d50c(current->refl_GetDynamicClass(), fn_710043d5e8());
        if (player && !ultimate) {
            void* grab = self->owner->grab;
            if (grab && fn_710113d83c(grab))
                fn_710113b8cc(static_cast<UnkGrabComponent_ovb0057*>(grab));
            self->owner->player->vf_0x178();
            fn_7101134420(reinterpret_cast<UnkCommanderPlayer_b67a2*>(self->owner->player), self->entry_0x150d0, false,
                          0, nullptr, -1.0f);
        }
        return 1;
    }

    if (u32 result = fn_71003adaf8(reinterpret_cast<UnkQuetzoaXAI_b58*>(self),
                                   reinterpret_cast<UnkQuetzoaXMessage_b58*>(hit)))
        return result;

    if (self->field_0x1140 == 0) {
        if (UnkCommanderLife_l4519b8* life = self->owner->life) {
            if (!self->shielded) {
                f32 max_life = life->fMaxLife;
                f32 current_life = life->fCurrentLife;
                const UnkStageLimits_l4519b8* limits =
                    reinterpret_cast<const UnkStageLimits_l4519b8*>(&g_tunable_char_class_life_component);
                f32 low = limits->field_0x94;
                f32 high = limits->field_0x98;
                f32 damage;
                u8* factors;
                if (self->switched || SwitchesFactors(self)) {
                    damage = hit->damage;
                    // An empty barrier: the damage is loaded in each arm, as in the original, not once below them.
                    asm volatile("" ::: "memory");
                    factors = self->char_class->factors_alt;
                } else {
                    damage = hit->damage;
                    factors = self->char_class->factors;
                }
                f32 factor_damage = damage * CDamageSourceFactor_GetFactorForDamageFlags(
                                                 reinterpret_cast<UnkRobotSoldierTable_A2_b69*>(factors), hit->flags);
                fn_71008c1538(reinterpret_cast<UnkRequest*>(hit), factor_damage);
                f32 limit = current_life - (max_life + (low + high) * -0.5f);
                fn_71008c1538(reinterpret_cast<UnkRequest*>(hit), limit < hit->damage ? limit : hit->damage);
                hit->handled = true;
                UnkAnimationComponent* animation = self->owner->animation;
                if (animation &&
                    fn_710117b348(animation, CCharClassCommanderGroundStageChangeTrack::refl_GetClass()) &&
                    current_life - hit->damage < max_life - low) {
                    u64 request = fn_710117ae38(animation, 0x46b21f327512700cull, false) ? 0x344e6b8e8781639bull
                                                                                         : 0xb1908e0ac25fa340ull;
                    UnkSendAction(animation, request, 0xf4061ff25a2163d6ull, 0,
                                  base::global::timeline::AllLayers().bits);
                    if (fn_7100d7c990(reinterpret_cast<UnkActor*>(self->owner)) &&
                        fn_7100d7c990(reinterpret_cast<UnkActor*>(self->owner))->field_0x220) {
                        UnkSendAction(fn_7100d7c990(reinterpret_cast<UnkActor*>(self->owner))->field_0x220, request,
                                      0xf4061ff25a2163d6ull, 0, base::global::timeline::AllLayers().bits);
                    }
                }
            } else if (!self->can_soak) {
                return 2;
            } else {
                self->soaked = hit->damage + self->soaked;
                self->field_0x15d00 = 1.0f;
                u64 id = 0x8d1b8dfce0a09065ull;
                UnkTimelineComponent* timeline = self->owner->timeline;
                if (timeline && !fn_7100a2be94(timeline, &id)) {
                    self->hit_pos = Translation(self->owner->transform);
                    if (hit->source) {
                        self->hit_pos = TransformPoint(fn_7100078314(&fn_710002614c(&self->owner->transform)),
                                                       Translation(*hit->source->vf_0x70()));
                    }
                    self->field_0x15ef4 = hit->field_0x78;
                    UnkTimelineComponent* target_timeline = self->owner->timeline;
                    u32 mask = base::global::timeline::AllLayers().bits;
                    fn_7100a2cb7c(target_timeline, &id, &mask, false, -1.0f);
                }
                return 1;
            }
        }
    }

    if (hit->flags & 0x20) {
        if (UnkTimelineComponent* timeline = self->owner->timeline) {
            u32 mask = base::global::timeline::AllLayers().bits;
            fn_7100a2cb7c(timeline, &g_unk_71016496f0, &mask, false, -1.0f);
            self->field_0x15d14 = 2.5f;
        }
    }
    return 0;
}
