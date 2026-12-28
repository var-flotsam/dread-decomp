// CKraidBouncingCreaturesMovementComponent's unit (tools/tu_map.py): the update. After the base update
// (fn_7100ac3a78), while the creature is moving (+0x5dc or the stage at +0x5e0 set) it turns the owner's z angle
// by its speed (+0x4b8) times the definition's rate, then tints the actor's slots: the stage and the phase at
// +0x5ec pick the colour, which fades in with +0x5dc and ends at white.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include "base/math/CVector.h"
#include "game/CProjectileMovement.h"
#include "game/UnkTU127.h"
#include "game/UnkTU53.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Vector3;

struct UnkKraidSlotsOwner_l605398 {
    u8 pad_0x0[0x50];
    UnkModel* slots;  // 0x50
};

struct UnkKraidOwner_l605398 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x228 - 0x94];
    UnkKraidSlotsOwner_l605398* field_0x228;
    u8 pad_0x230[0x3c0 - 0x230];
    bool field_0x3c0;
};
static_assert(__builtin_offsetof(UnkKraidOwner_l605398, field_0x3c0) == 0x3c0, "layout");

struct UnkKraidDef_l605398 {
    u8 pad_0x0[0x134];
    f32 turn_rate;  // 0x134
};

struct UnkKraidBouncing_l605398 {
    u8 pad_0x0[0x30];
    UnkKraidOwner_l605398* owner;  // 0x30
    u8 pad_0x38[0x4b8 - 0x38];
    f32 velocity_x;
    f32 velocity_y;
    f32 velocity_z;
    u8 pad_0x4c4[0x5d0 - 0x4c4];
    UnkKraidDef_l605398* def;  // 0x5d0
    f32 field_0x5d8;
    f32 fade;     // 0x5dc
    s32 stage;    // 0x5e0
    u8 pad_0x5e4[0x5ec - 0x5e4];
    f32 phase;    // 0x5ec
    u8 pad_0x5f0[0x4];
    f32 field_0x5f4;
    f32 field_0x5f8;
};
static_assert(__builtin_offsetof(UnkKraidBouncing_l605398, fade) == 0x5dc, "layout");

static inline bool IsNear_l605398(f32 a, f32 b) {
    return a - 0.001f <= b && a + 0.001f >= b;
}

static inline void Tint_l605398(UnkModel* model, const CVector3D& colour) {
    fn_71001435f0(model, reinterpret_cast<const Vector3*>(&colour));
}

static inline f32 Share_l605398(f32 speed) {
    return (speed <= 0.0f ? 0.0f : !(speed >= 1500.0f) ? speed : 1500.0f) / 1500.0f;
}

// CLEANUP(steering): goto: leaves for the white tint past the colours, which keeps each colour in a stack slot of its own
void fn_7100605398(UnkKraidBouncing_l605398* self, f32 dt) {
    fn_7100ac3a78(reinterpret_cast<UnkNailongThornMovement*>(self), dt);
    if (self->fade != 0.0f || self->stage != 0) {
        Vector3 angle = self->owner->xform.GetAngle();
        f32 speed = sqrtf(self->velocity_x * self->velocity_x + self->velocity_y * self->velocity_y +
                          self->velocity_z * self->velocity_z);
        f32 share = Share_l605398(speed);
        if (self->velocity_x < 0.0f)
            angle.z += dt * 6.2831855f * share * self->def->turn_rate;
        else
            angle.z -= dt * 6.2831855f * share * self->def->turn_rate;
        UnkKraidOwner_l605398* owner = self->owner;
        owner->xform.SetAngle(angle);
        owner->field_0x3c0 = true;
    }
    UnkKraidSlotsOwner_l605398* holder = self->owner->field_0x228;
    if (!holder)
        return;
    UnkModel* slots = holder->slots;
    if (!slots)
        return;
    CVector3D colour;
    const bool near_one = IsNear_l605398(self->phase, 1.0f);
    if ((near_one && self->stage > 1) || (!near_one && self->stage > 0)) {
        if (self->fade < 1.0f) {
            self->fade += dt * 6.0f;
            if (self->fade >= 1.0f)
                self->fade = 1.0f;
        }
    }
    // A block, or an early return, lets the compiler give the six colours one stack slot; the original keeps them apart.
    if (!(self->fade < 1.0f))
        goto white;
    CVector3D c1, c2, c3, d0, d1, d2;
    if (near_one) {
        if (self->stage == 0) {
            colour.x = 1.0f;
            colour.y = 0.6f;
            colour.z = 1.0f;
            Tint_l605398(slots, colour);
        } else if (self->stage == 2) {
            c2.x = 0.5f;
            c2.y = 1.0f;
            c2.z = 1.0f;
            Tint_l605398(slots, c2);
        } else if (self->stage == 1) {
            self->velocity_x = self->field_0x5f4;
            self->velocity_y = self->field_0x5d8 > 0.0f ? self->field_0x5d8 : -self->field_0x5f8;
            c1.x = 1.0f;
            c1.y = 0.4f;
            c1.z = 1.0f;
            Tint_l605398(slots, c1);
        } else {
            c3.x = fn_7100076020(self->fade, "s") * 0.5f + 0.5f;
            c3.y = 1.0f;
            c3.z = 1.0f;
            Tint_l605398(slots, c3);
        }
    } else {
        if (self->stage == 0) {
            d0.x = 1.0f;
            d0.y = 0.4f;
            d0.z = 1.0f;
            Tint_l605398(slots, d0);
        } else if (self->stage == 1) {
            d1.x = 0.5f;
            d1.y = 1.0f;
            d1.z = 1.0f;
            Tint_l605398(slots, d1);
        } else {
            d2.x = fn_7100076020(self->fade, "s") * 0.5f + 0.5f;
            d2.y = 1.0f;
            d2.z = 1.0f;
            Tint_l605398(slots, d2);
        }
    }
    ++self->stage;
    return;
white:
    colour.x = 1.0f;
    colour.y = 1.0f;
    colour.z = 1.0f;
    Tint_l605398(slots, colour);
}
