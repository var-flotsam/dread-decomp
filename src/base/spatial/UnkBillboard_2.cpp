// From unit 243 of tools/tu_map.py (see UnkBillboard.cpp): a setter for the billboard's visible flag
// at +0x371, skipped while the lock byte at +0x375 is set and mirrored to the material at +0x1a8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkBillboard.h"
#include "types.h"

struct UnkBillboardFlags;

UnkBillboardFlags* fn_71001b7100(UnkBillboardFlags* flags, bool value) {
    UnkBillboard* self = reinterpret_cast<UnkBillboard*>(flags);
    if (!self->field_0x375 && self->field_0x371 != value) {
        self->field_0x371 = value;
        self->material->field_0xa8 = value;
    }
    return flags;
}
