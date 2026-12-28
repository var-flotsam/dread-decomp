// Unit 2647 (sound::CAudioPreset): End of a reflected array of sixteen 0x50-byte values, as an iterator.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkBoundPair.h"
#include "game/UnkTU2647.h"
#include "types.h"

struct UnkPresetValue_l03cab0 {
    u64 words[10];

    ~UnkPresetValue_l03cab0() { fn_71010396a8(reinterpret_cast<char*>(this)); }
};

struct UnkPresetValues_l03cab0 {
    UnkPresetValue_l03cab0 values[16];
};

struct UnkPresetIter_l03cab0 {
    u64 index;
    UnkPresetValue_l03cab0* element;
    UnkBoundPair<u64, UnkPresetValue_l03cab0> pair;

    UnkPresetIter_l03cab0(u64 i, UnkPresetValue_l03cab0* e) : index(i), element(e) {
        pair.state = 0;
        pair.Set(&index, element);
    }
    UnkPresetIter_l03cab0& operator=(const UnkPresetIter_l03cab0& other) {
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
    ~UnkPresetIter_l03cab0() { pair.Reset(); }
};

void fn_710103cab0(UnkPresetValues_l03cab0* self, UnkPresetIter_l03cab0* out) {
    *out = UnkPresetIter_l03cab0(16, self->values + 16);
}
