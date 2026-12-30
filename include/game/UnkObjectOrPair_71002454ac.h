#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// What a list iterator (fn_71002454ac, fn_7100e0ca94) holds after its node: an object of N bytes (state 1), which
// Destroy destroys, or a pair of pointers (state 2). base::UnkIterValue (base/UnkCollectionIter.h) is another view of
// one.
template <void (*Destroy)(char*), u32 N>
struct UnkObjectOrPair_71002454ac {
    union {
        char object[N];
        struct {
            void* first;
            void* second;
        } pair;
    };
    s32 state;

    inline void Reset() {
        switch (state) {
        case 1:
            Destroy(object);
            state = 0;
            break;
        case 2:
            state = 0;
            break;
        }
    }

    inline void SetPair(void* first, void* second) {
        s32* p = &state;
        switch (*p) {
        case 1:
            Destroy(object);
            state = 0;
            break;
        case 2:
            state = 0;
            break;
        }
        state = 2;
        pair.first = first;
        pair.second = second;
    }
};
