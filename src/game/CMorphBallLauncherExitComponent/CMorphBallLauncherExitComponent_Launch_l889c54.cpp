// build-flags: debug-info
// CMorphBallLauncherExitComponent: launches the actor out of the exit, resetting its movement, pushing it
// along the exit's direction at the exit's speed and turning it to face that way.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cmath>

#include "base/math/Vector3.h"
#include "game/CInputComponent.h"
#include "game/CMovementComponent.h"
#include "game/UnkMovementVec_71010d08d4.h"
#include "types.h"

struct UnkBounce_l33c500;
void fn_710094b028(UnkBounce_l33c500* self, f32 f0);
__attribute__((visibility("hidden"))) extern u8 g_unk_717272c020;

struct UnkLauncherActor_l8881dc;

struct UnkLauncherVec3 {
    f32 x, y, z;
};

struct UnkLauncherMovement;

struct UnkLauncherMovementVtbl {
    void* pad_0x0[65];
    void (*SetDirection)(UnkLauncherMovement* self, const UnkLauncherVec3* dir);  // 0x208
    void* pad_0x210[10];
    void (*Stop)(UnkLauncherMovement* self);  // 0x260
    void* pad_0x268[10];
    void (*Activate)(UnkLauncherMovement* self);  // 0x2b8
};

struct UnkLauncherMovement {
    UnkLauncherMovementVtbl* vtbl;
    u8 pad_0x8[0xf1];
    u8 field_0xf9;
    u8 pad_0xfa[0xea];
    UnkLauncherVec3 field_0x1e4;
    u8 pad_0x1f0[0x18];
    UnkLauncherVec3 field_0x208;
    u8 pad_0x214[0x194];
    u8 field_0x3a8;

    void SetDirection(const UnkLauncherVec3& dir) { vtbl->SetDirection(this, &dir); }
};
static_assert(__builtin_offsetof(UnkLauncherMovement, field_0x1e4) == 0x1e4, "");
static_assert(__builtin_offsetof(UnkLauncherMovement, field_0x208) == 0x208, "");
static_assert(__builtin_offsetof(UnkLauncherMovement, field_0x3a8) == 0x3a8, "");

struct UnkLauncherActor {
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
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void SetPosition(const UnkLauncherVec3& pos, bool notify);  // 0xd0
    virtual void SetRotation(const base::math::Vector3& rot, bool notify);  // 0xd8

    u8 pad_0x8[0x1a0];
    void* field_0x1a8;
    u8 pad_0x1b0[0x28];
    UnkInputComponent* input;  // 0x1d8
    u8 pad_0x1e0[0x30];
    UnkLauncherMovement* movement;  // 0x210
};
static_assert(__builtin_offsetof(UnkLauncherActor, input) == 0x1d8, "");
static_assert(__builtin_offsetof(UnkLauncherActor, movement) == 0x210, "");

struct UnkLauncherExitTransform {
    u8 pad_0x0[0x44];
    f32 field_0x44;
    u8 pad_0x48[0xc];
    f32 field_0x54;
    u8 pad_0x58[0xc];
    f32 field_0x64;
};

struct UnkLauncherExitParams {
    u8 pad_0x0[0x58];
    f32 speed;          // 0x58
    f32 inputTime;      // 0x5c
    f32 field_0x60;
};

struct UnkLauncherExit {
    u8 pad_0x0[0x21];
    u8 useParams;  // 0x21
    u8 pad_0x22[0xe];
    UnkLauncherExitTransform* transform;  // 0x30
    u8 pad_0x38[0x8];
    UnkLauncherExitParams* params;  // 0x40
    f32 dirX;                       // 0x48
    f32 dirY;                       // 0x4c
    f32 speed;                      // 0x50
    f32 inputTime;                  // 0x54
    f32 field_0x58;
    u8 placeActor;  // 0x5c

    const f32& Speed() const { return useParams ? params->speed : speed; }
    const f32& InputTime() const { return useParams ? params->inputTime : inputTime; }
    const f32& Field60() const { return useParams ? params->field_0x60 : field_0x58; }
};
static_assert(__builtin_offsetof(UnkLauncherExit, placeActor) == 0x5c, "");

void fn_7100889c54(void* exit, UnkLauncherActor_l8881dc* launched) {
    UnkLauncherExit* self = static_cast<UnkLauncherExit*>(exit);
    UnkLauncherActor* actor = reinterpret_cast<UnkLauncherActor*>(launched);
    UnkLauncherMovement* movement = actor->movement;
    movement->field_0x208.x = 0.0f;
    movement->field_0x208.y = 0.0f;
    movement->field_0x208.z = 0.0f;
    movement->field_0x1e4.x = 0.0f;
    movement->field_0x1e4.y = 0.0f;
    movement->field_0x1e4.z = 0.0f;

    if (self->placeActor) {
        if (actor->field_0x1a8 != nullptr) {
            UnkLauncherExitTransform* transform = self->transform;
            f32 px = transform->field_0x44;
            f32 py = transform->field_0x54;
            f32 pz = transform->field_0x64;
            actor->SetPosition({px, py, pz}, true);
        }
        if (movement->field_0x3a8 != 1) {
            movement->field_0x3a8 = 1;
            movement->vtbl->Activate(movement);
        }
        if (movement->field_0xf9) {
            movement->field_0xf9 = 0;
            movement->vtbl->Stop(movement);
        }
        if (actor->input != nullptr) {
            fn_71008724b4(self->InputTime(), actor->input, &g_unk_717272c020, false);
        }
        fn_710094b028(reinterpret_cast<UnkBounce_l33c500*>(movement), self->Field60());

        f32 dx;
        f32 dy;
        f32 len = std::sqrt(self->dirX * self->dirX + self->dirY * self->dirY);
        if (len != 0.0f) {
            f32 inv = 1.0f / len;
            dx = inv * self->dirX;
            dy = inv * self->dirY;
        } else {
            dx = self->dirX;
            dy = self->dirY;
        }
        f32 speed = self->Speed();
        f32 dz = 0.0f;
        UnkMovementVec_71010d08d4 velocity = {dx * speed, dy * speed, speed * dz};
        fn_71010d08d4(reinterpret_cast<UnkMovement_71010d08d4*>(movement), &velocity, true);
    }

    f32 x = self->dirX;
    if (!(x + 0.001f >= 0.0f) || !(x - 0.001f <= 0.0f)) {
        f32 sign = (f32)((x > 0.0f) - (x < 0.0f));
        f32 zero = sign * 0.0f;
        movement->SetDirection({sign, zero, zero});
        actor->SetRotation(base::math::Vector3(0.0f, sign * 1.5707964f, 0.0f), true);
    }
}
