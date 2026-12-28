// CMovementComponent unit: snapshots the previous state, damps a velocity and times how long the flag has
// been set or clear.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVectorOps.h"
#include "game/CMovementComponent.h"
#include "types.h"

using base::math::CVector3D;

inline CVector3D UnkScaled_l0d1b60(f32 s, const CVector3D& v) {
    return CVector3D{s * v.x, s * v.y, s * v.z};
}

struct UnkMoveParams_l0d1b60 {
    u8 pad_0x0[0x5c];
    f32 damping;  // 0x5c
};

struct UnkMoveComp_l0d1b60;

struct UnkMoveVtbl_l0d1b60 {
    u8 pad_0x0[0x260];
    void (*on_pending)(UnkMoveComp_l0d1b60* self);  // 0x260
};

struct UnkMoveComp_l0d1b60 {
    UnkMoveVtbl_l0d1b60* vtable;  // 0x0
    u8 pad_0x8[0x38];
    CVector3D position;           // 0x40
    CVector3D previous_position;  // 0x4c
    CVector3D field_0x58;         // 0x58
    CVector3D field_0x64;         // 0x64
    u8 pad_0x70[0xc];
    f32 field_0x7c;  // 0x7c
    f32 field_0x80;  // 0x80
    u8 pad_0x84[0x75];
    u8 flag;           // 0xf9
    u8 previous_flag;  // 0xfa
    u8 pad_0xfb[0xdd];
    CVector3D velocity;  // 0x1d8
    u8 pad_0x1e4[0x14];
    UnkMoveParams_l0d1b60* params;  // 0x1f8
    f32 time_on;                    // 0x200
    f32 time_off;                   // 0x204
};

void fn_71010d1b60(UnkSteeringMovement_ovb0023* movement, f32 dt) {
    UnkMoveComp_l0d1b60* self = reinterpret_cast<UnkMoveComp_l0d1b60*>(movement);
    self->previous_position = self->position;
    self->field_0x64 = self->field_0x58;
    self->field_0x80 = self->field_0x7c;
    self->previous_flag = self->flag;
    if (self->params->damping > 1.1920929e-07f) {
        if (base::math::LengthSq(self->velocity) > 1.1920929e-07f) {
            f32 k = self->params->damping * dt;
            k = !(k >= 1.0f) ? k : 1.0f;
            self->velocity = self->velocity - UnkScaled_l0d1b60(k, self->velocity);
            if (self->flag != 1 && self->velocity.y > 0.001f) {
                self->flag = 1;
                self->vtable->on_pending(self);
            }
        }
    }
    if (self->flag) {
        self->time_on += dt;
        self->time_off = 0.0f;
    } else {
        self->time_on = 0.0f;
        self->time_off += dt;
    }
}
