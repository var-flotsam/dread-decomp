// Unit 346 (base::reflection): erase slot of a reflected fixed array of three 0xc8-byte values: the value at the
// given index is reset to a default-constructed one (fn_7100260fb8).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection.h"
#include "types.h"

struct UnkFixedValue_l260fb8 {
    char data[0xc8];
};

struct UnkFixedValues_l260fb8 {
    UnkFixedValue_l260fb8 values[3];
};

static inline void ResetValue_l260fb8(UnkFixedValue_l260fb8* value) {
    UnkFixedValue_l260fb8 tmp;
    fn_710025b068(tmp.data);
    fn_710025b7f4(value->data, tmp.data);
    fn_710025ad0c(tmp.data);
}

// CLEANUP(steering): barrier: keeps the index to element pointer to index round trip
// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100260fb8(UnkFixedValues_l260fb8* self, u32* key) {
    u64 offset = static_cast<u64>(*key) * sizeof(UnkFixedValue_l260fb8);
    // Hides the multiplication, so the division below is not folded away.
    asm("" : "+r"(offset));
    UnkFixedValue_l260fb8* it =
        reinterpret_cast<UnkFixedValue_l260fb8*>(reinterpret_cast<char*>(self->values) + offset);
    u32 index = static_cast<u32>(it - self->values);
    ResetValue_l260fb8(&self->values[index]);
}
