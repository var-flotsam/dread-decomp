// Unit 346 (base::reflection): Begin of a reflected fixed array of three 0xc8-byte values, as an
// iterator.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection.h"
#include "game/UnkBoundPair.h"
#include "types.h"

inline void DestroyValue_l2611bc(void* value) { fn_710025ad0c(static_cast<char*>(value)); }

struct UnkFixedValue_l2611bc {
    u64 data[0xc8 / 8];

    ~UnkFixedValue_l2611bc() { DestroyValue_l2611bc(this); }
};

struct UnkFixedValues_l2611bc {
    UnkFixedValue_l2611bc values[3];
};

// An index and an element pointer, with a pair that refers to them while the pointer is set.
struct UnkFixedIter_l2611bc {
    u64 index;
    UnkFixedValue_l2611bc* element;
    UnkBoundPair<u64, UnkFixedValue_l2611bc> pair;

    UnkFixedIter_l2611bc(u64 i, UnkFixedValue_l2611bc* e) : index(i), element(e) {
        pair.state = 0;
        pair.Set(&index, element);
    }
    UnkFixedIter_l2611bc& operator=(const UnkFixedIter_l2611bc& other) {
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
    ~UnkFixedIter_l2611bc() { pair.Reset(); }
};

void fn_71002611bc(UnkFixedValues_l2611bc* self, UnkFixedIter_l2611bc* out) {
    *out = UnkFixedIter_l2611bc(0, self->values);
}
