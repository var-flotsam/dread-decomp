// CMovementComponent unit: the constructor (component base, vtable, members, the reset values and the
// virtual at +0x220). Names and layouts are placeholders.
#include <new>

#include "base/UnkInitRecord_0x5c.h"
#include "base/math/CVector.h"
#include "game/CComponent.h"
#include "game/CMovementComponent.h"
#include "types.h"

using base::math::CVector3D;

struct WeakHandle;

extern char g_unk_7101cb09f8[];

struct UnkMoveState_l0d0754;

struct UnkMoveVtbl_l0d0754 {
    u8 pad_0x0[0x220];
    void (*vf_0x220)(UnkMoveState_l0d0754* self);
};

struct UnkMoveBase_l0d0754 {
    UnkMoveVtbl_l0d0754* vtable;  // 0x0
    u8 pad_0x8[0x38];

    UnkMoveBase_l0d0754() {
        fn_71010c4148(reinterpret_cast<UnkStateObject*>(this));
        vtable = reinterpret_cast<UnkMoveVtbl_l0d0754*>(g_unk_7101cb09f8 + 0x10);
    }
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

struct UnkMoveState_l0d0754 : UnkMoveBase_l0d0754 {
    CVector3D direction = {};       // 0x40
    CVector3D last_direction = {};  // 0x4c
    CVector3D field_0x58 = {};
    CVector3D field_0x64 = {};
    CVector3D field_0x70 = {};
    f32 speed;       // 0x7c
    f32 last_speed;  // 0x80
    CVector3D origin_pos = {};
    CVector3D origin_ang = {};
    UnkMoveRecord_l0d0754 last_owner_xform;  // 0x9c
    bool field_0xf8;
    bool in_air;
    bool was_in_air;
    f32 ghost_time_left;  // 0xfc
    f32 field_0x100;
    bool gravity_enabled;
    f32 gravity;  // 0x108
    CVector3D measured_velocity = {};
    f32 measured_speed;
    CVector3D last_measured_velocity = {};
    UnkMoveHit_l0d0754 floor;  // 0x128
    bool field_0x170 = false;
    bool field_0x171 = false;
    f32 floor_slope = 0.0f;
    UnkMoveHit_l0d0754 field_0x178;
    bool field_0x1c0 = false;
    bool field_0x1c1 = false;
    f32 last_floor_slope = 0.0f;
    CVector3D field_0x1c8 = {};
    bool in_ghost_time = false;
    CVector3D velocity = {};  // 0x1d8
    CVector3D field_0x1e4 = {};
    bool ignore_collision = false;
    void* movement_def;
    f32 time_in_air = 0.0f;  // 0x200
    f32 time_on_ground = 0.0f;
    CVector3D acceleration = {};
    CVector3D timed_velocity = {};
    CVector3D timed_scale = {1.0f, 1.0f, 1.0f};
    f32 timed_time_left = 0.0f;

    UnkMoveState_l0d0754() {
        direction = {1.0f, 0.0f, 0.0f};
        last_direction = {1.0f, 0.0f, 0.0f};
        field_0x58 = {1.0f, 0.0f, 0.0f};
        field_0x64 = {1.0f, 0.0f, 0.0f};
        field_0x70 = {1.0f, 0.0f, 0.0f};
        speed = 0.0f;
        last_speed = 0.0f;
        velocity = {};
        field_0xf8 = true;
        in_air = false;
        was_in_air = false;
        ghost_time_left = 0.0f;
        field_0x100 = 0.0f;
        gravity_enabled = true;
        measured_velocity = {};
        measured_speed = 0.0f;
        vtable->vf_0x220(this);
        field_0x1c8 = {};
        gravity = 2200.0f;
    }
};
static_assert(__builtin_offsetof(UnkMoveState_l0d0754, last_owner_xform) == 0x9c, "layout");
static_assert(__builtin_offsetof(UnkMoveState_l0d0754, floor) == 0x128, "layout");
static_assert(__builtin_offsetof(UnkMoveState_l0d0754, field_0x178) == 0x178, "layout");
static_assert(__builtin_offsetof(UnkMoveState_l0d0754, velocity) == 0x1d8, "layout");
static_assert(__builtin_offsetof(UnkMoveState_l0d0754, timed_time_left) == 0x22c, "layout");

void fn_71010d0754(UnkCharacterMovementFull_ovb0021* self) {
    new (self) UnkMoveState_l0d0754;
}
