#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "types.h"

// Two string ids and an object (+0x10) that fn_7100ffaa88 destroys.
struct UnkIdPair_7101005d8c {
    base::UnkStrIdMember id_0x0;
    base::UnkStrIdMember id_0x8;
    u8 field_0x10[0x8];
};
