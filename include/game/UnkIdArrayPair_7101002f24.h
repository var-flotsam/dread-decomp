#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/GUI/UnkMissionLogRecords.h"
#include "game/UnkElem78.h"
#include "game/UnkTU2640.h"
#include "types.h"

// Takes over the other array's buffer, emptying it (nothing happens on a self-move).
inline void MoveArray_7101002f24(UnkElemArray<UnkElem78>& dst, UnkElemArray<UnkElem78>& src) {
    if (&dst != &src) {
        fn_71010017f4(&dst);
        dst.allocator = src.allocator;
        dst.flags = src.flags;
        dst.step = src.step;
        dst.field_0x14 = src.field_0x14;
        dst.count = src.count;
        dst.capacity = src.capacity;
        dst.data = src.data;
        src.data = nullptr;
        src.count = 0;
        src.capacity = 0;
    }
}

// A string id and an array, moved member by member.
struct UnkIdArrayPair_7101002f24 {
    base::global::CStrId id;
    UnkElemArray<UnkElem78> field_0x8;

    UnkIdArrayPair_7101002f24& operator=(UnkIdArrayPair_7101002f24&& other) {
        id.ReleaseAndTake(other.id);
        MoveArray_7101002f24(field_0x8, other.field_0x8);
        return *this;
    }
};
static_assert(sizeof(UnkIdArrayPair_7101002f24) == 0x30, "UnkIdArrayPair_7101002f24 layout");
