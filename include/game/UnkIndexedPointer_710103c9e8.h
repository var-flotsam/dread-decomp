#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkBoundPair.h"
#include "game/UnkTU2647.h"
#include "types.h"

// A 0x50-byte block that fn_71010396a8 destroys.
struct UnkBlock_71010396a8 {
    u64 words[10];

    ~UnkBlock_71010396a8() { fn_71010396a8(reinterpret_cast<char*>(this)); }
};

// An index and an element pointer, with a pair that can refer to both.
struct UnkIndexedPointer_710103c9e8 {
    u64 index;
    UnkBlock_71010396a8* element;
    UnkBoundPair<u64, UnkBlock_71010396a8> pair;

    UnkIndexedPointer_710103c9e8(u64 i, UnkBlock_71010396a8* e) : index(i), element(e) {
        pair.state = 0;
        pair.Set(&index, element);
    }
    UnkIndexedPointer_710103c9e8& operator=(const UnkIndexedPointer_710103c9e8& other) {
        if (this != &other) {
            index = other.index;
            element = other.element;
            if (element)
                pair.Set(&index, element);
            else
                pair.Reset();
        }
        return *this;
    }
    ~UnkIndexedPointer_710103c9e8() { pair.Reset(); }
};
