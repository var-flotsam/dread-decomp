// CCaterzillaAIComponent: a state query over two flags and a byte at +0x146dc (+0x0 and +0x3d).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "reflected/CCaterzillaAIComponent.h"
#include "types.h"

bool fn_71003f6ff8(char* self) {
    auto* ai = reinterpret_cast<CCaterzillaAIComponent*>(self);
    if (ai->field_0x146f9)
        return false;
    const char* p = self + 0x146dc;
    if (!p[0])
        return false;
    return !ai->field_0x14719;
}
