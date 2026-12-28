// CInfesterBallAIComponent's unit (tools/tu_map.py unit 898): turns the rolling ball back from a contact. The
// velocity becomes the mover's, along the contact's normal; over a gap the ball bursts or slows down. Then the
// new direction goes to the mover and the navigation object, and an event tells the side.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/CEnemyMovement.h"
#include "game/CInfesterBallAIComponent.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkInfesterBallAI_l5d17b0;
bool fn_71005d17b0(UnkInfesterBallAI_l5d17b0* self);

struct UnkInfesterMover_l5d1048 {
    u8 pad_0x0[0x11c];
    base::math::Vector3 field_0x11c;
};

struct UnkInfesterOwner_l5d1048 {
    u8 pad_0x0[0x298];
    void* navigation;  // 0x298
};

struct UnkInfesterSpeed_l5d1048 {
    void** vtable;
    u8 pad_0x8[0x521];
    bool bursts_over_gap;  // 0x529
    u8 pad_0x52a[0xa];
    f32 gap_factor;   // 0x534
    f32 turn_factor;  // 0x538

    f32 vf_0xb0(UnkInfesterOwner_l5d1048* owner) {
        return reinterpret_cast<f32 (*)(UnkInfesterSpeed_l5d1048*, UnkInfesterOwner_l5d1048*)>(vtable[0xb0 / 8])(
            this, owner);
    }
};

// The rolling state at +0x146c8.
struct UnkInfesterRoll_l5d1048 {
    UnkInfesterMover_l5d1048* mover;  // 0x0
    UnkInfesterSpeed_l5d1048* speed;  // 0x8
    u8 pad_0x10[0x3a];
    bool rolling;  // 0x4a
    u8 pad_0x4b[0x51];
    base::math::Vector3 velocity;  // 0x9c
    u8 pad_0xa8[8];
    CVector2D direction;  // 0xb0
};

struct UnkInfesterBallAI_l5d1048 {
    u8 pad_0x0[0x30];
    UnkInfesterOwner_l5d1048* owner;  // 0x30
    u8 pad_0x38[0x146c8 - 0x38];
    UnkInfesterRoll_l5d1048 roll;  // 0x146c8
};
static_assert(__builtin_offsetof(UnkInfesterBallAI_l5d1048, roll) == 0x146c8, "layout");
static_assert(__builtin_offsetof(UnkInfesterRoll_l5d1048, direction) == 0xb0, "layout");

struct UnkInfesterContact_l5d1048 {
    u8 pad_0x0[0x2c];
    CVector3D normal;  // 0x2c
};

template <class T>
struct UnkInfesterOpt_l5d1048 {
    T value;
    bool has;
};

// The block that turns the mover towards a direction (vtable g_unk_7101a24b80, kind 0).
struct UnkInfesterTurnParams_l5d1048 {
    void** vtable;
    UnkInfesterOpt_l5d1048<u32> field_0x8;
    UnkInfesterOpt_l5d1048<f32> field_0x10;
    UnkInfesterOpt_l5d1048<CVector3D> direction;    // 0x18
    UnkInfesterOpt_l5d1048<CVector3D> field_0x28;
    u32 kind;  // 0x38

    UnkInfesterTurnParams_l5d1048() {
        vtable = g_unk_7101a24b80 + 2;
        field_0x8.has = false;
        field_0x10.has = false;
        kind = 0;
        field_0x28.value = CVector3D{0.0f, 0.0f, 0.0f};
        field_0x28.has = false;
    }
    void SetDirection(const CVector3D& dir) {
        direction.value = dir;
        direction.has = true;
    }
};

// The block that turns the navigation object towards a direction (vtable g_unk_7101a24b58).
struct UnkInfesterTurnQuery_l5d1048 {
    void** vtable;
    UnkInfesterOpt_l5d1048<CVector3D> direction;  // 0x8
    u8 pad_0x18[4];
    u8 field_0x1c;
    u64 field_0x20;
    u64 field_0x28;
    u8 field_0x30;
    u32 field_0x34;

    UnkInfesterTurnQuery_l5d1048() {
        vtable = g_unk_7101a24b58 + 2;
        field_0x1c = 0;
        field_0x34 = 0;
        field_0x20 = 0;
        field_0x28 = 0;
        field_0x30 = 0;
    }
    void SetDirection(const CVector3D& dir) {
        direction.value = dir;
        direction.has = true;
    }
};
static_assert(sizeof(UnkInfesterTurnQuery_l5d1048) == 0x38, "layout");

// -1, 0 or 1 by the value's sign.
static inline f32 Sign(f32 value) {
    return (f32)((value > 0.0f) - (value < 0.0f));
}

void fn_71005d1048(UnkInfesterBallAI_l5d1048* self, UnkInfesterContact_l5d1048* contact) {
    UnkInfesterRoll_l5d1048& roll = self->roll;
    roll.velocity = roll.mover->field_0x11c;
    roll.velocity.x = __builtin_fabsf(roll.velocity.x) * roll.speed->turn_factor * Sign(contact->normal.x);
    if (fn_71005d17b0(reinterpret_cast<UnkInfesterBallAI_l5d17b0*>(self))) {
        if (roll.speed->bursts_over_gap) {
            fn_71005cfa94(reinterpret_cast<UnkInfesterBallAI_l5cfa94*>(self), false);
            return;
        }
        roll.velocity.x = roll.speed->gap_factor * roll.velocity.x;
        roll.velocity.y = -roll.speed->vf_0xb0(self->owner);
    }
    roll.direction = CVector2D{-roll.direction.x, -roll.direction.y};

    UnkInfesterTurnParams_l5d1048 params;
    params.SetDirection(CVector3D{roll.direction.x, roll.direction.y, 0.0f});
    fn_71010c7e6c(reinterpret_cast<UnkEffectSink*>(roll.mover), &params, 1);
    UnkInfesterTurnQuery_l5d1048 query;
    query.SetDirection(CVector3D{roll.direction.x, roll.direction.y, 0.0f});
    fn_71006f4b0c(self->owner->navigation, &query, 1);
    roll.rolling = true;
    fn_71005d1be4(reinterpret_cast<UnkInfesterBallAI_ovb0128*>(self),
                  contact->normal.x > 0.0f ? 0xc34291fe505e9459 : 0x3244dfad058d513f);
}
