// CAbilityOpticCamouflage (unit 432): the cloak's fixed cost while its state is 6 (directly or through the
// state-7 sub state). With energy left it spends the tunable amount of special energy; without, it either
// switches the cloak off or takes the tunable amount out of life.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityOpticCamouflage.h"
#include "game/CLifeComponent.h"
#include "game/CSpecialEnergyComponent.h"
#include "types.h"

struct UnkTarget429;

struct UnkOpticTunable_l3246d8 {
    u8 pad_0x0[0x5c];
    f32 energy_cost;  // 0x5c
    bool off_when_empty;  // 0x60
    u8 pad_0x61[0x1f];
    f32 life_cost;  // 0x80
};

struct UnkEnergyTunable_l3246d8 {
    u8 pad_0x0[0x30];
    f32 recover_time_fast;  // 0x30
    f32 recover_time;       // 0x34
};

struct UnkOpticLife_l3246d8 {
    u8 pad_0x0[0x54];
    f32 life;  // 0x54
    u8 pad_0x58[0x4];
    bool field_0x5c;
};

struct UnkOpticEnergy_l3246d8 {
    u8 pad_0x0[0x44];
    f32 energy;  // 0x44
    u8 pad_0x48[0x8];
    f32 recover_time_fast;  // 0x50
    f32 recover_time;       // 0x54
};

struct UnkOpticActor_l3246d8 {
    u8 pad_0x0[0x1b8];
    UnkOpticLife_l3246d8* life;  // 0x1b8
};

struct UnkOpticPart_l3246d8 {
    u8 pad_0x0[0x10];
    UnkOpticEnergy_l3246d8* energy;  // 0x10
};

struct UnkOpticOwner_l3246d8 {
    u8 pad_0x0[0x30];
    UnkOpticActor_l3246d8* actor;  // 0x30
    u8 pad_0x38[0xb0];
    UnkOpticPart_l3246d8* part;  // 0xe8
};

struct UnkOpticSubState_l3246d8 {
    u8 pad_0x0[0x10];
    s32 state;  // 0x10
};

struct UnkOpticAbility_l3246d8;

struct UnkOpticAbilityVtable_l3246d8 {
    void* pad_0x0[20];
    void (*vf_0xa0)(UnkOpticAbility_l3246d8* self, bool off);
};

struct UnkOpticAbility_l3246d8 {
    UnkOpticAbilityVtable_l3246d8* vtable;
    u8 pad_0x8[0x18];
    UnkOpticSubState_l3246d8* sub;  // 0x20
    u8 pad_0x28[0x8c];
    s32 state;  // 0xb4
    u8 pad_0xb8[0x8];
    UnkOpticOwner_l3246d8* owner;  // 0xc0
};

void fn_71003246d8(void* ability) {
    UnkOpticAbility_l3246d8* self = static_cast<UnkOpticAbility_l3246d8*>(ability);
    s32 state = self->state;
    if (state == 7) {
        if (!self->sub)
            return;
        state = self->sub->state;
    }
    if (state != 6)
        return;

    UnkOpticOwner_l3246d8* owner = self->owner;
    UnkOpticEnergy_l3246d8* energy = owner->part->energy;
    const UnkOpticTunable_l3246d8& tunable = reinterpret_cast<const UnkOpticTunable_l3246d8&>(g_tunable_ability_optic_camouflage);
    if (!(energy->energy <= 0.0f)) {
        fn_7100a1feac(reinterpret_cast<UnkTarget429*>(energy), tunable.energy_cost);
    } else {
        if (tunable.off_when_empty) {
            self->vtable->vf_0xa0(self, true);
            return;
        }
        if (UnkOpticActor_l3246d8* actor = owner->actor) {
            UnkOpticLife_l3246d8* life = actor->life;
            if (life && !life->field_0x5c) {
                f32 limit = life->life - 1.0f;
                f32 amount = tunable.life_cost;
                f32 damage = amount >= limit ? limit : amount;
                if (amount <= 0.0f)
                    damage = 0.0f;
                CLifeComponent_SubtractLifeAmount(reinterpret_cast<UnkLifeValues*>(life), damage);
            }
        }
    }
    const UnkEnergyTunable_l3246d8& energy_tunable =
        reinterpret_cast<const UnkEnergyTunable_l3246d8&>(g_tunable_special_energy_component);
    energy->recover_time_fast = energy_tunable.recover_time_fast;
    energy->recover_time = energy_tunable.recover_time;
}
