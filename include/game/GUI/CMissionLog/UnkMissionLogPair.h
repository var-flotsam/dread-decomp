#pragma once

// CMissionLog's unit (tools/tu_map.py): the iterator over the array of 0x38-byte mission log elements
// (UnkMissionLogElem.h). The (index, element) pair it caches has an out-of-line destructor of its own
// (fn_7100b5a8f0), so the element here is its plain contents.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCollectionIter.h"
#include "game/GUI/CMissionLog/UnkMissionLogElem.h"
#include "types.h"

struct UnkMissionLogContents {
    u64 words[0x38 / 8];
};

struct UnkMissionLogPair {
    u32 index;
    UnkMissionLogContents element;  // 0x8

    ~UnkMissionLogPair() { fn_7100b5a8f0(reinterpret_cast<char*>(this)); }
};

template <>
struct base::UnkIterValue<UnkMissionLogContents, u32> {
    struct Ref {
        const u32* index;
        UnkMissionLogContents* element;
    };
    union {
        UnkMissionLogPair value;
        Ref ref;
    };
    s32 state;  // 0 empty, 1 owns `value`, 2 refers through `ref`

    UnkIterValue() : state(0) {}
    ~UnkIterValue() { Reset(); }

    void Reset() {
        if (state != 2) {
            if (state != 1)
                return;
            value.~UnkMissionLogPair();
        }
        state = 0;
    }

    void SetRef(const u32* index, UnkMissionLogContents* element) {
        Reset();
        state = 2;
        ref.index = index;
        ref.element = element;
    }
};

using UnkMissionLogIter = base::UnkCollectionIter<UnkMissionLogContents>;
