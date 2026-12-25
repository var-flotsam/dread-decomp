#pragma once

// UnkTU1122: functions of this translation unit that other files call (tools/tu_map.py unit 1122,
// 0x7100702e38-0x71007032cc). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "types.h"

struct UnkObject_l702e38;
void fn_7100702e38(UnkObject_l702e38* self, u32 id);

// The kind-6 handler (fn_7100702e38 constructs it), as the functions that send its owner's movement along the
// path the owner follows see it.
struct UnkAnimationComponent;

template <class T>
struct UnkOpt_l702ec4 {
    T value;
    bool has;

    void Set(const T& v) {
        value = v;
        has = true;
    }
};

// What the movement keeps for its mode 1.
struct UnkMoveState_l702ec4 {
    u8 pad_0x0[0x89];
    bool backwards;  // 0x89
    u8 pad_0x8a[2];
    base::math::Vector3 position;  // 0x8c
    u8 pad_0x98[0x5c];
    base::math::Vector3 dir;  // 0xf4
};
static_assert(__builtin_offsetof(UnkMoveState_l702ec4, dir) == 0xf4, "layout");

struct UnkMovement_l702ec4 {
    u8 pad_0x0[0x8e8];
    UnkMoveState_l702ec4 state;  // 0x8e8
};

struct UnkPathPoint_l702ec4 {
    base::math::CVector2D pos;
    u32 kind;
};

struct UnkPath_l702ec4 {
    UnkPathPoint_l702ec4* points;
    u32 count;
    u8 pad_0xc[0x20];
    u8 closed;  // 0x2c

    // 1 when the path is open and has points: it then has one leg fewer than points.
    u32 Open() const { return !closed & (count != 0); }
};

struct UnkPathFollower_l702ec4 {
    u8 pad_0x0[0x68];
    UnkPath_l702ec4 path;  // 0x68
};

struct UnkOwner_l702ec4 {
    u8 pad_0x0[0x218];
    UnkMovement_l702ec4* movement;     // 0x218
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x18];
    UnkPathFollower_l702ec4* follower;  // 0x240
};

struct UnkCallback_l702ec4 {
    void* context;
    void (*fn)(void* context, UnkOwner_l702ec4* owner);

    void Call(UnkOwner_l702ec4* owner) {
        if (fn)
            fn(context, owner);
    }
};

struct UnkHandler_l702ec4 {
    u8 pad_0x0[0x30];
    UnkOwner_l702ec4* owner;  // 0x30
    u8 pad_0x38[0x20];
    UnkCallback_l702ec4 callback;  // 0x58
    u8 pad_0x68[0x60];
    UnkOpt_l702ec4<f32> speed;  // 0xc8
    u8 pad_0xd0[0x18];
    UnkOpt_l702ec4<bool> backwards;  // 0xe8
};
static_assert(__builtin_offsetof(UnkHandler_l702ec4, backwards) == 0xe8, "layout");

// Whether the owner's movement is within two units of the end of the path it goes to.
bool fn_7100703058(UnkHandler_l702ec4* self);
