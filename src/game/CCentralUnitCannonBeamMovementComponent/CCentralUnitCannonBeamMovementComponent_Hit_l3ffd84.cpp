// CCentralUnitCannonBeamMovementComponent's unit: the beam's hit. Unless the other is null or the one held at
// +0x230, records the hit, sets the beam's damage, applies it and runs the base hit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CProjectileMovement.h"
#include "game/CWeaponMovement.h"
#include "game/UnkWeaponHitRecord.h"
#include "types.h"

struct UnkCannonBeamMovement_l3ffe6c;
struct UnkCannonDamageRequest_l3ffe6c;

void CCentralUnitCannonBeamMovementComponent_SetBeamDamage(UnkCannonBeamMovement_l3ffe6c* self, UnkCannonDamageRequest_l3ffe6c* request);

struct UnkCannonHitInfo_l3ffd84 {
    u8 pad_0x0[0x14];
    f32 field_0x14;
    f32 field_0x18;
    f32 field_0x1c;
    f32 field_0x20;
    f32 field_0x24;
    f32 field_0x28;
    f32 field_0x2c;
    f32 field_0x30;
    f32 field_0x34;
};

struct UnkCannonHeld_l3ffd84 {
    u8 pad_0x0[0x10];
    void* other;  // 0x10
};

struct UnkCannonBeamMovement_l3ffd84 {
    u8 pad_0x0[0x230];
    UnkCannonHeld_l3ffd84* held;  // 0x230
    u8 pad_0x238[0x110];
    u8 request[0x68];                // 0x348
    UnkWeaponHitRecord hit;          // 0x3b0
};
static_assert(__builtin_offsetof(UnkCannonBeamMovement_l3ffd84, request) == 0x348, "layout");
static_assert(__builtin_offsetof(UnkCannonBeamMovement_l3ffd84, hit) == 0x3b0, "layout");

bool fn_71003ffd84(UnkCannonBeamMovement_l3ffd84* self, void* other, void* a2, void* a3,
                   UnkCannonHitInfo_l3ffd84* info, void* a5) {
    if (!other)
        return false;
    UnkCannonHeld_l3ffd84* held = self->held;
    if ((held ? held->other : nullptr) == other)
        return false;
    f32 v0 = info->field_0x14;
    f32 v1 = info->field_0x18;
    f32 v2 = info->field_0x1c;
    f32 v3 = info->field_0x20;
    f32 v4 = info->field_0x24;
    f32 v5 = info->field_0x28;
    f32 v6 = info->field_0x2c;
    f32 v7 = info->field_0x30;
    f32 v8 = info->field_0x34;
    self->hit.id = -1;
    self->hit.pos_x = v0;
    self->hit.pos_y = v1;
    self->hit.pos_z = v2;
    self->hit.dir_x = v3;
    self->hit.dir_y = v4;
    self->hit.dir_z = v5;
    self->hit.field_0x1c = v6;
    self->hit.field_0x20 = v7;
    self->hit.field_0x24 = v8;
    self->hit.extra = 0.0f;
    self->hit.kind = 0x238;
    CCentralUnitCannonBeamMovementComponent_SetBeamDamage(reinterpret_cast<UnkCannonBeamMovement_l3ffe6c*>(self),
                                                          reinterpret_cast<UnkCannonDamageRequest_l3ffe6c*>(self->request));
    fn_7100ac82c0(reinterpret_cast<UnkSplash_b59a4*>(self), other);
    return fn_7100ac4ec0(reinterpret_cast<UnkObj*>(self), other, a2, a3, info, a5);
}
