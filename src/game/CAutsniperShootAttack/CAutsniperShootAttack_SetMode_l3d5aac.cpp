// CAutsniperShootAttack's unit (tools/tu_map.py unit 576): switches the aiming mode (+0x54). Mode 2 locks the
// shot (animation key set, aim sound stopped), mode 1 tells the navigation and stops the aim sound, mode 0
// clears the key or aims at the target.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "game/CAnimationComponent.h"
#include "game/CAutsniperShootAttack.h"
#include "game/UnkAIComponent.h"
#include "game/UnkTU2523.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::reflection::ReflectedObject;

// As src/game/CAutsniperShootAttack/CAutsniperShootAttack_Modes_ovb0122.cpp declares them.
struct UnkEntityWithSound;
struct UnkShipRechargeEntity_b49a4;
base::snd::SoundHandle fn_7100d7c590(UnkEntityWithSound* self, void* a);
struct UnkAutsniperShootAttack_ovb0122;

// The aim sound's id (+0x0) and the shot's animation id (+0x18).
struct UnkAutsniperIds_ovb0122 {
    u8 sound[0x18];
    u8 anim[0x8];
};
extern UnkAutsniperIds_ovb0122 g_unk_71726bf838 __attribute__((visibility("hidden")));

struct UnkAutsniperOwner_l3d5aac {
    u8 pad_0x0[0x220];
    void* anim;  // 0x220
    u8 pad_0x228[0x18];
    ReflectedObject* ai;  // 0x240, a CAutsniperAIComponent
};

struct UnkAutsniperAttack_l3d5aac {
    void** vtable;
    UnkAutsniperOwner_l3d5aac* owner;  // 0x8
    u8 pad_0x10[0x44];
    u32 mode;  // 0x54
    u8 pad_0x58[0x24];
    base::math::Vector3 target;  // 0x7c
};
static_assert(__builtin_offsetof(UnkAutsniperAttack_l3d5aac, target) == 0x7c, "layout");

// Hands the owner's navigation, if its AI is a CAutsniperAIComponent, an empty request.
// CLEANUP(steering): fixed-store: the parameter block built inline, its zeroed runs written as wide stores
static inline void TellNavigation_l3d5aac(UnkAutsniperOwner_l3d5aac* owner) {
    ReflectedObject* ai = owner ? owner->ai : nullptr;
    ReflectedObject* autsniper = ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_71003da2e0()) ? ai : nullptr;
    UnkNavigation* navigation = autsniper ? fn_71010fccf8(reinterpret_cast<UnkAIComponent*>(autsniper)) : nullptr;
    if (navigation) {
        UnkParams params;
        params.field_0x1c = 0;
        __builtin_memset(params.field_0x20, 0, 16);
        params.field_0x30 = 0;
        params.vtable = g_unk_7101a25b10 + 2;
        __builtin_memset(params.field_0x8, 0, 13);
        params.field_0x39 = 0;
        params.field_0x3b = 0;
        params.field_0x3d = 0;
        params.field_0x34 = 5;
        fn_71006f4b0c(navigation, &params, 1);
    }
}

static inline void StopAimSound_l3d5aac(UnkAutsniperAttack_l3d5aac* attack) {
    base::snd::SoundHandle h = fn_7100d7c590(reinterpret_cast<UnkEntityWithSound*>(attack->owner), &g_unk_71726bf838);
    if (h.Get())
        fn_7100d7c510(reinterpret_cast<UnkShipRechargeEntity_b49a4*>(attack->owner), &h, 0.0f, 0.0f);
}

static inline void SendAim_l3d5aac(UnkAutsniperAttack_l3d5aac* attack, base::math::Vector3 aim, u32 release) {
    fn_71003d5450(reinterpret_cast<UnkSelf_71003d5a14*>(attack), reinterpret_cast<const UnkVec3_71003d5a14*>(&aim),
                  release);
}

// CLEANUP(steering): fixed-store: the parameter block built inline, its zeroed runs written as wide stores
void fn_71003d5aac(UnkAutsniperShootAttack_ovb0122* self, u32 mode) {
    UnkAutsniperAttack_l3d5aac* attack = reinterpret_cast<UnkAutsniperAttack_l3d5aac*>(self);
    u32 previous = attack->mode;
    if (previous == mode)
        return;
    attack->mode = mode;
    switch (mode) {
    case 0:
        if (previous == 2)
            fn_710117abfc(attack->owner->anim, 0, g_unk_71726bf850, 0xf4061ff25a2163d6);
        else
            SendAim_l3d5aac(attack, attack->target, 0);
        break;
    case 2:
        fn_710117abfc(attack->owner->anim, 1, g_unk_71726bf838.anim, 0xf4061ff25a2163d6);
        StopAimSound_l3d5aac(attack);
        break;
    case 1:
        TellNavigation_l3d5aac(attack->owner);
        StopAimSound_l3d5aac(attack);
        break;
    }
}
