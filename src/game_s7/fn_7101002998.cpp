// Copies of fn_71002b5698 (src/game_s2/fn_71002b5698.cpp) for other types, with their own callees and data (they name their own callees, data and strings; the comments describe the original): fn_7101002998.
// Node routine that calls fn_71002b6094 and releases the string id at +0x0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "game/UnkTU2640.h"
#include "types.h"

struct UnkNode_01002998 {
    UnkStrIdTwoStep field_0x0;
    u8 field_0x8[1];
};

void fn_7101002998(UnkNode_01002998* self) {
    fn_7100ffaa88(self->field_0x8);
    self->field_0x0.~UnkStrIdTwoStep();
}
