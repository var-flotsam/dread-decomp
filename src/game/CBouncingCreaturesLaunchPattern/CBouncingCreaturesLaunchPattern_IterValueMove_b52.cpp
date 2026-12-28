// CBouncingCreaturesLaunchPattern's unit (tools/tu_map.py): the move helper (CType+0x38) of the iterator value over a
// reflected array of arrays (../UnkMovedArray_b52.h).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../UnkMovedArray_b52.h"

void fn_71005e316c(void* dst, const void* src) {
    base::refl_IterValueMove<UnkMovedArray_b52>(dst, src);
}
