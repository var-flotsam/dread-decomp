#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/UnkStrIdTable.h"
#include "types.h"

// A flag, a string id and a table of string ids, built out of line by one of the identical copies of
// base::refl_StrIdListCtor (base/UnkCloneHelpers.h).
struct UnkBlackboardIdList {
    u8 field_0x0;
    base::UnkStrIdMember id;
    UnkOwnedStrIdTable table;
};
static_assert(sizeof(UnkBlackboardIdList) == 0x38, "UnkBlackboardIdList layout");
