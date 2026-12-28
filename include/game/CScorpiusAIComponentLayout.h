#pragma once

// CScorpiusAIComponent's layout (tools/tu_map.py unit 1027), as far as the sources that include this know it:
// the entity, the stage, the two states fn_7100697ce0 compares against and the flags and counters of the
// fight (the unit header game/CScorpiusAIComponent.h stays declarations only).
// Reflection gives its bases as CBossAIComponent, CBehaviorTreeAIComponent, CAIComponent, CComponent and
// CActorComponent; none has a layout to derive from yet, so the struct stands alone. +0x30 is CComponent's
// reflected `entity` (include/reflected/CComponent.h), viewed here as UnkActor* as the hand-written
// sources read an actor.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkActor.h"
#include "types.h"

// A state of the component's state machine, compared by address only.
struct UnkScorpiusState {
    u8 pad_0x0[0x58];
};

struct CScorpiusAIComponent {
    u8 pad_0x0[0x30];
    UnkActor* entity;  // 0x30
    u8 pad_0x38[0x1108];
    s32 phase;  // 0x1140
    u8 pad_0x1144[0x1391c];
    UnkScorpiusState start_state;  // 0x14a60
    UnkScorpiusState turn_state;   // 0x14ab8
    u8 pad_0x14b10[0x118];
    bool started;   // 0x14c28: set when a stage is entered with its first flag (fn_71006935a4)
    bool entered_once;  // 0x14c29: set once, the first time a stage is entered
    u8 pad_0x14c2a[2];
    f32 blend;  // 0x14c2c
    s32 mode;   // 0x14c30
    u8 pad_0x14c34[4];
    bool head_posed;       // 0x14c38: a timeline turned the head in the last update (fn_7100695900)
    f32 head_angle;        // 0x14c3c: the head's angle where the timeline leaves it
    f32 head_start_angle;  // 0x14c40: the head's angle before the timeline
    u8 pad_0x14c44[4];
    u8 field_0x14c48[0x70];
    u32 field_0x14cb8;
    f32 timer;  // 0x14cbc
    bool field_0x14cc0;
    u8 pad_0x14cc1[3];
    f32 field_0x14cc4;
    f32 field_0x14cc8;
    u8 pad_0x14ccc[4];
    bool field_0x14cd0;  // the update keeps the body's collider in state 0x180 (fn_710069554c)
    u8 pad_0x14cd1[3];
    f32 field_0x14cd4;  // the time spent in the regenerating mask track while a defensive attack can start
    u8 pad_0x14cd8[0x24];
    f32 field_0x14cfc;  // counted up by the update while not negative (fn_710069554c)
    f32 field_0x14d00;  // the second blend's timer (fn_7100695d78)
    f32 field_0x14d04;  // the second blend
    s32 field_0x14d08;  // the second blend's phase
    u8 pad_0x14d0c[0x74];
    bool field_0x14d80;  // the music is restored when a stage is entered (fn_71006935a4)
    u8 pad_0x14d81[3];
    s32 field_0x14d84;
    s32 attack_count;  // 0x14d88
};
static_assert(__builtin_offsetof(CScorpiusAIComponent, start_state) == 0x14a60, "start_state");
static_assert(__builtin_offsetof(CScorpiusAIComponent, started) == 0x14c28, "started");
static_assert(__builtin_offsetof(CScorpiusAIComponent, blend) == 0x14c2c, "blend");
static_assert(__builtin_offsetof(CScorpiusAIComponent, field_0x14cd4) == 0x14cd4, "field_0x14cd4");
static_assert(__builtin_offsetof(CScorpiusAIComponent, field_0x14d80) == 0x14d80, "field_0x14d80");
static_assert(__builtin_offsetof(CScorpiusAIComponent, attack_count) == 0x14d88, "attack_count");
