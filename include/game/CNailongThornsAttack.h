#pragma once

// CNailongThornsAttack: functions and globals of this translation unit that other files use (tools/tu_map.py unit 934,
// 0x710060a964-0x710060e088). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "types.h"

struct UnkActor;
struct UnkThornMovement_l60c720;
struct UnkThorn_l60c720;
UnkThornMovement_l60c720* fn_710060d778(UnkThorn_l60c720* thorn);
extern base::global::CStrId g_unk_71726f4d58 __attribute__((visibility("hidden")));

// The nodes of the model that the thorns come out of.
struct UnkThornNodes_l60d518 {
    base::global::CStrId* values;
    u32 count;

    base::global::CStrId* begin() { return values; }
    base::global::CStrId* end() { return values + count; }
};

// What the attack reads of its owner's CNailongAIComponent.
struct UnkNailongAI_l60d518 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x14699 - 0x8];
    bool field_0x14699;
    u8 pad_0x1469a[0x14848 - 0x1469a];
    UnkThornNodes_l60d518 nodes;  // 0x14848
    u8 pad_0x14858[0x148c8 - 0x14858];
    u32 field_0x148c8;
};
static_assert(__builtin_offsetof(UnkNailongAI_l60d518, field_0x148c8) == 0x148c8, "layout");

// The attack's description.
struct UnkThornsOwner_l60d518 {
    u8 pad_0x0[0xf8];
    f32 wait_time;    // 0xf8
    f32 windup_time;  // 0xfc
    u8 pad_0x100[0x110 - 0x100];
    u32 field_0x110;    // how the thorns come out: 0x7fffffff when not set
    f32 fast_interval;  // 0x114
    f32 slow_interval;  // 0x118
    u8 pad_0x11c[0x120 - 0x11c];
    u32 rounds;  // 0x120
};
static_assert(__builtin_offsetof(UnkThornsOwner_l60d518, rounds) == 0x120, "layout");

struct UnkThornsAttack_l60d518 {
    u8 pad_0x0[0x8];
    UnkActor* actor;  // 0x8
    u8 pad_0x10[0x28 - 0x10];
    UnkThornsOwner_l60d518* owner;  // 0x28
    u8 pad_0x30[0x50 - 0x30];
    u32 state;  // 0x50
    u8 pad_0x54[0x6c - 0x54];
    f32 windup;               // 0x6c
    bool field_0x70;          // set: ends in state 5, else starts over in state 2
    f32 wait;                 // 0x74
    base::global::CStrId id;  // 0x78
    f32 step_time;            // 0x80
    s32 last_node;            // 0x84
    s32 node;                 // 0x88
    u32 round;                // 0x8c
    bool forward;             // 0x90
};
static_assert(__builtin_offsetof(UnkThornsAttack_l60d518, forward) == 0x90, "layout");

// Switches the attack to `state` and starts it.
void fn_710060c1bc(UnkThornsAttack_l60d518* self, u32 state);
