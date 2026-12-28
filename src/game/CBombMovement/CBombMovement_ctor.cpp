// CBombMovement's constructor: the projectile movement's base constructor (fn_7100ac7224, as in
// src/game/CProjectileMovement/fn_7100ac2c5c.cpp), the vtable, a file path id built from "" and
// cleared fields.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CFilePathStrId.h"
#include "game/CBombMovement.h"
#include "game/CWeaponMovement.h"
#include "types.h"

using base::global::CFilePathStrId;

struct UnkBombMovement {
    void** vtable;
    u8 unk_0x8[0x478];
    CFilePathStrId sCollisionFX;
    bool field_0x488;
    u32 field_0x48c[8];
    u64 field_0x4b0;
};

struct UnkComponent_0x5b8;  // src/game/CProjectileMovement/fn_7100ac2c5c.cpp

void CBombMovement_Construct(UnkBombMovement* self) {
    CWeaponMovement_Construct(reinterpret_cast<UnkComponent_0x5b8*>(self));
    self->vtable = &g_unk_7101a94c90[2];
    new (&self->sCollisionFX) CFilePathStrId("", true);
    self->field_0x488 = false;
    self->field_0x4b0 = 0;
    __builtin_memset(self->field_0x48c, 0, sizeof(self->field_0x48c));
}
