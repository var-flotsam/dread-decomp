// CMovementComponent unit: the constructor (component base, vtable, members, the reset values and the
// virtual at +0x220). Names and layouts are placeholders.
#include <new>

#include "base/UnkInitRecord_0x5c.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/CComponent.h"
#include "game/CMovementComponent.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Vector3;

struct WeakHandle;

extern char g_unk_7101cb09f8[];

struct UnkMoveState_l0d0754;

struct UnkMoveVtbl_l0d0754 {
    u8 pad_0x0[0x220];
    void (*vf_0x220)(UnkMoveState_l0d0754* self);
};

struct UnkMoveRecord_l0d0754 {
    u8 bytes[0x5c];

    UnkMoveRecord_l0d0754() { fn_7100025624(this); }
};

struct UnkMoveHit_l0d0754 {
    WeakHandle* object = nullptr;
    WeakHandle* field_0x8 = nullptr;
    s32 field_0x10 = -1;
    CVector3D point = {};
    CVector3D field_0x20 = {};
    CVector3D normal = {};
    u32 field_0x38 = 0;
    u32 field_0x3c = 0;
    u32 field_0x40 = 0;
};

struct UnkMoveState_l0d0754 {
    UnkMoveVtbl_l0d0754* vtable;  // 0x0
    u8 pad_0x8[0x38];             // the component base
    Vector3 direction;       // 0x40
    Vector3 last_direction;  // 0x4c
    Vector3 field_0x58;
    Vector3 field_0x64;
    Vector3 field_0x70;
    f32 speed;       // 0x7c
    f32 last_speed;  // 0x80
    Vector3 origin_pos;
    Vector3 origin_ang;
    UnkMoveRecord_l0d0754 last_owner_xform;  // 0x9c
    bool field_0xf8;
    bool in_air;
    bool was_in_air;
    f32 ghost_time_left;  // 0xfc
    f32 field_0x100;
    bool gravity_enabled;
    f32 gravity;  // 0x108
    Vector3 measured_velocity;
    f32 measured_speed;
    Vector3 last_measured_velocity;
    UnkMoveHit_l0d0754 floor;  // 0x128
    bool field_0x170;
    bool field_0x171;
    f32 floor_slope;
    UnkMoveHit_l0d0754 field_0x178;
    bool field_0x1c0;
    bool field_0x1c1;
    f32 last_floor_slope;
    Vector3 field_0x1c8;
    bool in_ghost_time;
    Vector3 velocity;  // 0x1d8
    Vector3 field_0x1e4;
    bool ignore_collision;
    void* movement_def;
    f32 time_in_air;  // 0x200
    f32 time_on_ground;
    Vector3 acceleration;
    Vector3 timed_velocity;
    Vector3 timed_scale;
    f32 timed_time_left;
};
static_assert(__builtin_offsetof(UnkMoveState_l0d0754, last_owner_xform) == 0x9c, "layout");
static_assert(__builtin_offsetof(UnkMoveState_l0d0754, floor) == 0x128, "layout");
static_assert(__builtin_offsetof(UnkMoveState_l0d0754, field_0x178) == 0x178, "layout");
static_assert(__builtin_offsetof(UnkMoveState_l0d0754, velocity) == 0x1d8, "layout");
static_assert(__builtin_offsetof(UnkMoveState_l0d0754, timed_time_left) == 0x22c, "layout");

void fn_71010d0754(UnkCharacterMovementFull_ovb0021* movement) {
    auto* self = reinterpret_cast<UnkMoveState_l0d0754*>(movement);
    fn_71010c4148(reinterpret_cast<UnkStateObject*>(self));
    self->vtable = reinterpret_cast<UnkMoveVtbl_l0d0754*>(g_unk_7101cb09f8 + 0x10);
    self->direction = Vector3(0.0f, 0.0f, 0.0f);
    self->last_direction = Vector3(0.0f, 0.0f, 0.0f);
    self->field_0x58 = Vector3(0.0f, 0.0f, 0.0f);
    self->field_0x64 = Vector3(0.0f, 0.0f, 0.0f);
    self->field_0x70 = Vector3(0.0f, 0.0f, 0.0f);
    self->origin_pos = Vector3(0.0f, 0.0f, 0.0f);
    self->origin_ang = Vector3(0.0f, 0.0f, 0.0f);
    new (&self->last_owner_xform) UnkMoveRecord_l0d0754;
    self->measured_velocity = Vector3(0.0f, 0.0f, 0.0f);
    self->last_measured_velocity = Vector3(0.0f, 0.0f, 0.0f);
    new (&self->floor) UnkMoveHit_l0d0754;
    self->field_0x170 = false;
    self->field_0x171 = false;
    self->floor_slope = 0.0f;
    new (&self->field_0x178) UnkMoveHit_l0d0754;
    self->field_0x1c0 = false;
    self->field_0x1c1 = false;
    self->last_floor_slope = 0.0f;
    self->field_0x1c8 = Vector3(0.0f, 0.0f, 0.0f);
    self->in_ghost_time = false;
    self->velocity = Vector3(0.0f, 0.0f, 0.0f);
    self->field_0x1e4 = Vector3(0.0f, 0.0f, 0.0f);
    self->ignore_collision = false;
    self->time_in_air = 0.0f;
    self->time_on_ground = 0.0f;
    self->acceleration = Vector3(0.0f, 0.0f, 0.0f);
    self->timed_velocity = Vector3(0.0f, 0.0f, 0.0f);
    self->timed_scale = Vector3(1.0f, 1.0f, 1.0f);
    self->timed_time_left = 0.0f;
    self->direction = Vector3(1.0f, 0.0f, 0.0f);
    self->last_direction = Vector3(1.0f, 0.0f, 0.0f);
    self->field_0x58 = Vector3(1.0f, 0.0f, 0.0f);
    self->field_0x64 = Vector3(1.0f, 0.0f, 0.0f);
    self->field_0x70 = Vector3(1.0f, 0.0f, 0.0f);
    self->field_0xf8 = true;
    self->in_air = false;
    self->speed = 0.0f;
    self->last_speed = 0.0f;
    self->velocity = Vector3(0.0f, 0.0f, 0.0f);
    self->was_in_air = false;
    self->ghost_time_left = 0.0f;
    self->field_0x100 = 0.0f;
    self->gravity_enabled = true;
    self->measured_velocity = Vector3(0.0f, 0.0f, 0.0f);
    self->measured_speed = 0.0f;
    self->vtable->vf_0x220(self);
    self->field_0x1c8 = Vector3(0.0f, 0.0f, 0.0f);
    self->gravity = 2200.0f;
}
