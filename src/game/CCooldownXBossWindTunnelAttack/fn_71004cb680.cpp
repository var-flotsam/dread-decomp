// CCooldownXBossWindTunnelAttack's unit (tools/tu_map.py unit 751): the attack's update. Until the wind starts it
// counts down the fire timer while the character class allows firing, then starts the wind (or, when the player is
// busy, gives up at once); every frame the collider g_unk_71726d8108 follows the player's ability. Names and
// layouts are placeholders.
#include "../../game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CCooldownXBossAttack.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkAttackComponent.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2553.h"
#include "reflected/CCharClassCooldownXBossCanFireTrack.h"
#include "reflected/CCharClassIgnoreGaleTrack.h"
#include "types.h"

struct UnkWindTunnelFan_b61a2;
struct UnkWindTunnelEnd_ovb0265;
struct UnkAbilitySpeedBooster;
void fn_71004cbaa8(UnkWindTunnelFan_b61a2* self);
void fn_71004cbc28(UnkWindTunnelEnd_ovb0265* self);
void fn_7100f0e238(void* target, bool on);
UnkAbility* fn_7100df5308(UnkPlayer* self);
bool fn_710033f074(const UnkAbilitySpeedBooster* self);
char* fn_71004d7524();
u32 fn_71004ba0e4(char* p0, u32 p1);
extern UnkDesc_SpitSend g_unk_710164b958;
extern const base::global::CStrId g_unk_71726d8108 __attribute__((visibility("hidden")));
extern const f32 g_unk_7101a3eadc;  // the time before the attack may give up waiting

struct UnkWindTunnelName_l4cb680 {
    u8 pad_0x0[0x30];
    u64 hash;  // 0x30
};

struct UnkWindTunnelDef_l4cb680 {
    u8 pad_0x0[0x100];
    UnkWindTunnelName_l4cb680* action;  // 0x100
    u8 pad_0x108[0x10];
    s32 shots;     // 0x118
    f32 min_time;  // 0x11c
};

struct UnkWindTunnelState_l4cb680 {
    u8 pad_0x0[0x10];
    s32 state;  // 0x10
};

struct UnkWindTunnelAbility_l4cb680 {
    u8 pad_0x0[0x20];
    UnkWindTunnelState_l4cb680* parent;  // 0x20
    u8 pad_0x28[0x8c];
    s32 state;  // 0xb4
    u8 pad_0xb8[0x441 - 0xb8];
    bool field_0x441;
    u8 pad_0x442[0x6b0 - 0x442];
    UnkWindTunnelState_l4cb680* field_0x6b0;

    s32 State() const {
        s32 s = state;
        if (s == 7 && parent)
            s = parent->state;
        return s;
    }
};
static_assert(__builtin_offsetof(UnkWindTunnelAbility_l4cb680, field_0x6b0) == 0x6b0, "layout");

struct UnkWindTunnelCounter_l4cb680 {
    u8 pad_0x0[0x8];
    s32 count;  // 0x8
};

struct UnkWindTunnelAttack_l4cb680 {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x58];
    UnkWindTunnelDef_l4cb680* def;  // 0x68
    s32 shots;                      // 0x70
    f32 fire_timer;                 // 0x74
    bool active;                    // 0x78
    u8 pad_0x79[3];
    u32 field_0x7c;
    u8 pad_0x80[4];
    bool gave_up;  // 0x84
    u8 pad_0x85[3];
    f32 field_0x88;
    bool check_gale;  // 0x8c
    u8 pad_0x8d[3];
    f32 time;  // 0x90
};

void fn_71004cc018(UnkWindTunnelAttack_l4cb680* self, f32 dt);
void fn_71004cbd24(UnkWindTunnelAttack_l4cb680* self);

static inline UnkWindTunnelAbility_l4cb680* AsAbility(UnkAbility* ability) {
    return reinterpret_cast<UnkWindTunnelAbility_l4cb680*>(ability);
}

// Starts the wind unless the player ignores gales or is busy; gives up at once when the player is busy.
static inline void StartWind(UnkWindTunnelAttack_l4cb680* self) {
    if (self->check_gale) {
        if (UnkActor* actor = fn_7100d7c990(self->owner)) {
            UnkAnimationComponent* anim = static_cast<UnkAnimationComponent*>(actor->field_0x220);
            if (anim && fn_710117ae38(anim, 0xc906c3bd30e0562f, false)) {
                bool ignore = fn_710117b348(static_cast<UnkAnimationComponent*>(actor->field_0x220),
                                            CCharClassIgnoreGaleTrack::refl_GetClass());
                bool paused = fn_7100df5a4c(g_unk_7101d47310);
                if (ignore || paused)
                    return;
            } else if (fn_7100df5a4c(g_unk_7101d47310)) {
                return;
            }
        }
    }
    if (!fn_7100d7c990(self->owner))
        return;
    UnkGameManager* manager = g_unk_7101d47310;
    UnkWindTunnelAbility_l4cb680* main = AsAbility(fn_7100df5308(reinterpret_cast<UnkPlayer*>(manager)));
    UnkWindTunnelAbility_l4cb680* booster = AsAbility(fn_7100df5928(reinterpret_cast<UnkPlayer*>(manager)));
    bool main_linked = main && main->field_0x6b0 && main->field_0x6b0->state == 2;
    bool main_busy = main && main->State() == 6;
    bool booster_busy = booster && booster->State() == 6;
    bool booster_on = booster && fn_710033f074(reinterpret_cast<const UnkAbilitySpeedBooster*>(booster));
    bool busy = main_linked || main_busy || booster_busy || booster_on;
    if (busy) {
        self->owner->field_0x278->vf_0x178();
        self->active = true;
    } else {
        void* anim = self->owner->field_0x220;
        u64 hash = self->def->action->hash;
        base::reflection::UnkReflTypeIdArg mode;
        mode.id = 0;
        base::reflection::UnkReflTypeIdArg mask;
        mask.id = base::reflection::refl_GetEnumNot8<0x7101d57cb8, 0x7101d57cc8>();
        bool started = CAnimationComponent_SendActionToTrack(anim, hash, 0xf4061ff25a2163d6, &mode,
                                                             &g_unk_710164b958, &g_unk_7172769740, &mask);
        self->active = started;
        if (!started)
            return;
    }
    fn_71004cbaa8(reinterpret_cast<UnkWindTunnelFan_b61a2*>(self));
    fn_7100f0e238(reinterpret_cast<char*>(g_unk_7101d47310) + 0x38, false);
    fn_71004cbc28(reinterpret_cast<UnkWindTunnelEnd_ovb0265*>(self));
}

void fn_71004cb680(UnkWindTunnelAttack_l4cb680* self, f32 dt) {
    fn_71004c1968(reinterpret_cast<UnkWhipSend_b58*>(self), dt);
    self->time += dt;
    if (!self->active) {
        if (self->time >= g_unk_7101a3eadc || self->gave_up) {
            if (self->field_0x88 >= self->def->min_time &&
                reinterpret_cast<UnkWindTunnelCounter_l4cb680*>(fn_71004d7524())->count == 0) {
                StartWind(self);
            }
        } else if (fn_710117b348(static_cast<UnkAnimationComponent*>(self->owner->field_0x220),
                                 CCharClassCooldownXBossCanFireTrack::refl_GetClass())) {
            self->fire_timer -= dt;
            if (self->fire_timer <= 0.0f) {
                self->fire_timer = 0.0f;
                UnkWindTunnelDef_l4cb680* def = self->def;
                s32 max_shots = def->shots;
                s32 shots = self->shots;
                if (max_shots >= 0 ? shots < max_shots
                                   : shots < s32(fn_71004ba0e4(reinterpret_cast<char*>(def), self->field_0x7c))) {
                    self->shots++;
                    fn_71004cbd24(self);
                } else {
                    self->gave_up = true;
                }
            }
        }
    }
    fn_71004cc018(self, dt);
    if (!fn_7100d7c990(self->owner))
        return;
    UnkWindTunnelAbility_l4cb680* ability = AsAbility(fn_7100df5308(reinterpret_cast<UnkPlayer*>(g_unk_7101d47310)));
    if (!ability)
        return;
    UnkCollisionContainer* container = self->owner->field_0x2a0;
    if (!container)
        return;
    bool flag = ability->field_0x441;
    if (UnkCollisionObject* object = fn_71008640a4(container, &g_unk_71726d8108))
        fn_7100d35a98(reinterpret_cast<UnkEntry*>(object), flag);
}
