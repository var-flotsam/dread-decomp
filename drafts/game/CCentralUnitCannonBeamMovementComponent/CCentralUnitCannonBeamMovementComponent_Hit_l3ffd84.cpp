// CCentralUnitCannonBeamMovementComponent's unit: the beam's hit. Unless the other is null or the one held at
// +0x230, records the hit, sets the beam's damage, applies it and runs the base hit. Names and layouts are placeholders.
#include "game/CProjectileMovement.h"
#include "game/CWeaponMovement.h"
#include "types.h"

struct UnkCannonBeamMovement_l3ffe6c;
struct UnkCannonDamageRequest_l3ffe6c;

void CCentralUnitCannonBeamMovementComponent_SetBeamDamage(UnkCannonBeamMovement_l3ffe6c* self, UnkCannonDamageRequest_l3ffe6c* request);

// Where and how the hit landed: nine floats.
struct UnkCannonHitPoint_l3ffd84 {
    f32 values[9];
};

struct UnkCannonHitRecord_l3ffd84 {
    s32 id;
    UnkCannonHitPoint_l3ffd84 point;  // 0x4
    u32 extra;                        // 0x28
    u32 kind;                         // 0x2c
};

struct UnkCannonHit_l3ffd84 {
    u8 pad_0x0[0x14];
    UnkCannonHitPoint_l3ffd84 point;  // 0x14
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

bool fn_71003ffd84(UnkCannonBeamMovement_l3ffd84* self, void* other, void* a2, void* a3, UnkCannonHit_l3ffd84* hit,
                   void* a5) {
    if (!other)
        return false;
    UnkCannonHeld_l3ffd84* held = self->held;
    if ((held ? held->other : nullptr) == other)
        return false;
    self->hit.point = hit->point;
    self->hit.id = -1;
    self->hit.extra = 0;
    self->hit.kind = 0x238;
    CCentralUnitCannonBeamMovementComponent_SetBeamDamage(reinterpret_cast<UnkCannonBeamMovement_l3ffe6c*>(self),
                                                          reinterpret_cast<UnkCannonDamageRequest_l3ffe6c*>(self->request));
    fn_7100ac82c0(reinterpret_cast<UnkSplash_b59a4*>(self), other);
    return fn_7100ac4ec0(reinterpret_cast<UnkObj*>(self), other, a2, a3, hit, a5);
}
