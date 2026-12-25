#pragma once

// The batalloon AI component, as far as its update functions read it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkAnimationComponent;
struct UnkBatalloonCollider_l3de48c;
struct UnkBatalloonMovementHolder_l3de5f4;
struct UnkBatalloonParams_l3de48c;
struct UnkBatalloonStates_l3de5f4;

struct UnkBatalloonPos_l3de5f4 {
    f32 x, y, z;
};

struct UnkBatalloonOwner_l3de5f4 {
    u8 pad_0x0[0x44];
    f32 x;  // +0x44
    u8 pad_0x48[0xc];
    f32 y;  // +0x54
    u8 pad_0x58[0xc];
    f32 z;  // +0x64
    u8 pad_0x68[0x190];
    UnkBatalloonCollider_l3de48c* collider;  // +0x1f8
    u8 pad_0x200[0x18];
    UnkBatalloonMovementHolder_l3de5f4* movementHolder;  // +0x218
    UnkAnimationComponent* animation;                     // +0x220
    u8 pad_0x228[0x70];
    UnkBatalloonStates_l3de5f4* states;  // +0x298

    UnkBatalloonPos_l3de5f4 GetPos() const { return UnkBatalloonPos_l3de5f4{x, y, z}; }
};

// A linear fade from `start` to `target` over `time` seconds.
struct UnkBatalloonFade_l3de48c {
    f32 current;
    f32 start;
    f32 target;
    f32 time;
    f32 elapsed;

    // Starts over from the current value towards `to`, to be there in `seconds`.
    void FadeTo(f32 to, f32 seconds) {
        start = current;
        target = to;
        time = seconds;
        elapsed = 0.0f;
    }

    // Moves on by `dt` and rests on the value reached.
    void Step(f32 dt) {
        elapsed += dt;
        f32 value = target;
        if (elapsed < time) {
            f32 t = elapsed / time;
            t = !(t >= 1.0f) ? t : 1.0f;
            value = start + t * (target - start);
        }
        start = target = value;
        current = value;
    }
};

struct UnkBatalloonAIComponent {
    u8 pad_0x0[0x30];
    UnkBatalloonOwner_l3de5f4* owner;  // +0x30
    u8 pad_0x38[0x11e6];
    u8 field_0x121e;
    u8 pad_0x121f[0x199];
    u32 field_0x13b8;  // which limits it turns at (fn_71003ddeec)
    u8 pad_0x13bc[0x13314];
    UnkBatalloonParams_l3de48c* params;  // +0x146d0
    bool field_0x146d8;  // a full-speed request is due (fn_71003ddeec)
    bool bReceivingCall;  // +0x146d9
    u8 pad_0x146da[0x2];
    f32 field_0x146dc;
    u8 pad_0x146e0[0x4];
    UnkBatalloonFade_l3de48c fade;     // +0x146e4
    UnkBatalloonPos_l3de5f4 last_pos;  // +0x146f8
    f32 rest_time;                     // +0x14704
};
static_assert(__builtin_offsetof(UnkBatalloonAIComponent, field_0x146dc) == 0x146dc, "");
static_assert(__builtin_offsetof(UnkBatalloonAIComponent, last_pos) == 0x146f8, "");
