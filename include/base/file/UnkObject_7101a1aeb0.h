#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "types.h"

// The object fn_7100086d7c destroys (vtable unk_7101a1aeb0): a string id, a member fn_71000853b8 destroys and one
// fn_7100085d8c and fn_7100085d68 take.
struct UnkObject_7101a1aeb0 {
    char* vtable;
    base::UnkStrIdMember id;
    u64 field_0x10;
    u8 member_0x18[0x98];
    u8 member_0xb0[0x8];
};
