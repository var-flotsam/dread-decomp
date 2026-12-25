// CRedenkiSwarmControllerComponent unit (tools/tu_map.py unit 977): a forwarder to fn_7100657478 that
// adds three of the object's own fields (+0x53c, +0x554, +0x318).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkRedenkiSwarm {
    u8 pad_0x0[0x318];
    u8 field_0x318[0x224];
    u8 field_0x53c[0x18];
    u8 field_0x554[4];
};

bool fn_7100657478(UnkRedenkiSwarm* self, void* a, void* b, u32 mode, void* d, f32 distance, void* e, void* f,
                   void* g, bool flag);

// `distance` (s0) reaches fn_7100657478 untouched in the original (tools/forwarded_args.py).
bool fn_7100657440(UnkRedenkiSwarm* self, void* a, void* b, u32 mode, void* d, bool flag, f32 distance) {
    return fn_7100657478(self, a, b, mode, d, distance, self->field_0x53c, self->field_0x554, self->field_0x318, flag);
}
