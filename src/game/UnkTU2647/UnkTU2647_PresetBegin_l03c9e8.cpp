// Unit 2647 (sound::CAudioPreset): Begin of a reflected array of 0x50-byte values, as an iterator.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkBoundPair.h"
#include "game/UnkTU2647.h"
#include "types.h"

struct UnkPresetValue_l03c9e8 {
    u64 words[10];

    ~UnkPresetValue_l03c9e8() { fn_71010396a8(reinterpret_cast<char*>(this)); }
};

struct UnkPresetIter_l03c9e8 {
    u64 index;
    UnkPresetValue_l03c9e8* element;
    UnkBoundPair<u64, UnkPresetValue_l03c9e8> pair;

    UnkPresetIter_l03c9e8(u64 i, UnkPresetValue_l03c9e8* e) : index(i), element(e) {
        pair.state = 0;
        pair.Set(&index, element);
    }
    UnkPresetIter_l03c9e8& operator=(const UnkPresetIter_l03c9e8& other) {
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
    ~UnkPresetIter_l03c9e8() { pair.Reset(); }
};

void fn_710103c9e8(UnkPresetValue_l03c9e8* values, UnkPresetIter_l03c9e8* out) {
    *out = UnkPresetIter_l03c9e8(0, values);
}
