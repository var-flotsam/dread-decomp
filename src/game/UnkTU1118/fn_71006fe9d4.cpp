// Unit 1118 (no class hint): an AI state starts moving along a direction: its speed ratio against the
// owner's movement (+0x1f0), a velocity scaled from the direction, then a reset of its tracked indices
// and path, and the hand-over of its ready object (fn_71006fc7c4).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "game/CMovementComponent.h"
#include "game/navmesh/SNavMeshPath.h"
#include "types.h"
#include "game/UnkTU1118.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkReadyObject_l6fe894.h"

using base::math::Vector3;

struct UnkMovement_l6fe9d4 {
    u8 pad_0x0[0x118];
    f32 field_0x118;
};

struct UnkAI_l6fe9d4 {
    u8 pad_0x0[0x1794];
    bool field_0x1794;
    u8 pad_0x1795[3];
    f32 field_0x1798;
};

struct UnkOwner_l6fe9d4 {
    u8 pad_0x0[0x1f0];
    UnkMovement_l6fe9d4* movement;  // 0x1f0
    u8 pad_0x1f8[0x48];
    UnkAI_l6fe9d4* ai;  // 0x240
};

struct UnkSettings_l6fe9d4 {
    u8 pad_0x0[0x68];
    f32 speed;  // 0x68
    f32 factor;  // 0x6c
};

struct UnkAIState_l6fe9d4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();

    u8 pad_0x8[0x28];
    UnkOwner_l6fe9d4* owner;  // 0x30
    u8 pad_0x38[0x30];
    UnkSettings_l6fe9d4* settings;  // 0x68
    u8 pad_0x70[0x3c];
    s32 current;  // 0xac
    s32 previous;  // 0xb0
    s32 field_0xb4;
    u8 pad_0xb8[0x40];
    f32 speed_ratio;  // 0xf8
    u8 pad_0xfc[0x3c];
    UnkReadyObject_l6fe894* ready;  // 0x138
    bool has_ready;  // 0x140
    u8 pad_0x141[0x13];
    f32 speed;       // 0x154
    bool has_speed;  // 0x158
    u8 pad_0x159[0x44];
    bool field_0x19d;
    bool field_0x19e;
    u8 pad_0x19f[0x69];
    u8 path[8];  // 0x208
    u8 pad_0x210[0x12a80];
    Vector3 velocity;  // 0x12c90

    // The speed the state set for itself, or its settings' one.
    const f32& Speed(const f32& fallback) const { return has_speed ? speed : fallback; }
};
static_assert(__builtin_offsetof(UnkAIState_l6fe9d4, speed_ratio) == 0xf8, "layout");
static_assert(__builtin_offsetof(UnkAIState_l6fe9d4, field_0x19e) == 0x19e, "layout");
static_assert(__builtin_offsetof(UnkAIState_l6fe9d4, path) == 0x208, "layout");
static_assert(__builtin_offsetof(UnkAIState_l6fe9d4, velocity) == 0x12c90, "layout");

struct UnkVec3_l6fe9d4;

static inline bool IsNearZero(const Vector3& v) {
    const f32 epsilon = 0.001f;
    return v.x + epsilon >= 0.0f && v.x - epsilon <= 0.0f && v.y + epsilon >= 0.0f && v.y - epsilon <= 0.0f &&
           v.z + epsilon >= 0.0f && v.z - epsilon <= 0.0f;
}

void fn_71006fe9d4(UnkAIState_l6fe9d4* self, const UnkVec3_l6fe9d4* wanted) {
    const Vector3* direction = reinterpret_cast<const Vector3*>(wanted);
    if (self->field_0x19e && self->field_0x19d)
        return;
    Vector3& velocity = self->velocity;
    self->vf_0x50();
    UnkMovement_l6fe9d4* movement = self->owner->movement;
    f32 length;
    if (movement && !IsNearZero(*direction) && (length = Length(*direction)) > 0.0f) {
        f32 speed = self->Speed(self->settings->speed);
        self->speed_ratio = length / fn_71010d0c64(movement);
        velocity = Normalized(*direction) * speed * self->settings->factor;
        if (self->speed_ratio > 1.0f) {
            if (UnkAI_l6fe9d4* ai = self->owner->ai) {
                ai->field_0x1794 = true;
                ai->field_0x1798 = -1.0f;
            }
        }
    } else if (movement && movement->field_0x118 > 0.0f && fn_71010d0c64(movement) > 0.0f) {
        self->speed_ratio = movement->field_0x118 / fn_71010d0c64(movement);
    } else {
        self->speed_ratio = 0.0f;
    }
    self->current = 0x80000001;
    self->previous = 0x80000001;
    self->field_0xb4 = 0x80000001;
    fn_71002adc8c(self->path);
    UnkReadyObject_l6fe894* ready = nullptr;
    if (self->has_ready) {
        ready = self->ready;
        if (ready && !ready->vf_0x20())
            ready = nullptr;
    }
    fn_71006fc7c4(reinterpret_cast<UnkStartState_l6fc7c4*>(self), ready);
    velocity = Vector3(0.0f, 0.0f, 0.0f);
}
