// base::tunable::CTunable's unit: equality of two registries of named objects: the same count, and every
// key of the first is in the second (compared by fn_710007f120) with the same object pointer.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCompared_0x30.h"
#include "game/UnkTU57.h"
#include "types.h"

struct UnkTunableObject138bbc;

struct UnkKeyedObjects138bbc {
    UnkTunableObject138bbc** objects;
    UnkCompared_0x30* keys;
    u32 count;

    UnkTunableObject138bbc** Find(const UnkCompared_0x30* key) const {
        for (u64 i = 0; i < count; ++i)
            if (fn_710007f120(&keys[i], key))
                return &objects[i];
        return objects + count;
    }
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_7100138bbc(const UnkKeyedObjects138bbc* a, const UnkKeyedObjects138bbc* b) {
    if (a->count != b->count)
        return false;
    for (u32 i = 0; i < a->count; i++) {
        const UnkCompared_0x30* key = &a->keys[i];
        UnkTunableObject138bbc** slot = b->Find(key);
        if (slot == b->objects + b->count)
            return false;
        if (*slot != a->objects[i])
            return false;
    }
    return true;
}
