// From unit 45 of tools/tu_map.py (0x710006b6a4-0x710006d2a0): the constructor of the 0x48-byte
// singleton g_unk_7101d47340 that the engine start-up, the per-frame update and the in-game menu
// create (src/engine/UnkEngineStart.cpp; its first word is the pad input object that fn_710006cdb8
// builds). Everything is cleared and the flag at +0x40 set.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/nn/time.h"
#include "types.h"

struct UnkInputHolder;

struct UnkInputHolderPair {
    u64 a;
    u64 b;
};

struct UnkInputHolderWords {
    UnkInputHolderPair field_0x0;
    UnkInputHolderPair field_0x10;
    UnkInputHolderPair field_0x20;
    UnkInputHolderPair field_0x30;
    bool field_0x40;
};

// NON_MATCHING(minor): the stores to +0x0 and +0x10 come out in the other order.
void fn_710006cd9c(UnkInputHolder* holder) {
    auto* self = reinterpret_cast<UnkInputHolderWords*>(holder);
    self->field_0x20 = {};
    self->field_0x40 = true;
    self->field_0x10 = {};
    self->field_0x0 = {};
    self->field_0x30 = {};
}
