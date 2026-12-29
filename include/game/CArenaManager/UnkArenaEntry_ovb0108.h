#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/UnkStrIdTable.h"
#include "game/CArenaManager/UnkArenaRefArray_ovb0108.h"
#include "types.h"

struct UnkArenaEntry_ovb0108 {
    base::UnkStrIdMember field_0x0;
    UnkArenaRefArray_ovb0108 field_0x8;
    base::UnkStrIdMember field_0x30;
    base::UnkRefPtrMember field_0x38;
    bool all_dead;  // 0x40
    u8 unk_0x41[0xf];
    base::UnkStrIdMember field_0x50;
    UnkOwnedStrIdTable field_0x58;
};
static_assert(sizeof(UnkArenaEntry_ovb0108) == 0x80, "UnkArenaEntry_ovb0108 layout");
