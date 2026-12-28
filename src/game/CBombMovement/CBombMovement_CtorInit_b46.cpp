// CBombMovement unit (tools/tu_map.py unit 1610): the constructor of CBombMovement_ctor.cpp
// (fn_7100aa9ee4) followed by the post-construction virtual call (slot 3).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CFilePathStrId.h"
#include "game/CBombMovement.h"
#include "game/CWeaponMovement.h"
#include "types.h"

struct WeakHandle;

using base::global::CFilePathStrId;

struct UnkBombMovement_b46a3 {
    void** vtable;
    u8 unk_0x8[0x478];
    CFilePathStrId sCollisionFX;
    bool field_0x488;
    f32 explosion_radius;  // 0x48c
    f32 explosion_radius_player;
    f32 time_laid;
    f32 explosion_time;
    f32 spin;
    WeakHandle* rotating_floor;
    f32 rotating_floor_angle;
    WeakHandle* sucked_by;  // 0x4b0

    void vf_0x18() { reinterpret_cast<void (*)(UnkBombMovement_b46a3*)>(vtable[3])(this); }
};

struct UnkComponent_0x5b8;  // src/game/CProjectileMovement/fn_7100ac2c5c.cpp

void fn_7100aac26c(UnkBombMovement_b46a3* self) {
    CWeaponMovement_Construct(reinterpret_cast<UnkComponent_0x5b8*>(self));
    self->vtable = &g_unk_7101a94c90[2];
    new (&self->sCollisionFX) CFilePathStrId("", true);
    self->field_0x488 = false;
    self->sucked_by = nullptr;
    self->explosion_radius = 0.0f;
    self->explosion_radius_player = 0.0f;
    self->time_laid = 0.0f;
    self->explosion_time = 0.0f;
    self->spin = 0.0f;
    self->rotating_floor = nullptr;
    self->rotating_floor_angle = 0.0f;
    self->vf_0x18();
}
