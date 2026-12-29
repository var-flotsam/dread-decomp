// Unit 36 of tools/tu_map.py (the NFP worker): the globals its state handlers share. The state
// machine g_unk_7101a19948 is declared as UnkUnit36_State.cpp declares it (an identical copy of its
// head); UnkUnit36Machine is a wider view of the same words.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#pragma once

#include <nn/os.h>

#include "base/UnkStateMachine_710002c1b0.h"
#include "game/UnkTU36.h"
#include "types.h"

// The words of g_unk_7101a19948 the handlers touch.
struct UnkUnit36Machine {
    s32 state;
    u8 unk_0x4[4];
    u32 field_0x8;
    u8 unk_0xc[0x8];
    u32 field_0x14[9];
    s32 field_0x38;
    u32 field_0x3c;
    u8 unk_0x40[0x1d8];
    u32 field_0x218;
    u32 field_0x21c;
    u8 unk_0x220[0xd8];
    u32 field_0x2f8;
    u32 field_0x2fc;
};
static_assert(__builtin_offsetof(UnkUnit36Machine, field_0x14) == 0x14, "UnkUnit36Machine placeholder layout");
static_assert(__builtin_offsetof(UnkUnit36Machine, field_0x38) == 0x38, "UnkUnit36Machine placeholder layout");

struct UnkUnit36Buffer {
    u8 unk_0x0[0x28];
    bool field_0x28;
};

// The request block g_unk_7101d4f508: the worker's answer event, then the request's words.
struct UnkUnit36Request {
    u8 event[0x28];  // nn::os::EventType
    s32 field_0x28;
    s32 field_0x2c;
    u64 field_0x30;
    u32 field_0x38;
    u8 unk_0x3c[0x8];
    u32 field_0x44[9][2];
    u8 unk_0x8c[0x28];
    s32 field_0xb4;
    nn::os::SystemEventType* field_0xb8;
    nn::os::SystemEventType* field_0xc0;
    UnkUnit36Buffer* buffer;  // 0xc8
    u8 unk_0xd0[0xa];
    u8 field_0xda;
    u8 unk_0xdb[0x209];
    u32 field_0x2e4;
};
static_assert(__builtin_offsetof(UnkUnit36Request, field_0x44) == 0x44, "UnkUnit36Request placeholder layout");
static_assert(__builtin_offsetof(UnkUnit36Request, field_0xb4) == 0xb4, "UnkUnit36Request placeholder layout");
static_assert(__builtin_offsetof(UnkUnit36Request, field_0xb8) == 0xb8, "UnkUnit36Request placeholder layout");
static_assert(__builtin_offsetof(UnkUnit36Request, field_0xc0) == 0xc0, "UnkUnit36Request placeholder layout");
static_assert(__builtin_offsetof(UnkUnit36Request, field_0xda) == 0xda, "UnkUnit36Request placeholder layout");

struct UnkUnit36Object;  // UnkUnit36.cpp's view of the worker object
struct UnkUnit36Static;  // the worker object, g_unk_7101d4fc30

extern UnkUnit36Request g_unk_7101d4f508;

inline UnkUnit36Machine& UnkUnit36GetMachine() {
    return reinterpret_cast<UnkUnit36Machine&>(g_unk_7101a19948);
}

inline nn::os::EventType* UnkUnit36RequestEvent(UnkUnit36Request& request) {
    return reinterpret_cast<nn::os::EventType*>(request.event);
}
