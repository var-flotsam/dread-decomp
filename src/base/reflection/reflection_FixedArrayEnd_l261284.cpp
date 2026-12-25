// Unit 346 (base::reflection): End of a reflected fixed array of three 0xc8-byte values, as an
// iterator.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection.h"
#include "game/UnkBoundPair.h"
#include "types.h"

inline void DestroyValue_l261284(void* value) { fn_710025ad0c(static_cast<char*>(value)); }

struct UnkFixedValue_l261284 {
    u64 data[0xc8 / 8];

    ~UnkFixedValue_l261284() { DestroyValue_l261284(this); }
};

struct UnkFixedValues_l261284 {
    UnkFixedValue_l261284 values[3];
};

// An index and an element pointer, with a pair that refers to them while the pointer is set.
struct UnkFixedIter_l261284 {
    u64 index;
    UnkFixedValue_l261284* element;
    UnkBoundPair<u64, UnkFixedValue_l261284> pair;

    UnkFixedIter_l261284(u64 i, UnkFixedValue_l261284* e) : index(i), element(e) {
        pair.state = 0;
        pair.Set(&index, element);
    }
    UnkFixedIter_l261284& operator=(const UnkFixedIter_l261284& other) {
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
    ~UnkFixedIter_l261284() { pair.Reset(); }
};

void fn_7100261284(UnkFixedValues_l261284* self, UnkFixedIter_l261284* out) {
    *out = UnkFixedIter_l261284(3, self->values + 3);
}
