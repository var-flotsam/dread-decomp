// CProjectileMovement's unit: how fast the shooter moved since the last call (its position kept at +0x4c4); the
// speed along the axis the movement points down is kept at +0x238 or +0x23c when it is the largest so far.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkNailongThornMovement;

struct UnkSteerTarget_7100ac3d74 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x200 - 0x94];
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
    base::math::Vector3 field_0x4c4;  // 0x4c4
};

// The speed when it points the way the direction does, else zero.
static inline f32 SpeedAlongDirection(f32 speed, f32 direction) {
    return ((speed > 0.0f && direction > 0.0f) || (speed < 0.0f && direction < 0.0f)) ? speed : 0.0f;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100ac3d74(UnkNailongThornMovement* movement, f32 dt) {
    UnkSteerMovement_7100ac3d74* self = reinterpret_cast<UnkSteerMovement_7100ac3d74*>(movement);
    UnkSteerHandle_7100ac3d74* handle = self->field_0x230;
    if (!handle)
        return;
    const UnkSteerTarget_7100ac3d74* target = handle->field_0x10;
    if (!target)
        return;
    const base::math::Vector3 last = self->field_0x4c4;
    if (dt > 0.0f && target->field_0x200) {
        const base::math::Vector3 pos = target->xform.GetTranslation();
        self->field_0x4c4 = pos;
        const base::math::Vector3 moved(self->field_0x4c4.x - last.x, self->field_0x4c4.y - last.y,
                                        self->field_0x4c4.z - last.z);
        const f32 vx = moved.x / dt;
        const f32 vy = moved.y / dt;

        f32 ax = SpeedAlongDirection(vx, self->field_0x40);
        f32 ay = SpeedAlongDirection(vy, self->field_0x44);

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
