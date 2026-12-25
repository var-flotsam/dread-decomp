// The handle's out-of-line destructor and target forwarding.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkHandle.h"

using base::UnkHandle;

void fn_7100084260(UnkHandle* self) {
    self->~UnkHandle();
}

base::UnkHandleInfo fn_7100084364(UnkHandle* self) {
    return self->target->vf_0x20();
}
