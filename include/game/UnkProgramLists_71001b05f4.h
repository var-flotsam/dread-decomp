#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkNamedWord_71001b05f4 {
    const char* name;
    s32 field_0x8;
};

struct UnkWordPointer_71001b05f4 {
    u32 field_0x0;
    const void* field_0x8;
};

struct UnkWordPointers_71001b05f4 {
    UnkWordPointer_71001b05f4 field_0x0;
    UnkWordPointer_71001b05f4 field_0x10;
    UnkWordPointer_71001b05f4 field_0x20;
};

struct UnkMaskedWord_71001b05f4 {
    u32 mask;
    u32 field_0x4;
    UnkWordPointers_71001b05f4* field_0x8;
};

template <class T>
struct UnkLink_71001b05f4 {
    T* object;
    UnkLink_71001b05f4* next;
};

struct UnkProgramLists_71001b05f4 {
    u8 pad_0x0[0x8];
    UnkLink_71001b05f4<UnkWordPointers_71001b05f4>* field_0x8;
    UnkLink_71001b05f4<UnkMaskedWord_71001b05f4>* field_0x10;
    UnkWordPointers_71001b05f4* field_0x18;
    UnkLink_71001b05f4<UnkNamedWord_71001b05f4>* field_0x20;
    UnkLink_71001b05f4<UnkNamedWord_71001b05f4>* field_0x28;
    UnkLink_71001b05f4<UnkNamedWord_71001b05f4>* field_0x30;
    UnkLink_71001b05f4<UnkNamedWord_71001b05f4>* field_0x38;
};
