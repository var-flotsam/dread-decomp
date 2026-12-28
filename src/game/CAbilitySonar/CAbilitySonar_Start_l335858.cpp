// CAbilitySonar's unit (tools/tu_map.py unit 434). Sets a value of the owner's component from
// CTunableSpecialEnergyComponent, then (except in mode 2) plays two sounds, silencing them when they are already
// playing, and places the object at +0x398 at the owner; stores the owner's position, shows the object at +0x390
// there and clears the items at +0x3d4.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "base/UnkNoArg.h"
#include "base/math/CVector.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/snd/SoundSlot.h"
#include "game/CAbility.h"
#include "game/CAbilitySonar.h"
#include "game/UnkRenderManager.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU0.h"
#include "game/UnkTU101.h"
#include "game/UnkTU133.h"
#include "game/UnkTU134.h"
#include "game/UnkTU284.h"
#include "game/UnkTU285.h"
#include "game/UnkTimelineComponent.h"
#include "game/sound/CSoundManager.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::snd::SoundHandle;

struct UnkActor;
namespace base::math { struct Vector3; }
struct UnkXformNode;
struct UnkSonarEffect_ovb0085;
struct UnkSonarEffectOwner_ovb0085;
void fn_71003356ac(UnkNoArg, UnkSonarEffect_ovb0085* effect, UnkSonarEffectOwner_ovb0085* owner);
void fn_7100145ef4(UnkSwitchObject* self);

extern base::reflection::UnkTunable g_tunable_special_energy_component;  // CTunableSpecialEnergyComponent
extern const u64 g_unk_7101648fc0;
__attribute__((visibility("hidden"))) extern const CVector3D g_unk_7101648fe0;
__attribute__((visibility("hidden"))) extern const CVector3D g_unk_7101648fec;

struct UnkSpecialEnergyTunable_l335858 {
    u8 pad_0x0[0x38];
    f32 field_0x38;
};

struct UnkSonarOwner_l335858 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0x54 - 0x48];
    f32 y;  // 0x54
    u8 pad_0x58[0x64 - 0x58];
    f32 z;  // 0x64

    CVector3D Position() const { return {x, y, z}; }
};

struct UnkSonarEnergy_l335858 {
    u8 pad_0x0[0x50];
    CVector2D field_0x50;
};

struct UnkSonarEnergyLink_l335858 {
    u8 pad_0x0[0x10];
    UnkSonarEnergy_l335858* energy;  // 0x10
};

struct UnkSonarHolder_l335858 {
    u8 pad_0x0[0x30];
    UnkSonarOwner_l335858* owner;  // 0x30
    u8 pad_0x38[0xe8 - 0x38];
    UnkSonarEnergyLink_l335858* energy;  // 0xe8
};

static inline void Silence(const SoundHandle& handle) {
    if (UnkSound* sound = handle.Get())
        fn_7100105c9c(reinterpret_cast<UnkPlayingSound_ovb0074*>(sound), 0.0f);
}

struct UnkSonarItem_l335858 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
};

struct UnkAbilitySonar_l335858 {
    u8 pad_0x0[0xc0];
    UnkSonarHolder_l335858* holder;  // 0xc0
    u8 pad_0xc8[0x390 - 0xc8];
    UnkSwitchObject* field_0x390;
    UnkSwitchObject* field_0x398;
    u8 pad_0x3a0[0x3c8 - 0x3a0];
    u32 field_0x3c8;
    u32 field_0x3cc;
    f32 field_0x3d0;
    base::UnkCountedArray<UnkSonarItem_l335858*, 1> items;  // 0x3d4: capacity unknown
    u8 pad_0x3e0[0x6e0 - 0x3e0];
    CVector2D field_0x6e0;
    CVector2D field_0x6e8;
    CVector2D field_0x6f0;
    u8 pad_0x6f8[0x758 - 0x6f8];
    bool field_0x758;
    u8 pad_0x759[0x760 - 0x759];
    u8 field_0x760[0x18];
    u8 field_0x778[0x18];
    SoundHandle field_0x790;
    SoundHandle field_0x7a0;
};
static_assert(__builtin_offsetof(UnkAbilitySonar_l335858, field_0x7a0) == 0x7a0, "layout");

static inline SoundHandle PlaySound(void* entry, UnkSonarOwner_l335858* owner) {
    return fn_7101023f04(g_unk_7101d47318, entry, reinterpret_cast<UnkDropPlayer_ovb0208*>(owner), nullptr, 0);
}

static inline void SetPosition(UnkSwitchObject* object, const CVector3D& position) {
    fn_7100146d84(reinterpret_cast<UnkFxObject_ovb0041*>(object), reinterpret_cast<const base::math::Vector3*>(&position));
}

static inline void SetSecondPosition(UnkSwitchObject* object, const CVector3D& position) {
    fn_7100145f28(object, reinterpret_cast<const base::math::Vector3*>(&position));
}

void fn_7100335858(UnkAbilitySonar_l335858* self, s32 mode) {
    fn_71002f9f18(reinterpret_cast<UnkSmLockon_A1_b64*>(self), mode);
    if (UnkSonarEnergyLink_l335858* link = self->holder->energy) {
        if (UnkSonarEnergy_l335858* energy = link->energy) {
            f32 value = reinterpret_cast<const UnkSpecialEnergyTunable_l335858*>(&g_tunable_special_energy_component)->field_0x38;
            energy->field_0x50 = CVector2D{value, value};
        }
    }
    if (UnkSonarOwner_l335858* owner = self->holder->owner) {
        CVector3D pos = owner->Position();
        if (mode != 2) {
            self->field_0x790 = PlaySound(self->field_0x760, owner);
            self->field_0x7a0 = PlaySound(self->field_0x778, owner);
            Silence(self->field_0x790);
            Silence(self->field_0x7a0);
            if (UnkSwitchObject* first = self->field_0x398) {
                fn_7100208a40(first->field_0x28);
                fn_7100146e60(self->field_0x398, true);
                SetPosition(self->field_0x398, owner->Position());
                fn_7100146d98(reinterpret_cast<UnkFxObject_ovb0041*>(self->field_0x398),
                              reinterpret_cast<const base::math::Vector3*>(&g_unk_7101648fe0));
                fn_71003356ac(UnkNoArg(),
                              reinterpret_cast<UnkSonarEffect_ovb0085*>(self->field_0x398),
                              reinterpret_cast<UnkSonarEffectOwner_ovb0085*>(owner));
            }
        }
        fn_7100d7c828(reinterpret_cast<UnkActor*>(owner), &g_unk_7101648fc0, false);
        self->field_0x3d0 = g_tunable_ability_sonar.fade_time;
        CVector2D flat;
        fn_710007b430(&flat, &pos);
        self->field_0x6e0.x = flat.x;
        self->field_0x6e0.y = flat.y;
    }
    self->field_0x6e8.x = self->field_0x6e0.x;
    self->field_0x6e8.y = self->field_0x6e0.y;
    self->field_0x6f0.x = 0.0f;
    self->field_0x6f0.y = 0.0f;
    self->field_0x3cc = self->field_0x3c8;
    if (UnkSwitchObject* second = self->field_0x390) {
        fn_7100145e94(second, true);
        fn_7100145ef4(self->field_0x390);
        fn_7100207be8(reinterpret_cast<UnkXformNode*>(self->field_0x390->field_0x28),
                      reinterpret_cast<const base::math::Vector3*>(&g_unk_7101648fec));
        SetSecondPosition(self->field_0x390, CVector3D{self->field_0x6e8.x, self->field_0x6e8.y, 0.0f});
        f32 one = 1.0f;
        fn_7100219294(g_unk_7101d47300, 0x90e4f789f8288231ull, &one, 0);
    }
    for (UnkSonarItem_l335858 **it = self->items.begin(), **end = self->items.end(); it != end; ++it)
        (*it)->vf_0x20();
    self->items.count = 0;
    self->field_0x758 = false;
}
