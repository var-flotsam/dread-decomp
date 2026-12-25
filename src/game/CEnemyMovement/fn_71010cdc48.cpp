// CEnemyMovement unit: tail-calls the virtual at slot 0x370 of its own object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkEnemyMovement_l0cdc48 {
    void** vtable;
};

// The virtual returns a structure in memory (through x8), which this passes straight back. Its size is
// not known: anything over 16 bytes is returned this way.
struct UnkResult_l0cdc48 {
    u8 data[0x18];
};

UnkResult_l0cdc48 fn_71010cdc48(UnkEnemyMovement_l0cdc48* self) {
    typedef UnkResult_l0cdc48 (*Fn)(UnkEnemyMovement_l0cdc48*);
    return reinterpret_cast<Fn>(self->vtable[0x370 / 8])(self);
}
