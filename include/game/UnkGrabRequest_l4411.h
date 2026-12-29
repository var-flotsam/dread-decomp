#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU1370.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkBase_71003cc474;
struct UnkStruct_71008c0c74;

struct UnkGrabRequest_l4411 {
    u8 pad_0x0[0x8];
    WeakHandle* source;  // 0x8
    u8 pad_0x10[0x11];
    bool field_0x21;
    u8 pad_0x22[0xd6];
    f32 field_0xf8;
    u8 pad_0xfc[0x4];

    UnkGrabRequest_l4411() { fn_71008c0c74(reinterpret_cast<UnkStruct_71008c0c74*>(this)); }
    ~UnkGrabRequest_l4411() { fn_71008c1558(reinterpret_cast<UnkBase_71003cc474*>(this)); }
};
