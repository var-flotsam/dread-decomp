// CAbilityOpticCamouflage (unit 432): one shot of the cloak's cost. With energy left it spends the gun's
// amount of special energy; without, it either switches the cloak off or takes the cost out of life.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityOpticCamouflage.h"
#include "game/CLifeComponent.h"
#include "game/CSpecialEnergyComponent.h"
#include "game/UnkCameraCtrl.h"
#include "types.h"

struct UnkTarget429;

f32 fn_71003245a4(void* self, const UnkCameraCtrl* gun);
f32 fn_7100324470(void* self, UnkCameraCtrl* gun);

struct UnkOpticTunable_l324394 {
    u8 pad_0x0[0x60];
    bool off_when_empty;  // 0x60
};

struct UnkEnergyTunable_l324394 {
    u8 pad_0x0[0x30];
    f32 recover_time_fast;  // 0x30
    f32 recover_time;       // 0x34
};

struct UnkOpticLife_l324394 {
    u8 pad_0x0[0x54];
    f32 life;  // 0x54
    u8 pad_0x58[0x4];
    bool field_0x5c;
};

struct UnkOpticEnergy_l324394 {
    u8 pad_0x0[0x44];
    f32 energy;  // 0x44
    u8 pad_0x48[0x8];
    f32 recover_time_fast;  // 0x50
    f32 recover_time;       // 0x54
};

struct UnkOpticActor_l324394 {
    u8 pad_0x0[0x1b8];
    UnkOpticLife_l324394* life;  // 0x1b8
};

struct UnkOpticPart_l324394 {
    u8 pad_0x0[0x10];
    UnkOpticEnergy_l324394* energy;  // 0x10
};

struct UnkOpticOwner_l324394 {
    u8 pad_0x0[0x30];
    UnkOpticActor_l324394* actor;  // 0x30
    u8 pad_0x38[0xb0];
    UnkOpticPart_l324394* part;  // 0xe8
};

struct UnkOpticAbility_l324394;

struct UnkOpticAbilityVtable_l324394 {
    void* pad_0x0[20];
    void (*vf_0xa0)(UnkOpticAbility_l324394* self, bool off);
};

struct UnkOpticAbility_l324394 {
    UnkOpticAbilityVtable_l324394* vtable;
    u8 pad_0x8[0xb8];
    UnkOpticOwner_l324394* owner;  // 0xc0
};

void fn_7100324394(UnkOpticAbility_l324394* self, UnkCameraCtrl* gun) {
    UnkOpticOwner_l324394* owner = self->owner;
    UnkOpticEnergy_l324394* energy = nullptr;
    if (owner->part)
        energy = owner->part->energy;
    const f32& left = energy->energy;
    if (!(left <= 0.0f)) {
        fn_7100a1feac(reinterpret_cast<UnkTarget429*>(energy), fn_71003245a4(self, gun));
    } else {
        if (reinterpret_cast<const UnkOpticTunable_l324394&>(g_tunable_ability_optic_camouflage).off_when_empty) {
            self->vtable->vf_0xa0(self, true);
            return;
        }
        if (UnkOpticActor_l324394* actor = owner->actor) {
            UnkOpticLife_l324394* life = actor->life;
            if (life && !life->field_0x5c) {
                f32 limit = life->life - 1.0f;
                f32 amount = fn_7100324470(self, gun);
                f32 damage = amount >= limit ? limit : amount;
                if (amount <= 0.0f)
                    damage = 0.0f;
                CLifeComponent_SubtractLifeAmount(reinterpret_cast<UnkLifeValues*>(life), damage);
            }
        }
    }
    const UnkEnergyTunable_l324394& tunable = reinterpret_cast<const UnkEnergyTunable_l324394&>(g_tunable_special_energy_component);
    energy->recover_time_fast = tunable.recover_time_fast;
    energy->recover_time = tunable.recover_time;
}
