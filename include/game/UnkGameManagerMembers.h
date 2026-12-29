#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGuiDisplayObject.h"
#include "types.h"

struct UnkCompositionRef_l187644 {
    u8 pad_0x0[0x10];
    UnkGuiDisplayObject* target;  // 0x10
};

struct UnkGameManagerEntityNode {
    void* field_0x0;
    void* entity;
    UnkGameManagerEntityNode* next;
};

struct UnkGameManagerMembers {
    u8 pad_0x0[0x6a4];
    f32 time_scale;  // 0x6a4
    u8 pad_0x6a8[0x1078 - 0x6a8];
    u8 field_0x1078[0x30];
    u8 pad_0x10a8[0x1ba8 - 0x10a8];
    u8 dispatcher[1];  // 0x1ba8
    u8 pad_0x1ba9[0x2128 - 0x1ba9];
    u8 callbacks[0x128];                          // 0x2128
    UnkCompositionRef_l187644* transport_prompt;  // 0x2250
    UnkCompositionRef_l187644* pop_up;            // 0x2258
    UnkCompositionRef_l187644* dialog;            // 0x2260
    u8 pad_0x2268[0x8];
    UnkCompositionRef_l187644* tutorial;   // 0x2270
    UnkCompositionRef_l187644* subtitles;  // 0x2278
    u8 pad_0x2280[0x2638 - 0x2280];
    UnkGameManagerEntityNode* entities;  // 0x2638
};
static_assert(__builtin_offsetof(UnkGameManagerMembers, time_scale) == 0x6a4, "layout");
static_assert(__builtin_offsetof(UnkGameManagerMembers, field_0x1078) == 0x1078, "layout");
static_assert(__builtin_offsetof(UnkGameManagerMembers, dispatcher) == 0x1ba8, "layout");
static_assert(__builtin_offsetof(UnkGameManagerMembers, subtitles) == 0x2278, "layout");
static_assert(__builtin_offsetof(UnkGameManagerMembers, entities) == 0x2638, "layout");
