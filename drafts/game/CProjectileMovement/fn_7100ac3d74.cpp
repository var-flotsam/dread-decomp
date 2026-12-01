#include "types.h"

struct UnkNailongThornMovement;

struct Unk3_7100ac3d74 {
    f32 x;
    f32 y;
    f32 z;
};

struct UnkSteerTarget_7100ac3d74 {
    u8 pad_0x0[0x44];
    f32 field_0x44;  // 0x44
    u8 pad_0x48[0xc];
    f32 field_0x54;  // 0x54
    u8 pad_0x58[0xc];
    f32 field_0x64;  // 0x64
    u8 pad_0x68[0x198];
    void* field_0x200;  // 0x200
};

struct UnkSteerHandle_7100ac3d74 {
    u8 pad_0x0[0x10];
    UnkSteerTarget_7100ac3d74* field_0x10;  // 0x10
};

struct UnkSteerMovement_7100ac3d74 {
    u8 pad_0x0[0x40];
    f32 field_0x40;  // 0x40
    f32 field_0x44;  // 0x44
    u8 pad_0x48[0x1e8];
    UnkSteerHandle_7100ac3d74* field_0x230;  // 0x230
    f32 field_0x238;  // 0x238
    f32 field_0x23c;  // 0x23c
    u8 pad_0x240[0x284];
    Unk3_7100ac3d74 field_0x4c4;  // 0x4c4
};

// The speed when it points the way the direction does, else zero.
static inline f32 SpeedAlongDirection(f32 speed, f32 direction) {
    return ((speed > 0.0f && direction > 0.0f) || (speed < 0.0f && direction < 0.0f)) ? speed : 0.0f;
}

void fn_7100ac3d74(UnkNailongThornMovement* movement, f32 dt) {
    UnkSteerMovement_7100ac3d74* self = reinterpret_cast<UnkSteerMovement_7100ac3d74*>(movement);
    UnkSteerHandle_7100ac3d74* handle = self->field_0x230;
    UnkSteerTarget_7100ac3d74* target = handle ? handle->field_0x10 : nullptr;
    if (target && dt > 0.0f && target->field_0x200) {
        Unk3_7100ac3d74 prev = self->field_0x4c4;
        Unk3_7100ac3d74 pos = {target->field_0x44, target->field_0x54, target->field_0x64};
        self->field_0x4c4 = pos;
        Unk3_7100ac3d74 vel = {(self->field_0x4c4.x - prev.x) / dt, (self->field_0x4c4.y - prev.y) / dt,
                                   (self->field_0x4c4.z - prev.z) / dt};

        f32 ax = SpeedAlongDirection(vel.x, self->field_0x40);
        f32 ay = SpeedAlongDirection(vel.y, self->field_0x44);

        if (self->field_0x40 >= 1.0f) {
            if (self->field_0x238 < ax)
                self->field_0x238 = ax;
        } else if (self->field_0x40 <= -1.0f) {
            if (self->field_0x238 > ax)
                self->field_0x238 = ax;
        } else if (self->field_0x44 >= 1.0f) {
            if (self->field_0x23c < ay)
                self->field_0x23c = ay;
        } else if (self->field_0x44 <= -1.0f) {
            if (self->field_0x23c > ay)
                self->field_0x23c = ay;
        }
    }
}
