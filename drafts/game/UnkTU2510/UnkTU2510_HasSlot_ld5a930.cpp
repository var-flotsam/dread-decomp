// Unit 2510: whether a pointer array holds an object with a matching field.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>

#include "../../../src/game_s7/UnkIter.h"
#include "types.h"

struct UnkSlotObject {
    u8 pad_0x0[0x10];
    u64 field_0x10;
};

struct UnkSlotArray {
    u8 pad_0x0[8];
    UnkSlotObject** data;  // 0x8
    u32 count;             // 0x10
    UnkIter<UnkSlotObject*> begin() { return {data}; }
    UnkIter<UnkSlotObject*> end() { return {data + count}; }
};

bool fn_7100d5a930(UnkSlotArray* self, u64 key) {
    return std::find_if(self->begin(), self->end(), [key](UnkSlotObject* o) { return o && o->field_0x10 == key; }) !=
           self->end();
}
