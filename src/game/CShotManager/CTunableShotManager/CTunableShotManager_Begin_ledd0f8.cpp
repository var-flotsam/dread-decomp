// CShotManager::CTunableShotManager's unit (unit 2576): Begin of a reflected array of 0x40-byte
// slots, as an iterator.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CShotManager/CTunableShotManager.h"
#include "game/UnkBoundPair.h"
#include "types.h"

struct UnkSlot_0x40 {
    u64 words[8];
};

struct UnkSlotValue_ledd0f8 {
    UnkSlot_0x40 slot;

    ~UnkSlotValue_ledd0f8() { fn_7100ed977c(&slot); }
};

// An index and an element pointer, with a pair that refers to them while the pointer is set.
struct UnkSlotIter_ledd0f8 {
    u64 index;
    UnkSlotValue_ledd0f8* element;
    UnkBoundPair<u64, UnkSlotValue_ledd0f8> pair;

    UnkSlotIter_ledd0f8(u64 i, UnkSlotValue_ledd0f8* e) : index(i), element(e) {
        pair.state = 0;
        pair.Set(&index, element);
    }
    UnkSlotIter_ledd0f8& operator=(const UnkSlotIter_ledd0f8& other) {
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
    ~UnkSlotIter_ledd0f8() { pair.Reset(); }
};

void fn_7100edd0f8(UnkSlotValue_ledd0f8* values, UnkSlotIter_ledd0f8* out) {
    *out = UnkSlotIter_ledd0f8(0, values);
}
