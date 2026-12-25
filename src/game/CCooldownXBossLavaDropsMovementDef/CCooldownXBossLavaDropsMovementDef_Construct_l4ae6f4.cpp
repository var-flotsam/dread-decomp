// CCooldownXBossLavaDropsMovementDef's unit (tools/tu_map.py unit 741): the constructor of the lava drops
// attack definition (its fields as CCooldownXBossLavaDropsMovementDef_Dtor_ovb0072.cpp has them): the attack
// definition's base, the vtable, the tuning values, the initial state and the empty list of patterns.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CCharClassCooldownXBossAttack.h"
#include "game/CCooldownXBossLavaDropsMovementDef.h"
#include "types.h"

#include <new>

extern char g_unk_7101a3e0b8[];

struct UnkLavaDropsState_l4ae6f4 {
    void** vtable = g_unk_7101a3e090 + 2;
    u8 pad_0x8[0x10];
    base::global::CRntVector<void*> entries;  // 0x18

    UnkLavaDropsState_l4ae6f4() : entries(15) {}
};

struct UnkLavaDropsAttackDef_l4ae6f4 {
    char* vtable;
    u8 pad_0x8[0xf8];
    f32 fTimeInit;                              // 0x100
    f32 fTimeBetweenShots;                      // 0x104
    f32 fTimeLocked;                            // 0x108
    f32 fShotPreparationTime;                   // 0x10c
    f32 fShotTime;                              // 0x110
    f32 fDamageRadius;                          // 0x114
    f32 fAimSpeed;                              // 0x118
    f32 fAimMinSpeed;                           // 0x11c
    f32 fAimMaxSpeed;                           // 0x120
    f32 fAimMaxSpeedMaxDistance;                // 0x124
    UnkLavaDropsState_l4ae6f4 tInitialState;    // 0x128
    base::global::CRntVector<void*> tPatterns;  // 0x168
};
static_assert(__builtin_offsetof(UnkLavaDropsAttackDef_l4ae6f4, tPatterns) == 0x168, "layout");

void fn_71004ae6f4(UnkLavaDropsAttackDef_l4ae6f4* self) {
    fn_71004a09b4(reinterpret_cast<UnkCooldownXBossAttackDef*>(self));
    self->vtable = g_unk_7101a3e0b8 + 0x10;
    self->fTimeInit = 0.3f;
    self->fTimeBetweenShots = 0.3f;
    self->fTimeLocked = 0.1f;
    self->fShotPreparationTime = 1.5f;
    self->fShotTime = 0.2f;
    self->fDamageRadius = 100.0f;
    self->fAimSpeed = 5.0f;
    self->fAimMinSpeed = 200.0f;
    self->fAimMaxSpeed = 500.0f;
    self->fAimMaxSpeedMaxDistance = 700.0f;
    new (&self->tInitialState) UnkLavaDropsState_l4ae6f4;
    new (&self->tPatterns) base::global::CRntVector<void*>(15);
}
