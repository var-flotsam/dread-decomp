#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkVtableList.h"
#include "game_s2/UnkRefObject.h"
#include "types.h"

struct UnkRefNode_b49a3 {
    UnkRefObject* ref;
    UnkRefNode_b49a3* next;
};

struct UnkRodotukSuckAttack_b49a3 {
    void** vtable;
    u8 pad_0x8[0x20];
    base::UnkVtableList<UnkRefNode_b49a3> list;  // 0x28
    u64 field_0x58;
    s32 field_0x60;
    s32 field_0x64;
    bool field_0x68;
    bool field_0x69;
    u8 pad_0x6a[0x6];
    u8 field_0x70[0x120];
};
static_assert(sizeof(UnkRodotukSuckAttack_b49a3) == 0x190, "layout");
