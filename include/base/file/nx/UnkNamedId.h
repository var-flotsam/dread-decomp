#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/global/CRntString.h"
#include "types.h"

extern char unk_7101a19fc0[];

struct UnkNamedId_710002ddc0 {
    char* vtable;
    base::UnkStrIdMember id;
    base::global::CRntString name;  // 0x10
    u8 pad_0x40[0x1];
    bool field_0x41;

    ~UnkNamedId_710002ddc0() { vtable = unk_7101a19fc0 + 0x10; }
};
static_assert(__builtin_offsetof(UnkNamedId_710002ddc0, field_0x41) == 0x41, "layout");
