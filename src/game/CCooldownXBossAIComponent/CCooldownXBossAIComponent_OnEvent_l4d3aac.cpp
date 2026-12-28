// CCooldownXBossAIComponent's unit (tools/tu_map.py): the event handler. After the base's step, one id ends the
// phase (an action, fn_71004d0cf4 and fn_71004d3f44); the other picks a lava drop pattern (a tuned one, or a
// random one of the attack's), plays the phase 2 action, sets the boss's life range for its phase and records
// where the target stands.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdlib.h>

#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/CBossAIComponent.h"
#include "game/CCooldownXBossAIComponent.h"
#include "game/CCooldownXBossFireBallDef.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkCooldownXTunable.h"
#include "game/UnkTUProperty.h"
#include "reflected/CCharClassCooldownXBossPhase2ActionTrack.h"
#include "types.h"

using base::global::CStrId;

struct UnkCooldownXBossTimeline_b60a2;
void fn_71004d3f44(UnkCooldownXBossTimeline_b60a2* self);

extern CStrId g_unk_71726d82d0;
extern CStrId g_unk_71726d82c8;
extern UnkTunable g_tunable_char_class_cooldown_x_boss_lava_drops_attack;

// What this function reads of the two attacks' tunables.
struct UnkCooldownXPatternTunable_l4d3aac {
    u8 pad_0x0[0x24];
    s32 pattern;  // 0x24
};

struct UnkCooldownXLavaDrops_l4d3aac : base::reflection::ReflectedObject {
    u8 pad_0x8[0x168];
    s32 pattern_count;  // 0x170
};

struct UnkCooldownXLife_l4d3aac {
    void** vtable;

    void SetLow(f32 value, bool apply) {
        reinterpret_cast<void (*)(UnkCooldownXLife_l4d3aac*, f32, bool)>(vtable[0x168 / 8])(this, value, apply);
    }
    void SetHigh(f32 value) {
        reinterpret_cast<void (*)(UnkCooldownXLife_l4d3aac*, f32)>(vtable[0x170 / 8])(this, value);
    }
};

struct UnkCooldownXOwner_l4d3aac {
    u8 pad_0x0[0x1b8];
    UnkCooldownXLife_l4d3aac* life;  // 0x1b8
    u8 pad_0x1c0[0x60];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkCooldownXEvent_l4d3aac {
    u8 pad_0x0[0x10];
    CStrId id;  // 0x10
};

struct UnkCooldownXAI_l4d3aac {
    u8 pad_0x0[0x30];
    UnkCooldownXOwner_l4d3aac* owner;  // 0x30
    u8 pad_0x38[0x15150 - 0x38];
    UnkCooldownXLavaDrops_l4d3aac* attack;  // 0x15150
    u8 pad_0x15158[0x15650 - 0x15158];
    u32 field_0x15650;
    bool field_0x15654;
    u8 pad_0x15655[0x15680 - 0x15655];
    s32 phase;  // 0x15680
    u8 pad_0x15684[0x15750 - 0x15684];
    s32 pattern;  // 0x15750
    u8 pad_0x15754[0x15820 - 0x15754];
    base::math::Vector3 position;  // 0x15820
    f32 field_0x1582c;
    f32 field_0x15830;
    u8 pad_0x15834[2];
    bool leave_grab;  // 0x15836
};
static_assert(__builtin_offsetof(UnkCooldownXAI_l4d3aac, leave_grab) == 0x15836, "layout");

// The animation's flags are passed by value, as the actions' are.
static inline void SetFlags(UnkAnimationComponent* animation, UnkFlags_7101176ea8 flags, bool on, bool reset) {
    fn_7101178564(reinterpret_cast<UnkShakernautCtrl_b53*>(animation),
                  reinterpret_cast<const UnkShakernautId_b53*>(&flags), on, reset);
}

static inline const UnkCooldownXPatternTunable_l4d3aac& PatternTunable(const UnkTunable& tunable) {
    return reinterpret_cast<const UnkCooldownXPatternTunable_l4d3aac&>(tunable);
}

static inline u32 RandBelow(u32 n) { return n == 0 ? 0 : (rand() & 0x7fff) % n; }

// The boss's highest and lowest life in a phase.
static inline f32 HighLife(s32 phase) {
    switch (phase) {
    case 0:
        return g_tunable_char_class_cooldown_x_boss_ai_component.phases[0].high;
    case 1:
        return g_tunable_char_class_cooldown_x_boss_ai_component.phases[1].high;
    case 2:
        return g_tunable_char_class_cooldown_x_boss_ai_component.phases[2].high;
    case 3:
        return g_tunable_char_class_cooldown_x_boss_ai_component.phases[3].high;
    default:
        return 0.0f;
    }
}

static inline f32 LowLife(s32 phase) {
    switch (phase) {
    case 0:
        return g_tunable_char_class_cooldown_x_boss_ai_component.phases[0].low;
    case 1:
        return g_tunable_char_class_cooldown_x_boss_ai_component.phases[1].low;
    case 2:
        return g_tunable_char_class_cooldown_x_boss_ai_component.phases[2].low;
    case 3:
        return g_tunable_char_class_cooldown_x_boss_ai_component.phases[3].low;
    default:
        return 0.0f;
    }
}

static inline base::math::Vector3 Position(const UnkActor* actor) {
    return base::math::Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

void fn_71004d3aac(UnkCooldownXAI_l4d3aac* self, const UnkCooldownXEvent_l4d3aac* event) {
    fn_71003ad45c(reinterpret_cast<UnkSelf_71003ad45c*>(self), event);
    self->field_0x15650 = 0;
    UnkAnimationComponent* animation = self->owner->animation;
    UnkCooldownXLife_l4d3aac* life = self->owner->life;
    if (!animation || !life)
        return;

    if (event->id == g_unk_71726d82d0) {
        UnkSendAction(animation, 0x1103a527ce41749b, 0xf4061ff25a2163d6, 1,
                      base::global::timeline::AllLayers().bits);
        fn_71004d0cf4(reinterpret_cast<UnkCooldownXMsgAI_ovb0088*>(self), false, true);
        fn_71004d3f44(reinterpret_cast<UnkCooldownXBossTimeline_b60a2*>(self));
    } else if (event->id == g_unk_71726d82c8) {
        UnkCooldownXLavaDrops_l4d3aac* attack = self->attack;
        attack = fn_710009d50c(attack->refl_GetDynamicClass(), fn_71004add20()) ? attack : nullptr;
        s32 count = attack->pattern_count;
        s32 forced = PatternTunable(g_tunable_char_class_cooldown_x_boss_lava_drops_attack).pattern;
        if (forced >= 0 && forced < count)
            self->pattern = PatternTunable(g_tunable_char_class_cooldown_x_boss_wind_tunnel_attack).pattern;
        else
            self->pattern = RandBelow(count);

        u64 action;
        if (self->leave_grab) {
            action = 0x6807ded87add32d0;
        } else {
            UnkTrackQuery query = {CCharClassCooldownXBossPhase2ActionTrack::refl_GetClass(), nullptr, -1.0f};
            fn_710117b08c(animation, &query);
            action = query.result
                         ? static_cast<CCharClassCooldownXBossPhase2ActionTrack*>(query.result)->sAction.data->Key()
                         : 0xee0204a29a395d8e;
        }
        SetFlags(animation, 0x80, true, false);
        UnkSendAction(animation, action, 0xf4061ff25a2163d6, 1, base::global::timeline::AllLayers().bits);

        life->SetHigh(HighLife(self->phase));
        life->SetLow(LowLife(self->phase), true);
        self->field_0x1582c = 0.0f;
        self->field_0x15830 = 0.0f;
        self->position = Position(fn_7100d7c990(reinterpret_cast<UnkActor*>(self->owner)));
        self->field_0x15654 = true;
        self->leave_grab = false;
    }
}
