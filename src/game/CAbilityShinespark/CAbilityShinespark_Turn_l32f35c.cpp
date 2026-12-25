// CAbilityShinespark's unit: turns the spark's angle toward the one for the current direction
// over the tunable's turn time and writes it, in degrees, to the owner's property bag.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "game/CAbilityShinespark.h"
#include "game/PropertyBag.h"
#include "game/UnkTU54.h"
#include "types.h"

struct UnkSmShinespark_A1_b64;

struct UnkShinesparkTunable_l32f35c {
    u8 pad_0x0[0x4c];
    f32 turnTime;  // 0x4c
};

struct UnkShinesparkActor_l32f35c {
    u8 pad_0x0[0x80];
    PropertyBag properties;  // 0x80
};

struct UnkShinesparkEntity_l32f35c {
    u8 pad_0x0[0x220];
    UnkShinesparkActor_l32f35c* actor;  // 0x220
};

struct UnkShinesparkOwner_l32f35c {
    u8 pad_0x0[0x30];
    UnkShinesparkEntity_l32f35c* entity;  // 0x30
};

struct UnkShinespark_l32f35c {
    u8 pad_0x0[0xc0];
    UnkShinesparkOwner_l32f35c* owner;  // 0xc0
    u8 pad_0xc8[0x39c - 0xc8];
    bool locked;  // 0x39c
    u8 pad_0x39d[0x428 - 0x39d];
    f32 startAngle;   // 0x428
    f32 targetAngle;  // 0x42c
    f32 elapsed;      // 0x430
    f32 angle;        // 0x434
};
static_assert(__builtin_offsetof(UnkShinespark_l32f35c, angle) == 0x434, "");

// The target angle of directions 2 to 8.
__attribute__((visibility("hidden"))) extern const f32 g_unk_7101648f68[];
__attribute__((visibility("hidden"))) extern base::global::CStrId g_unk_71726b09c8;

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710032f35c(UnkSmShinespark_A1_b64* ability, const base::math::CVector3D& dir, f32 dt) {
    UnkShinespark_l32f35c* self = reinterpret_cast<UnkShinespark_l32f35c*>(ability);
    f32 target = 1.5707964f;
    if (!self->locked) {
        u32 index = fn_710032f678(reinterpret_cast<UnkShinespark_b56*>(self),
                                  reinterpret_cast<const UnkDirOut_b56*>(&dir)) - 2;
        if (index <= 6)
            target = g_unk_7101648f68[(s32)index];
    }

    f32 low = self->targetAngle - 0.001f;
    f32 high = self->targetAngle + 0.001f;
    if (!(high >= target && low <= target)) {
        self->targetAngle = target;
        self->startAngle = self->angle;
        self->elapsed = 0.0f;
    }

    f32 current = self->targetAngle;
    f32 elapsed = self->elapsed;
    const UnkShinesparkTunable_l32f35c* tunable =
        reinterpret_cast<const UnkShinesparkTunable_l32f35c*>(&g_tunable_ability_shinespark);
    f32 duration = tunable->turnTime;
    f32 angle;
    if (elapsed < duration) {
        elapsed += dt;
        elapsed = elapsed < duration ? elapsed : duration;
        self->elapsed = elapsed;
        f32 t = elapsed / duration;
        f32 clamped = 0.0f + (!(t >= 1.0f) ? t : 1.0f);
        bool started = !(t <= 0.0f);
        f32 k = started ? clamped : 0.0f;
        f32 delta = fmodf(current - self->startAngle, 6.2831855f);
        f32 shortest = fmodf(delta + delta, 6.2831855f) - delta;
        self->angle = self->startAngle + k * shortest;
        angle = self->angle = fn_710007a1d0(self->angle);
    } else {
        angle = self->angle;
    }
    fn_710033187c(&self->owner->entity->actor->properties, g_unk_71726b09c8, angle * 57.29578f);
}
