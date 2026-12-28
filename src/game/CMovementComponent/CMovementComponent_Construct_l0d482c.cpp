// CMovementComponent unit: constructs a movement component in place (the constructor fn_71010d0754, inlined:
// component base, vtable, members, the reset values and the virtual at +0x220), then calls its virtual at +0x18.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkInitRecord_0x5c.h"
#include "base/math/Vector3.h"
#include "game/CComponent.h"
#include "game/CMovementComponent.h"
#include "types.h"

using base::math::Vector3;

struct WeakHandle;

struct UnkMoveState_l0d482c;

struct UnkMoveVtbl_l0d482c {
    void* pad_0x0[3];
    void (*vf_0x18)(UnkMoveState_l0d482c* self);
    void* pad_0x20[64];
    void (*vf_0x220)(UnkMoveState_l0d482c* self);
};
static_assert(__builtin_offsetof(UnkMoveVtbl_l0d482c, vf_0x220) == 0x220, "layout");

struct UnkMoveBase_l0d482c {
    UnkMoveVtbl_l0d482c* vtable;  // 0x0
    u8 pad_0x8[0x38];

    UnkMoveBase_l0d482c() {
        fn_71010c4148(reinterpret_cast<UnkStateObject*>(this));
        vtable = reinterpret_cast<UnkMoveVtbl_l0d482c*>(g_unk_7101cb09f8 + 0x10);
    }
};

struct UnkMoveRecord_l0d482c {
    u8 bytes[0x5c];

    UnkMoveRecord_l0d482c() { fn_7100025624(this); }
};

// As include/game/CollisionHit.h's CollisionHit, with its constructor.
struct UnkMoveHit_l0d482c {
    WeakHandle* object = nullptr;
    WeakHandle* field_0x8 = nullptr;
    s32 field_0x10 = -1;
    Vector3 point{0.0f, 0.0f, 0.0f};
    Vector3 field_0x20{0.0f, 0.0f, 0.0f};
    Vector3 normal{0.0f, 0.0f, 0.0f};
    u32 field_0x38 = 0;
    u32 field_0x3c = 0;
    u32 field_0x40 = 0;
};

// A scale factor per axis, all one at first.
struct UnkMoveScale_l0d482c {
    f32 x, y, z;

    UnkMoveScale_l0d482c() { x = y = z = 1.0f; }
};

struct UnkMoveState_l0d482c : UnkMoveBase_l0d482c {
    Vector3 direction{0.0f, 0.0f, 0.0f};       // 0x40
    Vector3 last_direction{0.0f, 0.0f, 0.0f};  // 0x4c
    Vector3 field_0x58{0.0f, 0.0f, 0.0f};
    Vector3 field_0x64{0.0f, 0.0f, 0.0f};
    Vector3 field_0x70{0.0f, 0.0f, 0.0f};
    f32 speed;       // 0x7c
    f32 last_speed;  // 0x80
    Vector3 origin_pos{0.0f, 0.0f, 0.0f};
    Vector3 origin_ang{0.0f, 0.0f, 0.0f};
    UnkMoveRecord_l0d482c last_owner_xform;  // 0x9c
    bool field_0xf8;
    bool in_air;
    bool was_in_air;
    f32 ghost_time_left;  // 0xfc
    f32 field_0x100;
    bool gravity_enabled;
    f32 gravity;  // 0x108
    Vector3 measured_velocity{0.0f, 0.0f, 0.0f};
    f32 measured_speed;
    Vector3 last_measured_velocity{0.0f, 0.0f, 0.0f};
    UnkMoveHit_l0d482c floor;  // 0x128
    bool field_0x170 = false;
    bool field_0x171 = false;
    f32 floor_slope = 0.0f;
    UnkMoveHit_l0d482c last_valid_floor;  // 0x178
    bool field_0x1c0 = false;
    bool field_0x1c1 = false;
    f32 last_floor_slope = 0.0f;
    Vector3 field_0x1c8{0.0f, 0.0f, 0.0f};
    bool in_ghost_time = false;
    Vector3 velocity{0.0f, 0.0f, 0.0f};  // 0x1d8
    Vector3 field_0x1e4{0.0f, 0.0f, 0.0f};
    bool ignore_collision = false;
    void* movement_def;
    f32 time_in_air = 0.0f;  // 0x200
    f32 time_on_ground = 0.0f;
    Vector3 acceleration{0.0f, 0.0f, 0.0f};
    Vector3 timed_velocity{0.0f, 0.0f, 0.0f};
    UnkMoveScale_l0d482c timed_scale;
    f32 timed_time_left = 0.0f;

    UnkMoveState_l0d482c() {
        field_0x70 = Vector3(1.0f, 0.0f, 0.0f);
        direction = Vector3(1.0f, 0.0f, 0.0f);
        last_direction = Vector3(1.0f, 0.0f, 0.0f);
        field_0x58 = Vector3(1.0f, 0.0f, 0.0f);
        field_0x64 = Vector3(1.0f, 0.0f, 0.0f);
        acceleration = Vector3(0.0f, 0.0f, 0.0f);
        field_0xf8 = true;
        in_air = false;
        speed = 0.0f;
        last_speed = 0.0f;
        velocity = Vector3(0.0f, 0.0f, 0.0f);
        was_in_air = false;
        ghost_time_left = 0.0f;
        field_0x100 = 0.0f;
        gravity_enabled = true;
        measured_velocity = Vector3(0.0f, 0.0f, 0.0f);
        measured_speed = 0.0f;
        vtable->vf_0x220(this);
        field_0x1c8 = Vector3(0.0f, 0.0f, 0.0f);
        gravity = 2200.0f;
    }
};
static_assert(__builtin_offsetof(UnkMoveState_l0d482c, last_owner_xform) == 0x9c, "layout");
static_assert(__builtin_offsetof(UnkMoveState_l0d482c, floor) == 0x128, "layout");
static_assert(__builtin_offsetof(UnkMoveState_l0d482c, last_valid_floor) == 0x178, "layout");
static_assert(__builtin_offsetof(UnkMoveState_l0d482c, velocity) == 0x1d8, "layout");
static_assert(__builtin_offsetof(UnkMoveState_l0d482c, timed_time_left) == 0x22c, "layout");

void fn_71010d482c(void* memory) {
    auto* self = new (memory) UnkMoveState_l0d482c;
    self->vtable->vf_0x18(self);
}
