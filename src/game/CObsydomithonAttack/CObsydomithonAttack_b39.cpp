// CObsydomithonAttack unit (tools/tu_map.py): whether the value from fn_7100629368 lies strictly
// between -0.001 and the limit at +0xec of the object at +0x28.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CObsydomithonAttack.h"
#include "types.h"

struct UnkObsydomithonParams {
    u8 pad_0x0[0xec];
    f32 limit;  // 0xec
};

struct UnkObsydomithonAttack_b39 {
    u8 pad_0x0[0x28];
    UnkObsydomithonParams* params;  // 0x28
};

bool fn_710062a0c8(UnkObsydomithonAttack_b39* self) {
    f32 v = fn_7100629368(self);
    if (v > -0.001f && v < self->params->limit)
        return true;
    return false;
}
