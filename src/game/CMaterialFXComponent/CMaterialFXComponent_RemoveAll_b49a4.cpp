// CMaterialFXComponent unit (tools/tu_map.py): calls fn_7100926494 for every index of the list at
// +0x48, last to first.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CMaterialFXComponent.h"
#include "types.h"

struct UnkMaterialFX_b49a4 {
    u8 pad_0x0[0x48];
    u32 count;
};

void fn_7100927194(UnkMaterialFX_b49a4* self) {
    for (s32 i = (s32)(self->count - 1); i >= 0; --i)
        fn_7100926494(self, i);
}
