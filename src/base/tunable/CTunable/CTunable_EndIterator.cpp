// From unit 111 (base::tunable::CTunable): the end position of a tunable menu's table (values of 0x28 bytes
// at +0, keys of 8 at +8, the count at +0x10) as an iterator whose kind word at +0x30 is 2. The
// words between are left unset.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTunableMenuTable.h"

UnkTunableMenuIterator fn_71001336f0(const UnkTunableMenuTable* self) {
    return UnkTunableMenuIterator(self->keys + self->count, self->values + self->count);
}
