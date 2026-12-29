// From unit 243 of tools/tu_map.py (the billboard of src/base/spatial/UnkBillboard.cpp): sets the
// blend mode (kept at 0x2f0) unless the billboard is locked (the byte at 0x375), writing the matching
// words into its material at 0x1a8. Names and layouts are placeholders.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkBillboard.h"
#include "types.h"

void fn_71001b7584(char* billboard, u32 mode) {
    UnkBillboard* self = reinterpret_cast<UnkBillboard*>(billboard);
    if (self->field_0x375)
        return;
    self->field_0x2f0 = mode;
    u32 src, dst;
    if (mode == 0) {
        self->material->field_0x18 = 2;
        src = 6;
        dst = 7;
    } else if (mode == 1) {
        self->material->field_0x18 = 8;
        src = 6;
        dst = 1;
    } else {
        src = 1;
        dst = 0;
    }
    UnkBillboardMaterial* m = self->material;
    m->field_0x34 = 0;
    m->field_0x38 = src;
    m->field_0x3c = dst;
}
