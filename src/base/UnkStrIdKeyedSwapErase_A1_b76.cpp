// Swap-erase from a flat map of 8-byte values (+0) and string-id keys (+8), count at +0x10: the
// erased key is released, the last value and key are moved into the freed slot (the moved-from key
// left empty, then released), and the slot's value is answered. fn_710021d6ec (unit 322) and its
// identical copy fn_71002332e0 (unit 341).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "types.h"

using base::UnkStrIdMember;

struct UnkSwapMapA1 {
    u64* values;
    UnkStrIdMember* keys;
    u32 count;

    __attribute__((always_inline)) u64* Erase(u64* it) {
        u32 index = it - values;
        keys[index].~UnkStrIdMember();
        if (index != count - 1) {
            values[index] = values[count - 1];
            new (&keys[index]) UnkStrIdMember(static_cast<UnkStrIdMember&&>(keys[count - 1]));
            keys[count - 1].~UnkStrIdMember();
        }
        --count;
        return &values[index];
    }
};

u64* fn_710021d6ec(UnkSwapMapA1* self, u64* it) {
    return self->Erase(it);
}

u64* fn_71002332e0(UnkSwapMapA1* self, u64* it) {
    return self->Erase(it);
}
