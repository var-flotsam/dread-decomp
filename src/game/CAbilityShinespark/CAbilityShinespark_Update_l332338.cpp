// CAbilityShinespark unit: per-frame update that charges while the owner is slow, fires once the
// charge passes one, and caches the owner's position.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "game/CAbilityShinespark.h"
#include "types.h"

struct UnkShinesparkShot_l329f74;
void fn_7100329f74(UnkShinesparkShot_l329f74* self);

struct UnkShinesparkMover_l332338 {
    u8 pad_0x0[0x118];
    f32 speed;
};

struct UnkShinesparkBody_l332338 {
    u8 pad_0x0[0x44];
    f32 x;
    u8 pad_0x48[0xc];
    f32 y;
    u8 pad_0x58[0xc];
    f32 z;
    u8 pad_0x68[0x188];
    UnkShinesparkMover_l332338* mover;
};
static_assert(__builtin_offsetof(UnkShinesparkBody_l332338, mover) == 0x1f0, "layout");

struct UnkShinesparkLink_l332338 {
    u8 pad_0x0[0x30];
    UnkShinesparkBody_l332338* body;
};

struct UnkShinesparkTunable_l332338 {
    u8 pad_0x0[0x80];
    bool enabled;
};

struct UnkShinesparkUpdate_l332338;

struct UnkShinesparkUpdateVtable_l332338 {
    void* slots[20];
    void (*Activate)(UnkShinesparkUpdate_l332338* self, bool active);
};

struct UnkShinesparkUpdate_l332338 {
    UnkShinesparkUpdateVtable_l332338* vtable;
    u8 pad_0x8[0xb8];
    UnkShinesparkLink_l332338* link;
    u8 pad_0xc8[0x334];
    f32 charge;
    u8 pad_0x400[0x58];
    base::math::Vector3 position;
};
static_assert(__builtin_offsetof(UnkShinesparkUpdate_l332338, charge) == 0x3fc, "layout");
static_assert(__builtin_offsetof(UnkShinesparkUpdate_l332338, position) == 0x458, "layout");

void fn_710033003c(UnkShinesparkUpdate_l332338* self);

void fn_7100332338(UnkShinesparkUpdate_l332338* self, f32 dt) {
    f32 speed = self->link->body->mover->speed;
    const UnkShinesparkTunable_l332338* tunable =
        reinterpret_cast<const UnkShinesparkTunable_l332338*>(&g_tunable_ability_shinespark);
    if (tunable->enabled && speed > 50.0f)
        fn_710033003c(self);

    if (speed < 50.0f) {
        self->charge += dt;
        if (self->charge > 1.0f) {
            fn_7100329f74(reinterpret_cast<UnkShinesparkShot_l329f74*>(self));
            self->vtable->Activate(self, true);
        }
    } else {
        self->charge = 0.0f;
    }

    UnkShinesparkBody_l332338* body = self->link->body;
    self->position = base::math::Vector3(body->x, body->y, body->z);
}
