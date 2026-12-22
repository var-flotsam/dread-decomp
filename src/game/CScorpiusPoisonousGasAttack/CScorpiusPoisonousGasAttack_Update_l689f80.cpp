// CScorpiusPoisonousGasAttack's unit: the update. It starts the charged attack and its animation, grows the
// shock wave until the attack time and flags the Scorpius AI as gassing. Names and layouts are placeholders.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/AnimTime.h"
#include "game/CAttack.h"
#include "game/CScorpiusAttack.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkTU1501.h"
#include "reflected/CCharClassScorpiusPoisonousGasAttack.h"
#include "types.h"

using base::reflection::ReflectedObject;

void fn_710068685c(CAttack* self, f32 dt);
bool fn_7100689c0c(UnkGasAttack* self);
void fn_710080f3c4(void* wave, f32 radius, f32 length);

struct UnkScorpiusTunable_ovb0127 {
    u8 pad_0x0[0x2c];
    f32 attack_time;    // 0x2c
    f32 wave_length;    // 0x30
    f32 growing_time;   // 0x34
    u8 pad_0x38[4];
    f32 charging_time;  // 0x3c
};
extern UnkScorpiusTunable_ovb0127 g_unk_7172702030;

struct UnkPoisonGasEnd_l689f80;
__attribute__((visibility("hidden"))) extern UnkPoisonGasEnd_l689f80 g_unk_71727034b8;

struct UnkScorpiusGasFlags_l689f80 {
    bool gassing;
    bool gassingTarget;
};

struct UnkScorpiusAI_l689f80 {
    u8 pad_0x0[0x14cf8];
    UnkScorpiusGasFlags_l689f80 gas;  // 0x14cf8
};

struct UnkPoisonGasAttack_l689f80 : CAttack {
    u8 pad_0x28[0x8];
    bool spread;  // 0x30
    u8 pad_0x31[3];
    f32 timer;  // 0x34
    u8 pad_0x38[8];
    bool growing;  // 0x40
    u8 pad_0x41[7];
    void* wave;  // 0x48
    u8 pad_0x50[0xc];
    u32 state;                                   // 0x5c
    CCharClassScorpiusPoisonousGasAttack* data;  // 0x60
};
static_assert(__builtin_offsetof(UnkPoisonGasAttack_l689f80, data) == 0x60, "layout");

static inline UnkScorpiusAI_l689f80* ScorpiusAI_l689f80(UnkActor* actor) {
    ReflectedObject* ai = static_cast<ReflectedObject*>(actor->field_0x240);
    if (!ai)
        return nullptr;
    return fn_710009d50c(ai->refl_GetDynamicClass(), fn_7100690c74()) ? reinterpret_cast<UnkScorpiusAI_l689f80*>(ai) : nullptr;
}

static inline ActionBlendTime BlendOver_l689f80(f32 seconds) {
    ActionBlendTime blend;
    blend.bone_mask_id = kNoBoneMask;
    blend.time.value = seconds;
    blend.time.unit = kAnimTimeSeconds;
    return blend;
}

void fn_7100689f80(UnkPoisonGasAttack_l689f80* self, f32 dt) {
    fn_710068685c(self, dt);
    f32 time = self->timer + dt;
    self->timer = time;
    if (self->state == 0) {
        if (fn_7100689c0c(reinterpret_cast<UnkGasAttack*>(self)) && self->timer >= g_unk_7172702030.charging_time) {
            self->timer = 0.0f;
            self->state = 1;
            UnkSendAction(OwnerActor(self)->field_0x220, self->data->sAfterChargeAttackAnim.data->Key(), 0xf4061ff25a2163d6, 0,
                          BlendOver_l689f80(0.12f), g_anim_time_ref_start, base::global::timeline::AllLayers().bits);
        }
    } else if (self->state == 1) {
        if (self->growing) {
            const UnkScorpiusTunable_ovb0127& tunable = g_unk_7172702030;
            if (self->spread && time >= tunable.attack_time) {
                fn_7100686960(reinterpret_cast<UnkGasAttack*>(self), &g_unk_71727034b8, 0, -1.0f, -1.0f);
                fn_710080f3c4(self->wave, 0.0f, -1.0f);
                self->growing = false;
            } else {
                fn_710080f3c4(self->wave, 0.0f, time * tunable.wave_length / tunable.growing_time);
            }
        }
        UnkScorpiusGasFlags_l689f80& gas = ScorpiusAI_l689f80(OwnerActor(self))->gas;
        gas.gassing = true;
        if (fn_7100d7c990(OwnerActor(self))) {
            if (void* helper = fn_7100d7c990(OwnerActor(self))->field_0x208) {
                if (fn_71009e6434(static_cast<UnkHelper*>(helper)))
                    gas.gassingTarget = true;
            }
        }
    }
}
