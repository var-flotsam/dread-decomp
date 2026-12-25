// CFulmiteBellyMineAIComponent's unit (tools/tu_map.py unit 826): the pending start of the mine's move. It turns the
// movement away from the surface the carrier is on and picks the launch velocity from the tunables, by whether the
// carrier is on a floor, a ceiling or a wall.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CEnemyMovement.h"
#include "game/UnkXformNode.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "types.h"

using base::math::Vector3;

struct UnkMineOwner_l57cd48;

template <class T>
struct UnkMineOpt_l57cd48 {
    T value;
    bool has;

    void Set(const T& v) {
        value = v;
        has = true;
    }
};

// The block sent to the owner's movement (vtable g_unk_7101a24b80, kind 0).
struct UnkMineMoveParams_l57cd48 {
    void** vtable;
    UnkMineOpt_l57cd48<u32> field_0x8;
    UnkMineOpt_l57cd48<f32> field_0x10;
    UnkMineOpt_l57cd48<Vector3> field_0x18;
    UnkMineOpt_l57cd48<Vector3> up;  // 0x28
    u32 kind;                        // 0x38

    UnkMineMoveParams_l57cd48() {
        vtable = g_unk_7101a24b80 + 2;
        field_0x8.has = false;
        field_0x10.has = false;
        kind = 0;
        field_0x18.value = Vector3(0.0f, 0.0f, 0.0f);
        field_0x18.has = false;
        up.value = Vector3(0.0f, 0.0f, 0.0f);
        up.has = false;
    }
};
static_assert(__builtin_offsetof(UnkMineMoveParams_l57cd48, kind) == 0x38, "layout");

struct UnkMineMovement_l57cd48 {
    void** vtable;
    u8 pad_0x8[0xf1];
    bool active;  // 0xf9
    u8 pad_0xfa[0xde];
    Vector3 velocity;  // 0x1d8

    void Activate() {
        if (active != true) {
            active = true;
            reinterpret_cast<void (*)(UnkMineMovement_l57cd48*)>(vtable[0x260 / 8])(this);
        }
    }
};
static_assert(__builtin_offsetof(UnkMineMovement_l57cd48, velocity) == 0x1d8, "layout");

// The mine's tunables: the speed, and its share along x and y by the surface the carrier is on.
struct UnkMineDef_l57cd48 {
    void** vtable;
    u8 pad_0x8[0x518];
    f32 floor_x;    // 0x520
    f32 floor_y;    // 0x524
    f32 ceiling_x;  // 0x528
    f32 ceiling_y;  // 0x52c
    f32 wall_x;     // 0x530
    f32 wall_y;     // 0x534

    f32 Speed(UnkMineOwner_l57cd48* owner) {
        return reinterpret_cast<f32 (*)(UnkMineDef_l57cd48*, UnkMineOwner_l57cd48*)>(vtable[0xb0 / 8])(this, owner);
    }
};

struct UnkMineCarrier_l57cd48 {
    u8 pad_0x0[0x38];
    Transform xform;
};

struct UnkMineAI_l57cd48 {
    u8 pad_0x0[0x30];
    UnkMineOwner_l57cd48* owner;  // 0x30
    u8 pad_0x38[0x146c8 - 0x38];
    UnkMineMovement_l57cd48* movement;  // 0x146c8
    UnkMineDef_l57cd48* def;            // 0x146d0
    u8 pad_0x146d8[0x18];
    UnkMineCarrier_l57cd48* carrier;  // 0x146f0
    u8 pad_0x146f8[4];
    bool pending_start;  // 0x146fc
    u8 pad_0x146fd[3];
    Vector3 velocity;   // 0x14700
    bool pending_move;  // 0x1470c
    u8 pad_0x1470d[3];
    f32 direction[2];  // 0x14710
};
static_assert(__builtin_offsetof(UnkMineAI_l57cd48, direction) == 0x14710, "layout");

static inline bool IsNearZero(f32 value, f32 tolerance) {
    return value - tolerance <= 0.0f && value + tolerance >= 0.0f;
}

// -1, 0 or 1 by the value's sign.
static inline f32 Sign(f32 value) {
    return (f32)((value > 0.0f) - (value < 0.0f));
}

void fn_710057cd48(UnkMineAI_l57cd48* self) {
    if (!self->pending_start)
        return;
    self->pending_start = false;

    UnkMineMoveParams_l57cd48 params;
    self->velocity = self->movement->velocity;
    if (IsNearZero(self->carrier->xform.GetMatrix().m[5], 0.001f)) {
        if (self->carrier->xform.GetMatrix().m[6] > 0.0f) {
            params.up.Set(Vector3(-0.0f, -1.0f, -0.0f));
            self->velocity.x =
                self->def->Speed(self->owner) * self->def->wall_x * Sign(self->carrier->xform.GetMatrix().m[1]);
            self->velocity.y = -(self->def->Speed(self->owner) * self->def->wall_y);
        } else {
            params.up.Set(Vector3(0.0f, 1.0f, 0.0f));
            self->velocity.x =
                self->def->Speed(self->owner) * self->def->wall_x * Sign(self->carrier->xform.GetMatrix().m[1]);
            self->velocity.y = self->def->Speed(self->owner) * self->def->wall_y;
        }
    } else {
        f32 up_y = self->carrier->xform.GetMatrix().m[5];
        params.up.Set(Vector3(self->direction[0], self->direction[1], 0.0f));
        if (up_y < 0.0f) {
            self->velocity.x = self->def->Speed(self->owner) * self->def->ceiling_x * Sign(self->direction[0]);
            self->velocity.y = self->def->Speed(self->owner) * self->def->ceiling_y;
        } else {
            self->velocity.x = self->def->Speed(self->owner) * self->def->floor_x * Sign(self->direction[0]);
            self->velocity.y = self->def->Speed(self->owner) * self->def->floor_y;
        }
    }
    fn_71010c7e6c(reinterpret_cast<UnkEffectSink*>(self->movement), &params, 0);
    self->movement->Activate();
    self->pending_move = true;
}
