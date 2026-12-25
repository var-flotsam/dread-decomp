// CMorphBallMovement's unit: shows the two speed effects while the ball moves at half its speed limit or
// faster, and switches them off otherwise.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/CAbilitySpeedBooster.h"
#include "game/CFXComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkSlomoFlags.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU134.h"
#include "game/UnkTU1428.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2689.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

namespace base { namespace reflection { struct UnkTunable; } }

struct UnkPlayer;
struct UnkBallFx_l949a4c;

struct UnkSpeedTunable_l946804 {
    u8 pad_0x0[0x34];
    f32 speed_booster_scale;  // 0x34
};

struct UnkFxName_l946804 {
    u8 pad_0x0[0x30];
    u64 hash;  // 0x30
};

struct UnkFxOwner_l946804 {
    u8 pad_0x0[0x280];
    UnkWorld* world;  // 0x280
};

struct UnkBody_l946804 {
    u8 pad_0x0[0x10];
    void* field_0x10;
};

struct UnkSpeedBall_l946804 {
    u8 pad_0x0[0x30];
    UnkFxOwner_l946804* owner;  // 0x30
    u8 pad_0x38[0xf9 - 0x38];
    bool field_0xf9;
    u8 pad_0xfa[0x128 - 0xfa];
    UnkBody_l946804* body;  // 0x128
    u8 pad_0x130[0x13c - 0x130];
    base::math::Vector3 position;  // 0x13c
    u8 pad_0x148[0x154 - 0x148];
    base::math::Vector3 forward;  // 0x154
    u8 pad_0x160[0x1d8 - 0x160];
    base::math::CVector3D velocity;  // 0x1d8
    u8 pad_0x1e4[0x2288 - 0x1e4];
    s32 mode;         // 0x2288
    f32 limit_mode1;  // 0x228c
    f32 limit_mode2;  // 0x2290
    f32 limit_mode3;  // 0x2294
    u8 pad_0x2298[0x2440 - 0x2298];
    base::math::CVector2D from;  // 0x2440
    base::math::CVector2D to;    // 0x2448
    u8 pad_0x2450[0x2538 - 0x2450];
    bool field_0x2538;
    u8 pad_0x2539[0x2568 - 0x2539];
    UnkFxName_l946804* first_name;   // 0x2568
    UnkFxName_l946804* second_name;  // 0x2570
    u8 pad_0x2578[0x25a8 - 0x2578];
    bool field_0x25a8;
    u8 pad_0x25a9[0x25b0 - 0x25a9];
    UnkSwitchObject* first_fx;   // 0x25b0
    UnkSwitchObject* second_fx;  // 0x25b8
    bool showing;                // 0x25c0
};
static_assert(__builtin_offsetof(UnkSpeedBall_l946804, mode) == 0x2288, "layout");
static_assert(__builtin_offsetof(UnkSpeedBall_l946804, field_0x2538) == 0x2538, "layout");
static_assert(__builtin_offsetof(UnkSpeedBall_l946804, showing) == 0x25c0, "layout");

void fn_7100948e50(UnkSpeedBall_l946804* self);
struct UnkBallSelf_l94848c;
void fn_71009482b0(UnkBallSelf_l94848c* self);
void fn_7100949a4c(UnkBallFx_l949a4c* self, const base::math::Vector3* position, const f32* direction, bool flip);

static inline void Start(UnkSpeedBall_l946804* self, UnkSwitchObject*& fx, UnkFxName_l946804* const& name) {
    if (!fx)
        fx = reinterpret_cast<UnkSwitchObject*>(fn_7101152b90(self->owner->world, name->hash));
    if (fx)
        fn_7100146dac(fx, true);
}

static inline f32 SpeedLimit(const UnkSpeedBall_l946804* self) {
    switch (self->mode) {
    case 1:
        return self->limit_mode1;
    case 2:
    case 4:
    case 5:
        return self->limit_mode2;
    case 3:
        return self->limit_mode3;
    default:
        return 0.0f;
    }
}

static inline bool ShowSpeedFx(UnkSpeedBall_l946804* self) {
    if (self->field_0xf9 || !self->body || !self->body->field_0x10)
        return false;

    f32 speed = sqrtf(self->velocity.x * self->velocity.x + self->velocity.y * self->velocity.y +
                      self->velocity.z * self->velocity.z);
    f32 limit = SpeedLimit(self);
    UnkGameManager* manager = g_unk_7101d47310;
    if (manager->field_0xc8 != 0 || manager->field_0x10c) {
        UnkSlomoFlags* slomo = reinterpret_cast<UnkSlomoFlags*>(&manager->field_0xc4);
        if (slomo->enabled && !slomo->paused)
            limit *= fn_71010d6858();
    }
    speed = fabsf(speed);
    UnkAbility* ability = fn_7100df5928(reinterpret_cast<UnkPlayer*>(g_unk_7101d47310));
    if (ability && fn_710033cf20(ability)) {
        const auto* tunable = reinterpret_cast<const UnkSpeedTunable_l946804*>(&g_tunable_ability_speed_booster);
        limit *= tunable->speed_booster_scale;
    }
    if (!(speed >= limit * 0.5f))
        return false;

    if (!self->field_0x25a8) {
        Start(self, self->first_fx, self->first_name);
        Start(self, self->second_fx, self->second_name);
        self->showing = true;
    }

    base::math::CVector2D along;
    along.x = self->to.x - self->from.x;
    along.y = self->to.y - self->from.y;
    base::math::CVector2D direction;
    fn_710007b430(&direction, &self->velocity);
    base::math::Vector3 position = self->forward * 5.0f + self->position;
    fn_7100949a4c(reinterpret_cast<UnkBallFx_l949a4c*>(self), &position, &direction.x,
                  along.x * direction.x + along.y * direction.y < 0.0f);
    return true;
}

static inline void HideSpeedFx(UnkSpeedBall_l946804* self) {
    if (self->showing) {
        if (self->first_fx)
            fn_7100146e60(self->first_fx, false);
        if (self->second_fx)
            fn_7100146e60(self->second_fx, false);
        self->showing = false;
    }
}

void fn_7100946804(UnkSpeedBall_l946804* self) {
    fn_7100948e50(self);
    fn_71009482b0(reinterpret_cast<UnkBallSelf_l94848c*>(self));
    if (!ShowSpeedFx(self))
        HideSpeedFx(self);
    if (!self->field_0x2538 && self->mode != 1)
        fn_710093efdc(reinterpret_cast<UnkMorphBall_eb64*>(self), 1, 0, 1);
}
