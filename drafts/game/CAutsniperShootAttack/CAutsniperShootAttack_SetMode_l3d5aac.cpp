// CAutsniperShootAttack's unit (tools/tu_map.py unit 576): switches the aiming mode (+0x54). Mode 2 locks the
// shot (animation key set, aim sound stopped), mode 1 tells the navigation and stops the aim sound, mode 0
// clears the key or aims at the target. Names and layouts are placeholders.
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "base/reflection/UnkReflCast.h"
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
struct UnkSelf_71003d5a14;
struct UnkVec3_71003d5a14;

// The aim sound's id (+0x0) and the shot's animation id (+0x18).
struct UnkAutsniperIds_ovb0122 {
    u8 sound[0x18];
    u8 anim[0x8];
};
extern UnkAutsniperIds_ovb0122 g_unk_71726bf838 __attribute__((visibility("hidden")));

struct UnkAutsniperVec3_ovb0122 {
    u32 x, y, z;
};

struct UnkAutsniperMovement_ovb0122 {
    u8 pad_0x0[0x971];
    u8 field_0x971;
    u8 pad_0x972[0x9a];
    u8 field_0xa0c;
};
static_assert(__builtin_offsetof(UnkAutsniperMovement_ovb0122, field_0xa0c) == 0xa0c, "layout");

struct UnkAutsniperOwner_ovb0122 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x178];
    ReflectedObject* movement;  // 0x1f0, a CEnemyMovement
    u8 pad_0x1f8[0x20];
    UnkAutsniperMovement_ovb0122* field_0x218;
    void* anim;  // 0x220
    u8 pad_0x228[0x18];
    ReflectedObject* ai;  // 0x240, a CAutsniperAIComponent
};
static_assert(__builtin_offsetof(UnkAutsniperOwner_ovb0122, ai) == 0x240, "layout");

struct UnkAutsniperParams_ovb0122 {
    u8 pad_0x0[0xfc];
    f32 field_0xfc;
    u8 pad_0x100[0x24];
    f32 wait_time;    // 0x124
    f32 field_0x128;  // 0x128
};

struct UnkAutsniperShootAttack_ovb0122 {
    void** vtable;
    UnkAutsniperOwner_ovb0122* owner;  // 0x8
    u8 pad_0x10[0x18];
    UnkAutsniperParams_ovb0122* params;  // 0x28
    u8 pad_0x30[0x20];
    u32 state;  // 0x50
    u32 mode;   // 0x54
    u8 field_0x58[0xc];
    f32 position[3];  // 0x64
    u8 pad_0x70[0xc];
    UnkAutsniperVec3_ovb0122 target;  // 0x7c
    u8 pad_0x88[0x1c];
    f32 wait_timer;    // 0xa4
    f32 active_timer;  // 0xa8
    u8 pad_0xac[0x20];
    bool active;  // 0xcc
};
static_assert(__builtin_offsetof(UnkAutsniperShootAttack_ovb0122, active) == 0xcc, "layout");

static inline base::snd::SoundHandle AimSound_l3d5aac(UnkAutsniperShootAttack_ovb0122* self) {
    return fn_7100d7c590(reinterpret_cast<UnkEntityWithSound*>(self->owner), &g_unk_71726bf838);
}

// Hands the owner's navigation, if its AI is a CAutsniperAIComponent, an empty request.
static inline void TellNavigation_l3d5aac(UnkAutsniperOwner_ovb0122* owner) {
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

void fn_71003d5aac(UnkAutsniperShootAttack_ovb0122* self, u32 mode) {
    u32 previous = self->mode;
    if (previous == mode)
        return;
    self->mode = mode;
    switch (mode) {
    case 0:
        UnkAutsniperVec3_ovb0122 v;
        if (previous == 2) {
            fn_710117abfc(self->owner->anim, 0, g_unk_71726bf850, 0xf4061ff25a2163d6);
        } else {
            v.x = self->target.x;
            v.y = self->target.y;
            v.z = self->target.z;
            fn_71003d5450(reinterpret_cast<UnkSelf_71003d5a14*>(self),
                          reinterpret_cast<const UnkVec3_71003d5a14*>(&v), 0);
        }
        break;
    case 1: {
        TellNavigation_l3d5aac(self->owner);
        base::snd::SoundHandle h = AimSound_l3d5aac(self);
        if (h.ref && h.serial != -1 && h.ref->serial == h.serial && h.ref->object)
            fn_7100d7c510(reinterpret_cast<UnkShipRechargeEntity_b49a4*>(self->owner), &h, 0.0f, 0.0f);
        break;
    }
    case 2: {
        fn_710117abfc(self->owner->anim, 1, g_unk_71726bf838.anim, 0xf4061ff25a2163d6);
        base::snd::SoundHandle h = AimSound_l3d5aac(self);
        if (h.ref && h.serial != -1 && h.ref->serial == h.serial && h.ref->object)
            fn_7100d7c510(reinterpret_cast<UnkShipRechargeEntity_b49a4*>(self->owner), &h, 0.0f, 0.0f);
        break;
    }
    }
}
