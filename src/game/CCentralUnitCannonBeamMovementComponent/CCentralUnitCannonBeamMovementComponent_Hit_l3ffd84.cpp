// CCentralUnitCannonBeamMovementComponent's unit: the beam's hit. Unless the other is null or the one held at
// +0x230, records the hit, sets the beam's damage, applies it and runs the base hit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CProjectileMovement.h"
#include "game/CWeaponMovement.h"
#include "types.h"

struct UnkCannonBeamMovement_l3ffe6c;
struct UnkCannonDamageRequest_l3ffe6c;

void CCentralUnitCannonBeamMovementComponent_SetBeamDamage(UnkCannonBeamMovement_l3ffe6c* self, UnkCannonDamageRequest_l3ffe6c* request);

struct UnkCannonHitInfo_l3ffd84 {
    u8 pad_0x0[0x14];
    u32 field_0x14;
    u32 field_0x18;
    u32 field_0x1c;
    u32 field_0x20;
    u32 field_0x24;
    u32 field_0x28;
    u32 field_0x2c;
    u32 field_0x30;
    u32 field_0x34;
};

struct UnkCannonHitRecord_l3ffd84 {
    s32 id;
    u32 value_0;
    u32 value_1;
    u32 value_2;
    u32 value_3;
    u32 value_4;
    u32 value_5;
    u32 value_6;
    u32 value_7;
    u32 value_8;
    u32 extra;
    u32 kind;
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
    UnkCannonHitRecord_l3ffd84 hit;  // 0x3b0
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
    u32 v0 = info->field_0x14;
    u32 v1 = info->field_0x18;
    u32 v2 = info->field_0x1c;
    u32 v3 = info->field_0x20;
    u32 v4 = info->field_0x24;
    u32 v5 = info->field_0x28;
    u32 v6 = info->field_0x2c;
    u32 v7 = info->field_0x30;
    u32 v8 = info->field_0x34;
    self->hit.id = -1;
    self->hit.value_0 = v0;
    self->hit.value_1 = v1;
    self->hit.value_2 = v2;
    self->hit.value_3 = v3;
    self->hit.value_4 = v4;
    self->hit.value_5 = v5;
    self->hit.value_6 = v6;
    self->hit.value_7 = v7;
    self->hit.value_8 = v8;
    self->hit.extra = 0;
    self->hit.kind = 0x238;
    CCentralUnitCannonBeamMovementComponent_SetBeamDamage(reinterpret_cast<UnkCannonBeamMovement_l3ffe6c*>(self),
                                                          reinterpret_cast<UnkCannonDamageRequest_l3ffe6c*>(self->request));
    fn_7100ac82c0(reinterpret_cast<UnkSplash_b59a4*>(self), other);
    return fn_7100ac4ec0(reinterpret_cast<UnkObj*>(self), other, a2, a3, info, a5);
}
