#pragma once

// An EMMI's AI component as its message handler (fn_71005519cc) and its stagger request
// (fn_710054efb0) see it: the owner at +0x30 and the message record at +0x29ef0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "game/UnkActor.h"
#include "types.h"

// The record of the message handler at +0x29ef0.
struct UnkEmmyMsgRecord_A3_b64 {
    u32 state;
    bool locked;
    u8 pad_0x5[0x800 - 0x5];
    bool field_0x800;
};

struct UnkEmmyMsgAI_A3_b64 {
    u8 pad_0x0[0x30];
    UnkActor* owner;
    u8 pad_0x38[0x29ef0 - 0x38];
    UnkEmmyMsgRecord_A3_b64 record;
};
