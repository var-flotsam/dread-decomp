// Clears a record: resets its string id to the empty one and frees its array.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CStrId;

struct UnkRecord_3eeb8c {
    base::global::CRntVector<u32> field_0x0;
    u8 pad_0x28[0x0];
    CStrId field_0x28;
};

void fn_71003eeb8c(UnkRecord_3eeb8c* self) {
    self->field_0x28.Reset();
    self->field_0x0.Free();
}
