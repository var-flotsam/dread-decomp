// CMovementComponent unit: snapshots previous state, damps the velocity and tracks how long the flag is on or off.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkMoveVec3_l0d1b60 {
    f32 x, y, z;
};

struct UnkMoveParams_l0d1b60 {
    u8 pad_0x0[0x5c];
    f32 damping;  // 0x5c
};

struct UnkMoveComp_l0d1b60;

struct UnkMoveVtbl_l0d1b60 {
    u8 pad_0x0[0x260];
    void (*vf_0x260)(UnkMoveComp_l0d1b60* self);
};

struct UnkMoveComp_l0d1b60 {
    UnkMoveVtbl_l0d1b60* vtable;  // 0x0
    u8 pad_0x8[0x38];
    UnkMoveVec3_l0d1b60 posA;      // 0x40
    UnkMoveVec3_l0d1b60 prevPosA;  // 0x4c
    UnkMoveVec3_l0d1b60 posB;      // 0x58
    UnkMoveVec3_l0d1b60 prevPosB;  // 0x64
    u8 pad_0x70[0xc];
    f32 cur;   // 0x7c
    f32 prev;  // 0x80
    u8 pad_0x84[0x75];
    u8 flag;      // 0xf9
    u8 prevFlag;  // 0xfa
    u8 pad_0xfb[0xdd];
    UnkMoveVec3_l0d1b60 vel;  // 0x1d8
    u8 pad_0x1e4[0x14];
    UnkMoveParams_l0d1b60* params;  // 0x1f8
    f32 timeOn;                     // 0x200
    f32 timeOff;                    // 0x204
};

void fn_71010d1b60(UnkMoveComp_l0d1b60* self, f32 dt) {
    self->prevPosA = self->posA;
    self->prevPosB = self->posB;
    self->prev = self->cur;
    self->prevFlag = self->flag;
    if (self->params->damping > 1.1920929e-07f) {
        f32 vx = self->vel.x;
        f32 vy = self->vel.y;
        f32 vz = self->vel.z;
        if (vx * vx + vy * vy + vz * vz > 1.1920929e-07f) {
            f32 k = self->params->damping * dt;
            k = !(k >= 1.0f) ? k : 1.0f;
            self->vel.x = vx - k * vx;
            self->vel.y = vy - k * vy;
            self->vel.z = vz - k * vz;
            if (self->prevFlag != 1 && self->vel.y > 0.001f) {
                self->flag = 1;
                self->vtable->vf_0x260(self);
            }
        }
    }
    if (self->flag) {
        self->timeOn += dt;
        self->timeOff = 0.0f;
    } else {
        self->timeOn = 0.0f;
        self->timeOff += dt;
    }
}
