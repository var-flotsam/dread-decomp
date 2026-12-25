// Unit 1038 of tools/tu_map.py: a copy of fn_7100daae64 (CAIManager_SetTarget.cpp) for another
// owner; keeps a weak handle (+0x2d0) to `target` unless the one it holds still points at something.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU2523.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkUnit1038Owner {
    u8 unk_0x0[0x2d0];
    WeakHandle* handle;
};

void SetWeakTargetUnlessCurrentAlive(UnkUnit1038Owner* self, UnkWeakTarget* target) {
    if (!target)
        return;
    if (self->handle && self->handle->target)
        return;
    AssignRef(&self->handle, fn_7100d78378(target));
}
