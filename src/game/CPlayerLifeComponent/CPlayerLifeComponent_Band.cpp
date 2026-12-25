// CPlayerLifeComponent unit (2716 in tools/tu_map.py): which band the value at +0x54 falls in:
// 2 up to 25, 1 up to 50, 0 above.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkPlayerLifeBand {
    u8 pad_0x0[0x54];
    f32 field_0x54;
};

u32 CPlayerLifeComponent_GetCurrentLifeBand(UnkPlayerLifeBand* self) {
    f32 value = self->field_0x54;
    if (value <= 25.0f)
        return 2;
    return value <= 50.0f;
}
